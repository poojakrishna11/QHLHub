# QHL HUB

**QHL HUB** is a consolidated repository for the Qualcomm Hexagon DSPs (v68 and above), combining both scalar libraries and vector libraries. It provides a comprehensive set of functions for mathematical computations, linear algebra, and digital signal processing, leveraging scalar instructions and HVX intrinsics to maximize performance and accuracy. Floating‑point vector libraries are supported on v68 and above.

Performance and accuracy are critical to every mathematical operation. Accordingly, most kernel sources are written in C and assembly language, while testcases are implemented using the gtest framework to ensure robust validation.

The QHL HUB libraries are organized into the following groups:

- **Scalar Math / Vector Math**
Common mathematical computations on real numbers, complex numbers, or vectors of fixed‑point and floating‑point data.

- **Scalar Complex**
Mathematical computations on complex numbers.

- **Scalar BLAS / Vector BLAS**
Basic linear algebra operations on scalars and vectors.

- **Scalar DSP / Vector DSP**
Digital signal processing operations on scalars and vectors of fixed‑point or floating‑point data.

## List of supported kernels

- The QHL Hub supported kernels are listed in ```docs/kernel_list_qhl.xls```

## Architectural Highlights

- **Modular Design** Libraries are organized into distinct groups, allowing developers to include only the components required for their application.
- **Extensible Interfaces** The HUB exposes well-defined kernel nomenclatures across scalar and HVX implementations.
- **Scalable Across DSP Architectures** Compatible with Hexagon DSP versions starting from v68 and onwards, with additional floating point HVX support.


## Folder Structure

The following directory layout shows how scalar and vector kernels, tests, and supporting scripts are organized within QHL HUB: 

```

HEXAGON_SDK_ROOT/
└── libs/
    └── qhl/
        ├── scalar/
        │   ├── inc/
        │   ├── src/
        │   ├── tests/
        │   │   └── run_tests_dsp.py
        │   └── CMakeLists.txt
        ├── vector/
        │   ├── inc/
        │   ├── src/
        │   ├── tests/
        │   │   └── run_tests_dsp_hvx.py
        │   └── CMakeLists.txt
        ├── scripts/
        │   ├── run_tests.py
        │   └── kernel_dictionary.py
    ├── README.md

```

## Prerequisites

Before using QHL HUB, ensure the following: 
- Install the **Hexagon SDK** version **6.5.0.0** or later (QHL HUB is supported from 6.5.0.0 onwards).
- Run the **setup script** provided with the SDK. 
- Verify that your **Python version is 3.11 or greater**: ```bash python --version```
- Remove the legacy qhl folder from HEXAGON_SDK_ROOT/libs, and clone this project under the same location.


## Naming convention

QHL HUB follows a consistent naming convention for all library functions to ensure clarity and maintainability across scalar and vector implementations.
The general format is:

qhl_[_<output_format>]_<function_description>_<input_format>
- `<output_format>` is optional and used only when the input and output formats differ.
- `<function description>` provides a brief description of the operation.
- `<input_format>` specifies the format of the primary input argument.

### Allowed Variants

| Variant        | Allowed values         |
|----------------|------------------------|
| output_format  | af, ah, ach, acf, f, h |
| input_format   | af, ah, ach, acf, f, h |


### Abbreviation Reference

| Abbreviation | Description                                                |
|--------------|------------------------------------------------------------|
| a            | array                                                      |
| c            | complex                                                    |
| f            | single‑precision float                                     |
| hf           | half‑precision float                                       |
| h            | fixed‑point or integer type (commonly 16‑bit, but not always) |

**Note:** When a function takes multiple input arguments, the `input_format` refers only to the format of the main argument.

Example: qhl_abs_h: It takes a 16‑bit fixed‑point integer as input and returns its absolute value as a 16‑bit unsigned integer.


## Build instructions

QHL HUB supports building both **scalar** and **vector** libraries.

### Build Scalar Libraries
To build all scalar libraries, run:

    cd $HEXAGON_SDK_ROOT/libs/qhl/scalar
    build_cmake hexagon DSP_ARCH=v68

### Build Vector Libraries
To build all vector libraries, run:

    cd $HEXAGON_SDK_ROOT/libs/qhl/vector
    build_cmake hexagon DSP_ARCH=v68

### Clean Build 
To clean all binaries, run:

    build_cmake hexagon_clean DSP_ARCH=v68

### Build artifacts
After a successful build, binaries are generated under:

    $HEXAGON_SDK_ROOT/libs/qhl/scalar/
    $HEXAGON_SDK_ROOT/libs/qhl/vector/

## Running an Example 

After building the libraries, you can run the generated binaries using the **Run Main on Hexagon Utility**. Below are examples for running on the **target device** and on the **Hexagon Simulator** for `qhl_abs_af` kernel.

### On Target Device

adb shell mkdir -p /vendor/qhl/qhmath
adb shell cp -v //vendor/bin/*run_main_on_hexagon* /vendor/qhl/qhmath/
adb shell chmod 777 /vendor/qhl/qhmath/run_main_on_hexagon
adb push C:\Qualcomm\Hexagon_SDK\6.5.0.0\libs\qhl\scalar\tests/output/dsp/qhmath/test_abs_af_qhl.so /vendor/qhl/qhmath
echo 0x1f > /vendor/lib/rfsa/dsp/sdk/run_main_on_hexagon.far
export DSP_LIBRARY_PATH=/vendor/lib/rfsa/dsp/sdk && cd //vendor/qhl/qhmath && ./run_main_on_hexagon 3 //vendor/qhl/qhmath/test_abs_af_qhl.so unsigned_pd=1

### On Hexagon Simulator

C:\Qualcomm\Hexagon_SDK\6.5.0.0\tools\HEXAGON_Tools\19.0.04\Tools\bin\hexagon-sim -mv73na_1 --quiet --simulated_returnval --usefs C:\Qualcomm\Hexagon_SDK\6.5.0.0\libs\qhl\scalar\hexagon_ReleaseG_toolv19_v73 --cosim_file C:\Qualcomm\Hexagon_SDK\6.5.0.0\libs\qhl\scalar\hexagon_ReleaseG_toolv19_v73/q6ss.cfg --l2tcm_base 0xd800 --subsystem_base 0xFC90 --rtos C:\Qualcomm\Hexagon_SDK\6.5.0.0\libs\qhl\scalar\hexagon_ReleaseG_toolv19_v73/osam.cfg C:\Qualcomm\Hexagon_SDK\6.5.0.0\rtos\qurt\computev73\sdksim_bin\runelf.pbn -- C:\Qualcomm\Hexagon_SDK\6.5.0.0/libs/run_main_on_hexagon/ship/hexagon_toolv19_v73/run_main_on_hexagon_sim -- C:\Qualcomm\Hexagon_SDK\6.5.0.0\libs\qhl\scalar\tests\output\sim\qhmath\test_abs_af_qhl.so 


These examples demonstrate how to integrate and call the scalar and vector libraries in practice. Use them as a reference for building your own applications.

## Running unit tests

Each library includes both **accuracy tests** and **benchmark tests** to ensure correctness and performance. All tests are implemented using the **gtest framework** for robustness and maintainability.
The script `run_tests.py`, located in: `$HEXAGON_SDK_ROOT/libs/qhl/scripts/` is used to invoke the test cases on both **target** and the **simulator**.

It automates the following steps: 
- Runs accuracy tests on simulator and Target.
- Runs benchmark tests on Simulator and Target.
- Runs tests from a specific sub-library (math/blas/dsp etc), or a single test as per user's choice. 
- Validates results via gtest framework.

Usage of the Script is as follows, which is displayed by using the -h option

    run_tests.py [-h] --arch {v68,v69,v73,v75,v79,v81,v85} [--sim] [--clean] [--benchmark] [--lib LIB_NAME]
                        [--test-name TEST_NAME] [--domain DOMAIN] [--unsigned-pd {0,1}] [--hvx]

    note: --arch is mandatory for running the script

    options:
    -h, --help            show this help message and exit
    --arch {v68,v69,v73,v75,v79,v81,v85}
                            Specify arch Versions of DSP (default: None)
    --sim                 Run the tests on the simulator (default: False)
    --clean               Clean the build (default: False)
    --benchmark           Run only the benchmark tests (default: False)
    --lib LIB_NAME        Run all the testcases for these lib (default: None)
    --test-name TEST_NAME
                            Run the testcases specified (default: None)
    --domain DOMAIN       Specify the domain on which test needs to be run (default: 3)
    --unsigned-pd {0,1}   specify to run test on unsigned PD (default: None)
    --hvx                 Build and run only the HVX testcases (default: False)

### Examples
- **Run accuracy tests for all libraries on target**
    python run_tests.py --arch v68
- **Run accuracy tests for all libraries on simulator**
    python run_tests.py --arch v68 --sim
- **Run benchmark tests for all libraries**
    python run_tests.py --arch v68 --benchmark
- **Run tests for a specific library**
    python run_tests.py --arch v68 --lib qhblas
- **Run a specific test**
	python run_tests.py --arch v68 --test-name qhl_abs_af
	***Note:*** Please refer to ```docs/kernel_list_qhl.xls``` for the test-name list.
    

### Roadmap

This initial release of **QHL HUB** focuses on introducing the repository and helping users get familiar with the scalar and vector kernels. At this stage, contributions are not yet enabled — the repo is being advertised to provide visibility and allow exploration.
**Note:** The 'QHL Hub' would be updated on a regular basis as changes are made.
 
In the next phase, we plan to enable contributions and expand functionality. Upcoming milestones include:
 
- **Contribution Guidelines**: Clear instructions for external developers to submit patches, improvements, and new kernels.
 
- **CI/CD Integration**: Automated builds and tests to ensure quality and consistency across contributions.
 
- **Extended Kernel Coverage**: Additional scalar and vector implementations for math, BLAS, DSP, and complex operations.
 
- **Documentation Enhancements**: More examples, usage guides, and developer notes to simplify onboarding.
 
- **Community Engagement**: Opening discussions, issue tracking, and feature requests to gather feedback and foster collaboration.
