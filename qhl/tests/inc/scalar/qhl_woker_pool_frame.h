/*
 Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
 SPDX-License-Identifier: BSD-3-Clause-Clear
*/

/**=============================================================================
 * @file    qhl_woker_pool_frame.h
 * @brief   Benchmarking framework for QHL kernels on multiple worker threads.
 *
 * @description
 *   This framework provides a standardized mechanism for measuring performance
 *   of QHL (Qualcomm Hexagon Library) kernels executing on multiple worker
 *   threads simultaneously. It collects comprehensive metrics including cycles
 *   per call (CPC), cycles per member (CPM), microseconds per call (USPC),
 *   and microseconds per member (USPM).
 * 
 * SUPPORTED KERNEL TYPES
 * =====================
 * 
 * 1. UNARY KERNELS
 *    Operate on ONE input array and ONE output array with optional parameters.
 *   
 * 2. BINARY KERNELS
 *    Operate on TWO input arrays and ONE output array with optional parameters.
 * 
 * EXECUTION MODEL
 * ===============
 *
 * The framework executes kernels on multiple worker threads simultaneously,
 * each with its own private output buffer:
 * 
 * Key characteristics:
 *   - All workers process the SAME input array (read-only)
 *   - Each worker writes to its OWN private output buffer
 *   - Execution is SYNCHRONIZED (main thread waits for all workers)
 *   - Metrics are collected from the first worker's execution
 * 
 *  BENCHMARKING MODES
 * ==================
 *
 * SCALAR MODE - Single Fixed Size
 *    Use QHL_WP_RUN_SCALAR for benchmarking at one representative size.
 *    Ideal for quick validation and CI/CD pipelines.
 * 
 * VECTOR MODE - Multiple Sizes
 *    Use QHL_WP_RUN_VECTOR for comprehensive scaling analysis across sizes.
 *    Reveals cache effects, vectorization efficiency, and performance trends.
 * 
 * 
 * PERFORMANCE METRICS
 * ===================
 *
 * CPC  (Cycles Per Call)     = total_cycles / QHL_WP_ITERATIONS
 * CPM  (Cycles Per Member)   = CPC / array_size
 * USPC (Microseconds Per Call) = total_us / QHL_WP_ITERATIONS
 * USPM (Microseconds Per Member) = USPC / array_size
 * MPS  (Million Per Second)  = 1.0 / USPC
 * MPSpm (Million Per Second Per Member) = 1.0 / USPM
 *
 * Lower values are better for CPC, CPM, USPC, USPM.
 * Higher values are better for MPS, MPSpm.
 * 
 * RETURN VALUES
 * =============
 *
 * All macros execute the underlying qhl_wp_run_unary() or qhl_wp_run_binary()
 * function, which returns:
 *
 *   0   - Success: all workers completed without errors
 *  -1   - Invalid parameters or worker pool initialization failed
 *  -2   - One or more workers returned a non-zero error code
 * ===================================================================*/

#ifndef QHL_WORKER_POOL_FRAMEWORK_H
#define QHL_WORKER_POOL_FRAMEWORK_H

#include "worker_pool.h"
#include "qhl_common.h"   /* measurement_start/finish/get_cycles/get_us, NR_OF_ITERATIONS, ARR_LEN */
#include "qurt_event.h"
#include "qurt_error.h"
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#define FARF_HIGH 1 
#include "HAP_farf.h"
#include "AEEStdErr.h"
#if __hexagon__
#include <hexagon_cache.h>    /* ADD - hexagon_buffer_cleaninv */
#endif

#ifdef __cplusplus
extern "C" {
#endif

/*=============================================================================
 * SECTION 1: CONFIGURATION
 *============================================================================*/

/** Maximum parallel worker instances. Hexagon DSP has 4 hardware threads. */
// #ifndef QHL_WP_MAX_WORKERS
// #define QHL_WP_MAX_WORKERS   1
// #endif

static uint32_t QHL_WP_MAX_WORKERS = 1; // default runs on single thread.  

/** Iterations per worker.
 *  Uses NR_OF_ITERATIONS from qhl_common.h:
 *    10000 on device / ARM
 *    100   on simulator
 *  This ensures correct measurement on all platforms. */
#ifndef QHL_WP_ITERATIONS
#define QHL_WP_ITERATIONS    NR_OF_ITERATIONS
#endif

/*=============================================================================
 * SECTION 2: BENCHMARK RESULT STRUCT
 *
 * Returned by qhl_wp_run_unary() to the calling macro.
 * The macro decides how to print:
 *   QHL_WP_RUN_SCALAR → prints one line
 *   QHL_WP_RUN_VECTOR → prints one line per length + summary
 *============================================================================*/

typedef struct {
    double cpc;    /**< Cycles per call   = total_cycles / QHL_WP_ITERATIONS */
    double cpm;    /**< Cycles per member = cpc / size                       */
    double uspc;   /**< us per call       = total_us   / QHL_WP_ITERATIONS   */
    double uspm;   /**< us per member     = uspc / size                      */
} qhl_wp_result_t;

/*=============================================================================
 * SECTION 3: FUNCTION POINTER TYPE
 *
 * ALL kernels use this same 4-param signature via adapter.
 *
 *   params = NULL          N=0 kernel, adapter ignores it
 *   params = &some_struct  N>0 kernel, adapter unpacks it
 *
 * intptr_t return: Safely holds int32_t from real kernels (widening).
 * void* pointers: Generic type support ( float, __fp16, int16_t, int32_t).
 * size_t size: Compatible with uint32_t, int32_t, int.
 *============================================================================*/

typedef intptr_t (*qhl_unary_func_t)(void*  input,
                                     void*  output,
                                     size_t size,
                                     void*  params);

typedef intptr_t (*qhl_binary_func_t)(void*  input1,
                                      void*  input2,
                                      void*  output,
                                      size_t size,
                                      void*  params);                                     


/*=============================================================================
 * SECTION 3.5: CACHE HINT STRUCTURE
 *
 * Optional metadata for cache flushing calculations.
 * Used by params struct to specify actual input sizes.
 *
 * For matrix-vector multiply:
 *   input1_multiplier = M * N (fixed)
 *   input2_multiplier = M (fixed)
 *   input2_variable_factor = 0 (not used)
 *
 * For matrix-matrix multiply:
 *   input1_multiplier = M * K (fixed)
 *   input2_multiplier = 0 (not used)
 *   input2_variable_factor = K (variable: K * size)
 *
 * For vector operations (NULL params):
 *   Not used - falls back to default calculation
 *============================================================================*/

typedef struct {
    uint32_t input1_multiplier;      /**< Fixed multiplier for input1 */
    uint32_t input2_multiplier;      /**< Fixed multiplier for input2 */
    uint32_t input2_variable_factor; /**< Variable factor for input2 (e.g., K for matrix-matrix) */
} qhl_cache_hint_t;


/*=============================================================================
 * SECTION 4: JOB STRUCTURE
 *
 *   SHARED  (same value for all workers): func, input, size, params, token
 *   PRIVATE (different per worker):       output, result
 *============================================================================*/

typedef struct {
    qhl_unary_func_t    func;    /**< Kernel or adapter to run              */
    void*               input;   /**< Shared read-only input array          */
    void*               output;  /**< This worker's private output buffer   */
    size_t              size;    /**< Full element count - NOT a chunk      */
    size_t              input_element_size;
    size_t              output_element_size;
    void*               params;  /**< Extra config params (NULL if none)    */
    worker_synctoken_t* token;   /**< Shared sync token                     */
    intptr_t            result;  /**< Return value from kernel call         */
} qhl_wp_job_t;



typedef struct {
    qhl_binary_func_t   func;
    void*               input1;               /* shared input array 1 */
    void*               input2;               /* shared input array 2 */
    void*               output;               /* private per worker   */
    size_t              size;
    size_t              input1_element_size;
    size_t              input2_element_size;
    size_t              output_element_size;
    void*               params;
    worker_synctoken_t* token;
    intptr_t            result;
} qhl_wp_binary_job_t;


static inline uint32_t qhl_wp_query_hardware_threads(void);


/* Add a global variable to store thread count */
static uint32_t QHL_WP_REQUESTED_THREADS = 1;  /* Default: single-threaded */

// setter function to update the thread count 
static inline void qhl_wp_set_num_threads(uint32_t threads) {
    QHL_WP_REQUESTED_THREADS = threads;
}

/* ===========================================================================
* 
* Configure the number of worker threads
* Uses the thread count set via qhl_wp_set_num_threads() or defaults to 1.
* Validates against actual hardware capabilities queried via QURT API.
* =============================================================================*/

static inline void qhl_wp_init_num_threads(void) {
    uint32_t requested_threads = QHL_WP_REQUESTED_THREADS;  // Use global
    if (requested_threads == 0) {
        FARF(HIGH, "[QHL_WP] QHL_WP_NUM_THREADS not set, using default (1 thread)");
        requested_threads =1;
        return;
    }
    uint32_t hw_max_threads = qhl_wp_query_hardware_threads();
    if (hw_max_threads == 0) {
        hw_max_threads = 1;
    }
    if (requested_threads != NULL && requested_threads > 0) {
        FARF(HIGH, "[QHL_WP] Requested threads: %u, Hardware max: %u", requested_threads, hw_max_threads);
        if (requested_threads > hw_max_threads) {
            FARF(HIGH, "[QHL_WP] WARNING: Requested %u thread(s) exceeds hardware maximum (%u). "
                    "Clamping to %u thread(s).",
                requested_threads, hw_max_threads, hw_max_threads);
            requested_threads = hw_max_threads;
            QHL_WP_MAX_WORKERS = hw_max_threads;
        } else {
            FARF(HIGH, "[QHL_WP] Configuration: Using %u worker thread(s) "
                "(hardware max: %u)", requested_threads, hw_max_threads);    
            QHL_WP_MAX_WORKERS = requested_threads;
        }
    }
}


/* ===========================================================================
* 
* Query actual hardware thread count.
* Attempts to query the actual number of available hardware threads
* from the qurt_sysenv_get_max_hw_threads(). Falls back to
* 1 (default) if function is unavailable.
* =============================================================================*/

static inline uint32_t qhl_wp_query_hardware_threads(void) {
    qurt_sysenv_max_hthreads_t mhwt;
    uint32_t num_hw_threads = 1; // default value
    int status;
    status = qurt_sysenv_get_max_hw_threads(&mhwt);
    if (status == QURT_EOK && mhwt.max_hthreads > 0) {
        num_hw_threads = mhwt.max_hthreads;
    }
    return num_hw_threads;
}

/*=============================================================================
 * SECTION 5: WORKER CALLBACK
 *
 * Called by each worker thread after worker_pool_submit() wakes it up.
 * Runs the kernel QHL_WP_ITERATIONS times then signals done.
 * All workers run simultaneously - each writes to its own output buffer.
 *============================================================================*/

static void qhl_wp_worker_cb(void* data)
{
    qhl_wp_job_t* job = (qhl_wp_job_t*)data;

    for (int i = 0; i < QHL_WP_ITERATIONS; ++i) {
        
        #if __hexagon__
        /* This block ONLY exists when hexagon-clang compiles.
         * On x86/ARM: preprocessor removes this entirely.
         * On Hexagon DSP: flushes cache before every call. */
        hexagon_buffer_cleaninv(
            (uint8_t*)job->input,
            job->size * job->input_element_size);
        #endif
        
        job->result = job->func(job->input,
                                job->output,
                                job->size,
                                job->params);
    }

    /* Decrement shared countdown. Last worker wakes main thread. */
    worker_pool_synctoken_jobdone(job->token);
}


static void qhl_wp_binary_worker_cb(void* data)
{
    qhl_wp_binary_job_t* job = (qhl_wp_binary_job_t*)data;

    for (int i = 0; i < QHL_WP_ITERATIONS; ++i) {
       #if __hexagon__
        
        size_t input1_bytes = job->size * job->input1_element_size;
        size_t input2_bytes = job->size * job->input2_element_size;
        
        if (job->params != NULL) {
            qhl_cache_hint_t* hint = (qhl_cache_hint_t*)job->params;
            
            if (hint->input1_multiplier > 0) {
                input1_bytes = hint->input1_multiplier * job->input1_element_size;
            }
            
            if (hint->input2_multiplier > 0) {
                /* Fixed multiplier */
                input2_bytes = hint->input2_multiplier * job->input2_element_size;
            } else if (hint->input2_variable_factor > 0) {
                /* Variable multiplier: factor × size */
                input2_bytes = hint->input2_variable_factor * job->size * job->input2_element_size;
            }
        }
        
        hexagon_buffer_cleaninv((uint8_t*)job->input1, input1_bytes);
        hexagon_buffer_cleaninv((uint8_t*)job->input2, input2_bytes);
        #endif

        job->result = job->func(job->input1,
                                job->input2,
                                job->output,
                                job->size,
                                job->params);
    }
    worker_pool_synctoken_jobdone(job->token);
}


/*=============================================================================
 *
 * This function executes a unary kernel (or adapter) on multiple worker threads
 * simultaneously. Each worker processes the same input array and writes to its
 * own private output buffer. The function handles memory allocation, worker pool
 * initialization, job submission, synchronization, and metrics collection.
 *
 * @param func          Kernel or adapter function pointer
 * @param input         Shared read-only input array
 * @param size          Number of elements in the input array.
 * @param input_element_size  Size of each input element in bytes
 * @param output_element_size  Size of each output element in bytes
 * @param params        NULL for N=0 kernels, &struct for N>0 kernels
 * @param result        Pointer to result struct to fill with metrics.
 *
 * @return  0   All workers completed successfully
 * @return -1   Invalid parameters or worker pool init failed
 * @return -2   One or more workers returned a non-zero error code
 *============================================================================*/

static inline int32_t qhl_wp_run_unary(
    qhl_unary_func_t  func,
    void*             input,
    size_t            size,
    size_t            input_element_size,
    size_t            output_element_size,
    void*             params,
    qhl_wp_result_t*  result)
{
    /* --- Validate --- */
    if (func == NULL || input == NULL || size == 0 || input_element_size == 0)
        return -1;

    // Intialize the num of threads to use.
    qhl_wp_init_num_threads();
    
    uint32_t num_workers = QHL_WP_MAX_WORKERS;

    /* --- Allocate one private output buffer per worker --- */
    void*    out[num_workers];
    uint32_t n_alloc = 0;

    for (uint32_t i = 0; i < num_workers; i++) {
        out[i] = malloc(size * output_element_size);
        if (out[i] == NULL) {
            for (uint32_t j = 0; j < n_alloc; j++) free(out[j]);
            return -1;
        }
        n_alloc++;
    }

    /* --- Init worker pool --- */
    worker_pool_context_t ctx;
    if (worker_pool_init(&ctx) != 0) {
        for (uint32_t i = 0; i < num_workers; i++) free(out[i]);
        return -1;
    }

    /* --- Init sync token: counts down from num_workers to 0 --- */
    worker_synctoken_t token;
    worker_pool_synctoken_init(&token, num_workers);

    /* --- Setup one job per worker --- */
    qhl_wp_job_t jobs[num_workers];

    for (uint32_t i = 0; i < num_workers; i++) {
        jobs[i].func   = func;     /* same kernel/adapter - all workers */
        jobs[i].input  = input;    /* same shared input   - READ ONLY   */
        jobs[i].output = out[i];   /* own private output buffer         */
        jobs[i].size   = size;     /* full array - NOT a chunk          */
        jobs[i].input_element_size = input_element_size;
        jobs[i].output_element_size = output_element_size;
        jobs[i].params = params;   /* NULL or &struct                   */
        jobs[i].token  = &token;
        jobs[i].result = 0;
    }

    /* --- Timing start ---
     * Captured just before first submit.
     * All workers start nearly simultaneously after this point. */
    measurement_start();

    /* --- Submit all jobs (NON-BLOCKING per submit) ---
     * Each worker_pool_submit():
     *   1. Puts job in queue
     *   2. Wakes up a worker thread
     *   3. Returns immediately to main thread
     * Worker starts executing qhl_wp_worker_cb() in background. */
    for (uint32_t i = 0; i < num_workers; i++) {
        worker_pool_job_t wp_job;
        wp_job.fptr = qhl_wp_worker_cb;
        wp_job.dptr = &jobs[i];

        if (worker_pool_submit(ctx, wp_job) != 0) { /* submit failed*/
            if (i > 0) {
                worker_pool_synctoken_init(&token, i); /*initialize to the only nuber of worker submitted successfully*/
                worker_pool_synctoken_wait(&token); /* Avoid deadlock*/
            }
            worker_pool_deinit(&ctx);
            for (uint32_t j = 0; j < num_workers; j++) free(out[j]);
            return -1;
        }
    }

    /* --- Wait for ALL workers to finish (BLOCKING) ---
     * Main thread sleeps here.
     * Each worker calls jobdone() → decrements countdown.
     * Last worker (countdown=0) wakes main thread. */
    worker_pool_synctoken_wait(&token);

    /* --- Timing end ---
     * ALL workers guaranteed done at this point. */
    measurement_finish();

    /* --- Check kernel return values --- */
    int32_t rc = 0;
    for (uint32_t i = 0; i < num_workers; i++) {
        if (jobs[i].result != 0) {
            printf("[QHL_WP] Worker %u kernel returned error (rc=%ld)\n",
                   i, (long)jobs[i].result);
            rc = -2;
            break;
        }
    }

    /* --- Fill result struct ---
     * Caller macro decides how to print.
     * NULL result means caller does not need metrics. */
    if (rc == 0 && result != NULL) {
        result->cpc  = (double)measurement_get_cycles() / QHL_WP_ITERATIONS;
        result->cpm  = result->cpc  / (double)(size*num_workers);
        result->uspc = measurement_get_us()             / QHL_WP_ITERATIONS;
        result->uspm = result->uspc / (double)(size*num_workers);
    }

    /* --- Cleanup --- */
    worker_pool_deinit(&ctx);
    for (uint32_t i = 0; i < num_workers; i++) free(out[i]);

    return rc;
}

/*=============================================================================
 *
 * This function executes a binary kernel (or adapter) on multiple worker threads
 * simultaneously. Each worker processes the same two input arrays and writes to
 * its own private output buffer.
 *
 * @param func          Kernel or adapter function pointer
 * @param input         First shared read-only input array
 * @param input         Second shared read-only input array
 * @param size          Number of elements
 * @param input1_element_size  size of each input element in bytes
 * @param input2_element_size  size of each input element in bytes
 * @param output_element_size  size of each output element in bytes
 * @param params        NULL for N=0 kernels, &struct for N>0 kernels
 * @param result        Pointer to result struct to fill with metrics
 *
 * @return  0   All workers completed successfully
 * @return -1   Invalid parameters or worker pool init failed
 * @return -2   One or more workers returned a non-zero error code
 *============================================================================*/

static inline int32_t qhl_wp_run_binary(
    qhl_binary_func_t  func,
    void*              input1,
    void*              input2,
    size_t             size,
    size_t             input1_element_size,
    size_t             input2_element_size,
    size_t             output_element_size,
    void*              params,
    qhl_wp_result_t*   result)
{
    if (func == NULL || input1 == NULL || input2 == NULL || size == 0)
        return -1;

    // Intialize the num of threads to use.
    qhl_wp_init_num_threads();
    uint32_t num_workers = QHL_WP_MAX_WORKERS;

    /* allocate private output per worker */
    void*    out[num_workers];
    uint32_t n_alloc = 0;
    for (uint32_t i = 0; i < num_workers; i++) {
        out[i] = malloc(size * output_element_size);
        if (out[i] == NULL) {
            for (uint32_t j = 0; j < n_alloc; j++) free(out[j]);
            return -1;
        }
        n_alloc++;
    }

    worker_pool_context_t ctx;
    if (worker_pool_init(&ctx) != 0) {
        for (uint32_t i = 0; i < num_workers; i++) free(out[i]);
        return -1;
    }

    worker_synctoken_t token;
    worker_pool_synctoken_init(&token, num_workers);

    qhl_wp_binary_job_t jobs[num_workers];
    for (uint32_t i = 0; i < num_workers; i++) {
        jobs[i].func                 = func;
        jobs[i].input1               = input1;   /* shared - READ ONLY */
        jobs[i].input2               = input2;   /* shared - READ ONLY */
        jobs[i].output               = out[i];   /* private per worker */
        jobs[i].size                 = size;
        jobs[i].input1_element_size  = input1_element_size;
        jobs[i].input2_element_size  = input2_element_size;
        jobs[i].output_element_size  = output_element_size;
        jobs[i].params               = params;
        jobs[i].token                = &token;
        jobs[i].result               = 0;
    }

    measurement_start();

    for (uint32_t i = 0; i < num_workers; i++) {
        worker_pool_job_t wp_job;
        wp_job.fptr = qhl_wp_binary_worker_cb;
        wp_job.dptr = &jobs[i];
        if (worker_pool_submit(ctx, wp_job) != 0) {
            if (i > 0) {
                worker_pool_synctoken_init(&token, i);
                worker_pool_synctoken_wait(&token);
            }
            worker_pool_deinit(&ctx);
            for (uint32_t j = 0; j < num_workers; j++) free(out[j]);
            return -1;
        }
    }

    worker_pool_synctoken_wait(&token);
    measurement_finish();

    int32_t rc = 0;
    for (uint32_t i = 0; i < num_workers; i++) {
        if (jobs[i].result != 0) {
            printf("[QHL_WP] Worker %u binary kernel error (rc=%ld)\n",
                   i, (long)jobs[i].result);
            rc = -2;
            break;
        }
    }

    if (rc == 0 && result != NULL) {
        result->cpc  = (double)measurement_get_cycles() / QHL_WP_ITERATIONS;
        result->cpm  = result->cpc  / (double)(size*num_workers);
        result->uspc = measurement_get_us()             / QHL_WP_ITERATIONS;
        result->uspm = result->uspc / (double)(size*num_workers);
    }

    worker_pool_deinit(&ctx);
    for (uint32_t i = 0; i < num_workers; i++) free(out[i]);
    return rc;
}



/*=============================================================================
 * SECTION 7: PUBLIC MACROS
 * User-facing macros for benchmarking QHL kernels.
 * All macros call the same underlying qhl_wp_run_unary() or qhl_wp_run_binary()

 *============================================================================*/

/*-----------------------------------------------------------------------------
 * QHL_WP_RUN_SCALAR
 *
 * Benchmarks a unary kernel at a SINGLE FIXED ARRAY SIZE.
 * 
 * Use this macro for:
 *   - Quick performance validation at one representative size
 *   - CI/CD pipelines requiring fast feedback
 *   - Comparing performance before/after optimization at one size
 * 
 * Parameters:
 *   func         - Kernel or adapter function pointer
 *   input        - Input array (shared, read-only)
 *   size         - Number of elements
 *   input_type   - Data type of input (e.g., float, __fp16, int16_t)
 *   output_type  - Data type of output
 *   params       - Extra parameters (NULL for N=0 kernels, &struct for N>0)
 * 
 * Output:
 *         Single line with performance metrics.
 *---------------------------------------------------------------------------*/
#define QHL_WP_RUN_UNARY_SINGLE_SIZE(func, input, size, input_type, output_type, params)       \
do {                                                                           \
    qhl_wp_result_t _r = {0.0, 0.0, 0.0, 0.0};                                \
    int32_t _rc = qhl_wp_run_unary(                                            \
        (qhl_unary_func_t)(func),                                              \
        (void*)(input),                                                        \
        (size_t)(size),                                                        \
        (size_t)sizeof(input_type),                                            \
        (size_t)sizeof(output_type),                                            \
        (void*)(params),                                                       \
        &_r);                                                                  \
    if (_rc == 0) {                                                            \
        FARF(HIGH,                                                             \
             "  %11.4f CPC  %11.4f MPS  |  %11.4f CPM  %11.4f MPSpm  | "      \
             "length = %u",                                                 \
             _r.cpc, 1.0/_r.uspc, _r.cpm, 1.0/_r.uspm, (size_t)(size));       \
        }                                                                      \
} while(0)              

/* ------------------------------------------------------------------------------ 
 *
 * Benchmarks a binary kernel at a SINGLE FIXED ARRAY SIZE.
 * 
 * Use this macro for:
 *   - Quick performance validation of binary operations at one size
 * 
 * Parameters:
 *   func         - Binary kernel or adapter function pointer
 *   input1       - First input array (shared, read-only)
 *   input2       - Second input array (shared, read-only)
 *   size         - Number of elements
 *   in1_type     - Data type of input1
 *   in2_type     - Data type of input2
 *   out_type     - Data type of output
 *   params       - Extra parameters (NULL for N=0 kernels, &struct for N>0)
 *----------------------------------------------------------------------------------*/
#define QHL_WP_RUN_BINARY_SINGLE_SIZE(func, input1, input2, size,           \
                                  in1_type, in2_type, out_type,        \
                                  params)                 \
do {                                                                   \
    qhl_wp_result_t _r = {0.0, 0.0, 0.0, 0.0};                        \
    int32_t _rc = qhl_wp_run_binary(                                   \
                      (qhl_binary_func_t)(func),                       \
                      (void*)(input1),                                 \
                      (void*)(input2),                                 \
                      (size_t)(size),                                  \
                      (size_t)sizeof(in1_type),                        \
                      (size_t)sizeof(in2_type),                        \
                      (size_t)sizeof(out_type),                        \
                      (void*)(params),                                 \
                      &_r);                                            \
    if (_rc == 0)                                                      \
        printf("  %11.4f CPC  %11.4f MPS  |"                          \
               "  %11.4f CPM  %11.4f MPSpm  | length = %u\n",         \
               _r.cpc, 1.0/_r.uspc, _r.cpm, 1.0/_r.uspm,             \
               (unsigned int)(size));                                  \
    else                                                               \
        printf("[QHL_WP] ERROR: " #func " failed rc=%d\n", _rc);      \
} while(0)





/*-----------------------------------------------------------------------------
 *
 * Benchmarks a unary kernel across FIXED ARRAY SIZES.
 * 
 * Use this macro for:
 *   - Comprehensive performance scaling analysis
 *   - Detecting cache effects (L1, L2, L3 misses)
 *   - Evaluating vectorization efficiency at various scales
 *   - Detailed performance characterization
 *   - Detecting size-dependent performance regressions
 * 
 * Parameters:
 *   func         - Kernel or adapter function pointer
 *   input        - Input array (shared, read-only)
 *   input_type   - Data type of input
 *   output_type  - Data type of output
 *   params       - Extra parameters
 *   lengths      - Array of sizes to benchmark
 *   vec_len      - Number of sizes in lengths array
 *---------------------------------------------------------------------------*/
#define QHL_WP_RUN_UNARY_MULTI_SIZE(func, input, input_type, output_type, params,                          \
                          lengths, vec_len)                       \
do {                                                                           \
    double   _cpc_sum  = 0.0;                                                  \
    double   _uspc_sum = 0.0;                                                  \
    uint64_t _len_sum  = 0;                                                    \
    for (uint32_t _li = 0; _li < (uint32_t)(vec_len); _li++) {                \
        size_t _len = (size_t)(lengths)[_li];                                  \
        qhl_wp_result_t _r = {0.0, 0.0, 0.0, 0.0};                            \
        int32_t _rc = qhl_wp_run_unary(                                        \
                          (qhl_unary_func_t)(func),                            \
                          (void*)(input),                                      \
                          _len,                                                \
                          (size_t)sizeof(input_type),                                \
                          (size_t)sizeof(output_type),                                \
                          (void*)(params),                                     \
                          &_r);                                                \
        if (_rc == 0) {                                                        \
            FARF(HIGH,"  %11.4f CPC  %11.4f MPS  |"                              \
                   "  %11.4f CPM  %11.4f MPSpm  | length = %u",            \
                   _r.cpc, 1.0/_r.uspc, _r.cpm, 1.0/_r.uspm, (unsigned int)_len);          \
            _cpc_sum  += _r.cpc;                                               \
            _uspc_sum += _r.uspc;                                              \
            _len_sum  += _len;                                                 \
        }                                                                      \
    }                                                                          \
    if (_len_sum > 0)                                                          \
        FARF(HIGH,"\nSummary:\n"                                                  \
               "  %11.4f CPC  %11.4f MPS  |"                                  \
               "  %11.4f CPM  %11.4f MPSpm  | total length = %llu",         \
               _cpc_sum,  1.0/_uspc_sum,                                       \
               _cpc_sum  / (double)_len_sum,                                   \
               _uspc_sum / (double)_len_sum,                                   \
               (unsigned long long)_len_sum);                                  \
} while(0)


/* ------------------------------------------------------------------------------------
* 
* Benchmarks a binary kernel across MULTIPLE ARRAY SIZES.
* 
* Use this macro for:
*   - Comprehensive scaling analysis of binary operations
*   - Performance characterization across different workload sizes
*
* Parameters:
*   func         - Binary kernel or adapter function pointer
*   input1       - First input array (shared, read-only)
*   input2       - Second input array (shared, read-only)
*   in1_type     - Data type of input1
*   in2_type     - Data type of input2
*   out_type     - Data type of output
*   params       - Extra parameters
*   lengths      - Array of sizes to benchmark
*   vec_len      - Number of sizes in lengths array
* -------------------------------------------------------------------------------------------*/

#define QHL_WP_RUN_BINARY_MULTI_SIZE(func, input1, input2,                \
                                  in1_type, in2_type, out_type,       \
                                  params, lengths, vec_len)                        \
do {                                                                   \
    double   _cpc_sum  = 0.0;                                          \
    double   _uspc_sum = 0.0;                                          \
    uint64_t _len_sum  = 0;                                            \
    for (uint32_t _li = 0; _li < (uint32_t)(vec_len); _li++) {        \
        size_t _len = (size_t)(lengths)[_li];                          \
        qhl_wp_result_t _r = {0.0, 0.0, 0.0, 0.0};                    \
        int32_t _rc = qhl_wp_run_binary(                               \
                          (qhl_binary_func_t)(func),                   \
                          (void*)(input1),                             \
                          (void*)(input2),                             \
                          _len,                                        \
                          (size_t)sizeof(in1_type),                    \
                          (size_t)sizeof(in2_type),                    \
                          (size_t)sizeof(out_type),                    \
                          (void*)(params),                             \
                          &_r);                                        \
        if (_rc == 0) {                                                \
            printf("  %11.4f CPC  %11.4f MPS  |"                      \
                   "  %11.4f CPM  %11.4f MPSpm  | length = %u\n",     \
                   _r.cpc, 1.0/_r.uspc, _r.cpm, 1.0/_r.uspm,         \
                   (unsigned int)_len);                                \
            _cpc_sum  += _r.cpc;                                       \
            _uspc_sum += _r.uspc;                                      \
            _len_sum  += _len;                                         \
        }                                                              \
    }                                                                  \
    if (_len_sum > 0) {                                                \
        printf("\nSummary:\n");                                        \
        printf("  %11.4f CPC  %11.4f MPS  |"                          \
               "  %11.4f CPM  %11.4f MPSpm  | total length = %llu\n", \
               _cpc_sum,  1.0/_uspc_sum,                               \
               _cpc_sum  / (double)_len_sum,                           \
               _uspc_sum / (double)_len_sum,                           \
               (unsigned long long)_len_sum);                          \
    }                                                                  \
} while(0)


#ifdef __cplusplus
}
#endif

#endif /* QHL_WORKER_POOL_FRAMEWORK_H */

