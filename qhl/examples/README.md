# QHL Examples

This directory contains fully annotated reference templates for implementing new QHL kernels. These examples demonstrate best practices for scalar C, Hexagon assembly, HVX vectorized implementations,
and their corresponding accuracy and benchmark tests.

## Files

| File | Purpose |
|---|---|
| [`kernel_source.c`](kernel_source.c) | Annotated scalar C implementation template of a new `qhmath` function |
| [`kernel_asm.S`](kernel_asm.S) | Annotated Hexagon assembly implementation template of the same function |
| [`kernel_hvx.c`](kernel_hvx.c) | Annotated HVX (vector) implementation template for Hexagon v68+ |
| [`kernel_test.cpp`](kernel_test.cpp) | Annotated Google Test accuracy test template|
| [`kernel_bench.c`](kernel_bench.c) | Annotated benchmark test tempalte using QHL benchmark macros |

## How to use these templates

1. Pick the template(s) that match what you want to implement:
   - Pure C scalar function → `kernel_source.c`
   - Hexagon assembly → `kernel_asm.S`
   - HVX vectorized function → `kernel_hvx.c`
2. Copy the template to the correct source directory:
   ```
   scalar/src/<library>/<your_function_name>.c
   scalar/src/<library>/<your_function_name>.S
   vector/src/<library>_hvx/<your_function_name>.c
   ```
3. Copy the test templates to the correct test directory:
   ```
   scalar/tests/<library>/test_<name>_<type>.cpp
   scalar/tests/<library>/bench_<name>_<type>.c
   ```
4. Replace all occurrences of the example function name (e.g., `qhmath_example_f`) with your actual function name
5. Replace the example implementation with your own logic
6. Register your kernel in `scripts/dictionary_kernels.py` — see [contribution](../CONTRIBUTING.md##adding-a-new-kernel) for the exact format
7. Declare the function in the appropriate public header under:
   - `scalar/inc/<library>/`
   - `vector/inc/<library>_hvx/`
   Follow the structure described in [guidelines](../GUIDELINES.md)

7. Run the tests to verify correctness before opening a pull request

For the full contribution workflow and coding rules, see [contributions](../CONTRIBUTING.md) and [guidelines](../GUIDELINES.md).


## Tips

- Always follow [guidelines](../GUIDELINES.md) for naming, coding style, and test requirements
- Use existing kernels in the repository as additional reference implementations
- Start with the scalar implementation before adding assembly or HVX optimizations
