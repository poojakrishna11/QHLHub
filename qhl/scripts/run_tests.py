import os
import argparse
import sys
import importlib.util
from dictionary_kernels import dict_kernels

HEXAGON_SDK_ROOT = os.environ.get('HEXAGON_SDK_ROOT')
SCALAR_TESTS_LOCATION = os.path.join(HEXAGON_SDK_ROOT, 'libs', 'qhl', 'scalar', 'tests')
VECTOR_TESTS_LOCATION = os.path.join(HEXAGON_SDK_ROOT, 'libs', 'qhl', 'vector', 'tests')

SCALAR_TEST_SCRIPT = os.path.join(SCALAR_TESTS_LOCATION, 'run_tests_dsp.py')
VECTOR_TEST_SCRIPT = os.path.join(VECTOR_TESTS_LOCATION, 'run_tests_dsp_hvx.py')



sys.path.append(SCALAR_TESTS_LOCATION)
sys.path.append(VECTOR_TESTS_LOCATION)


def load_module(module_name, file_path):
    spec = importlib.util.spec_from_file_location(module_name, file_path)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module

# arguments parser
def common_args(parser):
    parser.add_argument("--arch", required=True, dest='arch_version', choices=["v68","v69","v73","v75","v79","v81"], help='Specify arch Versions of DSP')
    parser.add_argument("--sim", action='store_true', dest='run_sim', help='Run the tests on the simulator')
    parser.add_argument("--clean", action='store_true', dest='clean_build', help='Clean the build')
    parser.add_argument("--benchmark", dest="run_benchmark", action='store_true', help= "Run only the benchmark tests")
    parser.add_argument("--lib", type=str, dest="lib_name", help="Run all the testcases for these lib")
    parser.add_argument("--test-name", type=str, dest= "test_name", help="Run the testcases specified")
    parser.add_argument("--domain", type=int, default=3, dest = "domain", help="Specify the domain on which test needs to be run")
    parser.add_argument("--unsigned-pd", type=int, choices=[0,1], dest = "unsigned_pd", help = "specify to run test on unsigned PD")
    parser.add_argument("--hvx", dest='run_hvx', action='store_true', help="Build and run only the HVX testcases")
    

def main():
    parser = argparse.ArgumentParser(allow_abbrev=False, formatter_class=argparse.ArgumentDefaultsHelpFormatter, description="note: --arch is mandatory for running the script")
    common_args(parser)
    global options
    options = parser.parse_args()
    
    
    if options.run_hvx:
        vector_test_module = load_module("vector_test_module", VECTOR_TEST_SCRIPT)
        module = vector_test_module
    else:
        scalar_test_module = load_module("scalar_test_module", SCALAR_TEST_SCRIPT)
        module = scalar_test_module
    
    # set the module according to the user args passed
    module.set_q6version(options.arch_version)

    # Arch is mandatory
    if not options.arch_version:
        print("ARCH is mandatory. Please check your flags.")
        sys.exit(1)

    # case: arch provided , clean_build flag set -> clean the build
    if options.clean_build:
        module.clean_build()
    # case: arch provided, lib_name passed-> Run the testcases for that libs
    elif options.lib_name:
        if options.run_sim: # for simulator
            if module.run_sub_lib(options.lib_name, options.run_benchmark, True) != 0:
                sys.exit(1)
        else: # for target
            if module.run_sub_lib(options.lib_name, options.run_benchmark) != 0:
                sys.exit(1)
    # case: arch provided, brnchmark flag set -> Run only the benchmark tests on sim else run all test on target
    elif options.run_benchmark:
        if options.run_sim:
            if module.run_benchmark_tests_on_simulator() !=0:
                sys.exit(1)
        else:
            if module.run_all(options.run_benchmark) != 0:
                sys.exit(1)
        # case: arch provided, single_test_run -> Run single test on sim or target
    elif options.test_name:
        # check if the testname is valid
        if options.run_hvx:
            if not dict_kernels.get(options.test_name):
                print("Test name not found or Invalid")
                sys.exit(1)
            try:
                if options.run_benchmark:
                    test_name = dict_kernels[options.test_name]["vector"]["bench"]
                else:
                    test_name = dict_kernels[options.test_name]["vector"]["accuracy"]
            except KeyError as e:
                print(f"Invalid test name or missing key: {e}")
                sys.exit(1)
            except Exception as e:
                print(f"Unexpected error: {e}")
                sys.exit(1)
        else:
            if not dict_kernels.get(options.test_name):
                print("Test name not found or Invalid")
                sys.exit(1)
            try:
                if options.run_benchmark:
                    test_name = dict_kernels[options.test_name]["scalar"]["bench"]            
                else:
                    test_name = dict_kernels[options.test_name]["scalar"]["accuracy"]
            except KeyError as e:
                print(f"Invalid test name or missing key: {e}")
                sys.exit(1)
            except Exception as e:
                print(f"Unexpected error: {e}")
                sys.exit(1)
            
        if test_name is None or test_name.strip() == "":
            print("Testcase is not found")
            sys.exit(1)
        if options.run_hvx: 
            parts = dict_kernels[options.test_name]['lib'].split('/',1)
            if not parts[0].endswith("_hvx"):
                parts[0] = f"{parts[0]}_hvx"
            test_type = "/".join(parts)
        else:
            test_type = dict_kernels[options.test_name]['lib']
        if options.run_sim: # for simulator
            if module.run_single_test_on_simulator(test_name, test_type, options.run_benchmark) != 0:
                sys.exit(1)
        else: # for Target
            if module.run_single_test(test_name, test_type, options.run_benchmark) != 0:
                sys.exit(1)
    # Case: arch provided , sim run flag set -> run accuracy testcases on simulator 
    elif options.run_sim:
        if module.run_accuracy_tests_on_simulator() != 0:
            sys.exit(1)
    # Case: arch provided, run all tests on target
    elif options.arch_version:
        if module.run_all(options.run_benchmark) != 0:
            sys.exit(1)
    else:
        print("Invalid argument combination. Please check your flags.")
        sys.exit(1)
    
    print('Completed executing tests')
    sys.exit(0)
    
if __name__ == "__main__":
    main()
