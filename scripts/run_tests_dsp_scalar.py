import os
import subprocess
import sys

from test_names_vs_type_scalar import testname_dict

DSP_OUT = '/vendor/qhl'

if 'HEXAGON_SDK_ROOT' not in os.environ:
    print('SDK environment not set up')
    exit(255)

HEXAGON_SDK_ROOT = os.environ.get('HEXAGON_SDK_ROOT')
TOOLS_VERSION = os.environ.get('DEFAULT_TOOLS_VARIANT')
Q6VERSION = sys.argv[1]
DSP_DOMAIN = 3

if Q6VERSION > 'v68':
    UNSIGNED_PD = 1
else:
    UNSIGNED_PD = 0

# Hexagon Simulator
DEFAULT_HEXAGON_TOOLS_ROOT = os.environ.get('DEFAULT_HEXAGON_TOOLS_ROOT')
if os.name == 'nt':
    DEFAULT_HEXAGON_TOOLS_ROOT=DEFAULT_HEXAGON_TOOLS_ROOT.replace("/","\\")
HEXAGON_SIM = os.path.join(DEFAULT_HEXAGON_TOOLS_ROOT, "Tools", "bin", "hexagon-sim")

REPORTS_DIR = 'test_results'
os.makedirs(REPORTS_DIR, exist_ok=True)
REPORT_NAME_DSP = 'report-tests-dsp.txt'
REPORT_NAME_SIM = 'report-tests-simulator.txt'

REPORT_DSP = os.path.join(REPORTS_DIR, REPORT_NAME_DSP)
REPORT_SIM = os.path.join(REPORTS_DIR, REPORT_NAME_SIM)

#Start with a new report everytime
if os.path.exists(REPORT_DSP):
    os.remove(REPORT_DSP)
if os.path.exists(REPORT_SIM):
    os.remove(REPORT_SIM)

if Q6VERSION == 'v81':
    HEX_SIM_ARG = f"-m{Q6VERSION}na_1 --quiet"
elif Q6VERSION == 'v79':
    HEX_SIM_ARG = f"-m{Q6VERSION}na_1 --quiet"
elif Q6VERSION == 'v75':
    HEX_SIM_ARG = f"-m{Q6VERSION}na_1 --quiet"
elif Q6VERSION == 'v73':
    HEX_SIM_ARG = f"-m{Q6VERSION}na_1 --quiet"
elif Q6VERSION == 'v69':
    HEX_SIM_ARG = f"-m{Q6VERSION}na --quiet"
elif Q6VERSION == 'v68':
    HEX_SIM_ARG = f"-m{Q6VERSION}n_1024 --quiet"
else:
    HEX_SIM_ARG = f"-m{Q6VERSION}a_1024 --quiet"

if Q6VERSION == 'v81':
    HEX_SIM_ARG_TIMING = f"-m{Q6VERSION}na_1 --timing --quiet"
elif Q6VERSION == 'v79':
    HEX_SIM_ARG_TIMING = f"-m{Q6VERSION}na_1 --timing --quiet"
elif Q6VERSION == 'v75':
    HEX_SIM_ARG_TIMING = f"-m{Q6VERSION}na_1 --timing --quiet"
elif Q6VERSION == 'v73':
    HEX_SIM_ARG_TIMING = f"-m{Q6VERSION}na_1 --timing --quiet"
elif Q6VERSION == 'v69':
    HEX_SIM_ARG_TIMING = f"-m{Q6VERSION}na --timing --quiet"
elif Q6VERSION == 'v68':
    HEX_SIM_ARG_TIMING = f"-m{Q6VERSION}n_1024 --quiet"
else:
    HEX_SIM_ARG_TIMING = f"-m{Q6VERSION}a_1024 --quiet"


def check_return_value(return_value, cmd):
    if return_value == 0:
        return 0
    else:
        print(f"Error executing {cmd}")
        return 1


def clean_tests(lib):
    print(f"Clean destination folder on the target for: {lib}" )
    with open(REPORT_DSP, "a") as f:
        f.write(f"Clean destination folder on the target for: {lib}\n")

    cmd = f"adb shell rm -rf /vendor/qhl/{lib}/"
    return_value = os.system(cmd)
    error = check_return_value(return_value, cmd)
    return error


def push_tests(lib):
    print(f"Push tests to the DSP target for: {lib}")
    print("Prepare loader for fast-RPC calls")
    with open(REPORT_DSP, "a") as f:
        f.write("Prepare loader for fast-RPC calls\n")

    cmd = f"adb shell mkdir -p /vendor/qhl/{lib}"
    return_value = os.system(cmd)
    error = check_return_value(return_value, cmd)
    if (error != 0):
        return error

    cmd = f"adb shell cp -v //vendor/bin/*run_main_on_hexagon* /vendor/qhl/{lib}/"
    return_value = os.system(cmd)
    error = check_return_value(return_value, cmd)
    if (error != 0):
        return error

    cmd = f"adb shell chmod 777 /vendor/qhl/{lib}/run_main_on_hexagon"
    return_value = os.system(cmd)
    error = check_return_value(return_value, cmd)
    if (error != 0):
        return error

    print(f"Push output/dsp/{lib} test executables to the target")
    with open(REPORT_DSP, "a") as f:
        f.write(f"Push output/dsp/{lib} test executables to the target\n")

    dir_path = 'output/dsp/' + lib
    for filename in os.listdir(dir_path):
        if filename.endswith(".so"):
            cmd = f"adb push output/dsp/{lib}/{filename} /vendor/qhl/{lib}"
            return_value = os.system(cmd)
            error = check_return_value(return_value, cmd)
            if (error != 0):
                return error

    return 0


def push_test_data(lib):
    cmd = f"adb shell mkdir -p /{DSP_OUT}/{lib}/test_data/outputs"
    return_value = os.system(cmd)
    error = check_return_value(return_value, cmd)
    if (error != 0):
        return error

    #Copy the inputs and refs folder to target.
    for data_folders in ['inputs', 'refs']:
        cmd = f"adb push {lib}/test_data/{data_folders} {DSP_OUT}/{lib}/test_data/"
        return_value = os.system(cmd)
        error = check_return_value(return_value, cmd)
        if (error != 0):
            return error

    return 0


def exec_tests(lib, tsttype):
    #Enable routing of runtime FARF messages to logcat
    command_string = "echo 0x1f > /vendor/lib/rfsa/dsp/sdk/run_main_on_hexagon.farf"
    try:
        process = subprocess.run(['adb', 'shell', command_string], check=True)
    except subprocess.CalledProcessError as e:
        print(f"Error: {e}")
        return 1

    print(f"Execute {tsttype} for library: {lib}")
    with open(REPORT_DSP, "a") as f:
        f.write(f"Execute {tsttype} for library: {lib}\n")

    #Path to the directory containing .so files
    dir_path = 'output/dsp/' + lib
    #Iterate over all files in the directory
    for filename in os.listdir(dir_path):
        #Check if filename ends with .so
        if filename.endswith(".so") and filename.startswith(tsttype):
            if lib == 'qhdsp/filters':
                for input_type in ['16bPCM', 'float']:
                    for filter_type in ['IIR', 'FIR']:
                        if filter_type.lower() in filename:
                            for variant in ['LPF_2kHz', 'HPF_10kHz']:
                                last_arg = '-fLP' if variant == 'LPF_2kHz' else '-fHP'
                                name_of_input = 'White_noise_m6dBFs_2s_1ch_48000_' + input_type + '.wav'
                                name_of_ref_output = 'White_noise_m6dBFs_2s_1ch_48000_' + input_type + '_' + filter_type + '_' + variant + '_REF.wav'
                                name_of_C_output = 'White_noise_m6dBFs_2s_1ch_48000_' + input_type + '_' + filter_type + '_' + variant + '_DUT_C.wav'
                                name_of_ASM_output = 'White_noise_m6dBFs_2s_1ch_48000_' + input_type + '_' + filter_type + '_' + variant + '_DUT_ASM.wav'
                                command_string = f'export DSP_LIBRARY_PATH=/vendor/lib/rfsa/dsp/sdk && cd {DSP_OUT}/{lib} && ./run_main_on_hexagon {DSP_DOMAIN} {DSP_OUT}/{lib}/{filename} unsigned_pd={UNSIGNED_PD} -i{DSP_OUT}/{lib}/test_data/inputs/{name_of_input} -r{DSP_OUT}/{lib}/test_data/refs/{name_of_ref_output} -dc{DSP_OUT}/{lib}/test_data/outputs/{name_of_C_output} -da{DSP_OUT}/{lib}/test_data/outputs/{name_of_ASM_output} {last_arg}'
                                try:
                                    process = subprocess.run(['adb', 'shell', command_string], capture_output=True, check=True, text=True)
                                    output = process.stdout
                                    print(output, end='')
                                    with open(REPORT_DSP, "a") as f:
                                        f.write(str(output))
                                except subprocess.CalledProcessError as e:
                                    print(f"Error: {e}")
                                    return 1

            elif lib == 'qhdsp/decimation':
                for input_type in ['16bPCM', 'float']:
                    for sampling_freq in ['24000', '12000']:
                        decimation_factor = int(48000/int(sampling_freq))
                        last_arg = '-f' + str(decimation_factor)
                        for filter_type in ['IIR_deci', 'FIR_deci']:
                            if filter_type.lower() in filename:
                                name_of_input = 'sine_multitone_1s_1ch_48000_' + input_type + '.wav'
                                name_of_ref_output = 'sine_multitone_1s_1ch_' + sampling_freq + '_' + input_type + '_' + filter_type + '_REF.wav'
                                name_of_output = 'sine_multitone_1s_1ch_' + sampling_freq + '_' + input_type + '_' + filter_type + '_DUT.wav'
                                command_string = f'export DSP_LIBRARY_PATH=/vendor/lib/rfsa/dsp/sdk && cd /{DSP_OUT}/{lib} && ./run_main_on_hexagon {DSP_DOMAIN} /{DSP_OUT}/{lib}/{filename} unsigned_pd={UNSIGNED_PD} -i/{DSP_OUT}/{lib}/test_data/inputs/{name_of_input} -r/{DSP_OUT}/{lib}/test_data/refs/{name_of_ref_output} -d/{DSP_OUT}/{lib}/test_data/outputs/{name_of_output} {last_arg}'
                                try:
                                    process = subprocess.run(['adb', 'shell', command_string], check=True, capture_output=True, text=True)
                                    output = process.stdout
                                    print(output, end='')
                                    with open(REPORT_DSP, "a") as f:
                                        f.write(str(output))
                                except subprocess.CalledProcessError as e:
                                    print(f"Error: {e}")
                                    return 1

            elif lib == 'qhdsp/interpolation':
                for input_type in ['16bPCM', 'float']:
                    name_of_input = 'sine_multitone_1s_1ch_48000_' + input_type + '.wav'
                    name_of_ref_output = 'sine_multitone_1s_1ch_96000_' + input_type + '_IIR_interp_REF.wav'
                    name_of_output = 'sine_multitone_1s_1ch_96000_' + input_type + '_IIR_interp_DUT.wav'
                    command_string = f'export DSP_LIBRARY_PATH=/vendor/lib/rfsa/dsp/sdk && cd /{DSP_OUT}/{lib} && ./run_main_on_hexagon {DSP_DOMAIN} /{DSP_OUT}/{lib}/{filename} unsigned_pd={UNSIGNED_PD} -i/{DSP_OUT}/{lib}/test_data/inputs/{name_of_input} -r/{DSP_OUT}/{lib}/test_data/refs/{name_of_ref_output} -d/{DSP_OUT}/{lib}/test_data/outputs/{name_of_output}'
                    try:
                        process = subprocess.run(['adb', 'shell', command_string], check=True, capture_output=True, text=True)
                        output = process.stdout
                        print(output, end='')
                        with open(REPORT_DSP, "a") as f:
                            f.write(str(output))
                    except subprocess.CalledProcessError as e:
                        print(f"Error: {e}")
                        return 1

            else:
                command_string = f'export DSP_LIBRARY_PATH=/vendor/lib/rfsa/dsp/sdk && cd /{DSP_OUT}/{lib} && ./run_main_on_hexagon {DSP_DOMAIN} /{DSP_OUT}/{lib}/{filename} unsigned_pd={UNSIGNED_PD}'
                try:
                    process = subprocess.run(['adb', 'shell', command_string], check=True, capture_output=True, text=True)
                    output = process.stdout
                    print(output, end='')
                    with open(REPORT_DSP, "a") as f:
                        f.write(str(output))
                except subprocess.CalledProcessError as e:
                    print(f"Error: {e}")
                    return 1

    return 0


#Push binaries from run_main_on_hexagon library to /vendor/bin/
def push_run_main_on_hexagon_binaries():
    cmd = f'adb push {HEXAGON_SDK_ROOT}/libs/run_main_on_hexagon/ship/hexagon_{TOOLS_VERSION}_{Q6VERSION}/librun_main_on_hexagon_skel.so /vendor/bin'
    return_value = os.system(cmd)
    error = check_return_value(return_value, cmd)
    if (error != 0):
        return error

    cmd = f'adb push {HEXAGON_SDK_ROOT}/libs/run_main_on_hexagon/ship/hexagon_{TOOLS_VERSION}_{Q6VERSION}/test_main.so /vendor/bin'
    return_value = os.system(cmd)
    error = check_return_value(return_value, cmd)
    if (error != 0):
        return error

    cmd = f'adb push {HEXAGON_SDK_ROOT}/libs/run_main_on_hexagon/ship/android_aarch64/run_main_on_hexagon /vendor/bin'
    return_value = os.system(cmd)
    error = check_return_value(return_value, cmd)
    if (error != 0):
        return error

    return 0


def run_all():
    if(len(sys.argv) == 5):
        run_only_accuracy = sys.argv[4].upper().split('=')[1]
    else:
        run_only_accuracy = 'NO'

    print(f"WAIT for device on ADB")
    with open(REPORT_DSP, "a") as f:
        f.write(f"WAIT for device on ADB\n")
    cmd = f"adb wait-for-device"
    return_value = os.system(cmd)
    error = check_return_value(return_value, cmd)
    if (error != 0):
        return error

    if push_run_main_on_hexagon_binaries() != 0:
        return 1

    #Run the tests corresponding to below libraries
    LIBS = ['qhmath', 'qhblas', 'qhcomplex']
    TEST_TYPE = ['test', 'bench']
    for lib in LIBS:
        if clean_tests(lib) != 0:
            return 1
        if push_tests(lib) != 0:
            return 1

        if(run_only_accuracy == 'YES'):
            tsttype = 'test'
            if exec_tests(lib, tsttype) != 0:
                return 1
        else:
            for tsttype in TEST_TYPE:
                if exec_tests(lib, tsttype) != 0:
                    return 1

        if clean_tests(lib) != 0:
            return 1

    #Run the remaining tests for qhdsp
    lib = 'qhdsp'
    tsttype = 'test_bench'
    sub_directories = ['fft', 'filters', 'interpolation', 'decimation']
    for sub_dir in sub_directories:
       lib_path = lib + '/' + sub_dir
       if clean_tests(lib_path) != 0:
           return 1
       if push_tests(lib_path) != 0:
           return 1

       if lib_path in ['qhdsp/filters', 'qhdsp/decimation', 'qhdsp/interpolation']:
           if push_test_data(lib_path) != 0:
               return 1
       if exec_tests(lib_path, tsttype) != 0:
           return 1
       if clean_tests(lib_path) != 0:
           return 1

    return 0


def run_sub_lib(sub_lib):
    print(f"WAIT for device on ADB")
    with open(REPORT_DSP, "a") as f:
        f.write(f"WAIT for device on ADB\n")
    cmd = f"adb wait-for-device"
    return_value = os.system(cmd)
    error = check_return_value(return_value, cmd)
    if (error != 0):
        return error

    if push_run_main_on_hexagon_binaries() != 0:
        return 1
    if sub_lib in ['qhmath', 'qhblas', 'qhcomplex']:
        TEST_TYPE = ['test', 'bench']
    else:
        TEST_TYPE = ['test_bench']

    if clean_tests(sub_lib) != 0:
        return 1
    if push_tests(sub_lib) != 0:
        return 1
    if sub_lib in ['qhdsp/filters', 'qhdsp/decimation', 'qhdsp/interpolation']:
        if push_test_data(sub_lib) != 0:
            return 1

    for tsttype in TEST_TYPE:
        if exec_tests(sub_lib, tsttype) != 0:
            return 1
    if clean_tests(sub_lib) != 0:
        return 1

    return 0


def run_single_test(test_name):
    print(f"Running test {test_name}.so on target")
    print(f"WAIT for device on ADB")
    with open(REPORT_DSP, "a") as f:
        f.write(f"WAIT for device on ADB\n")
    cmd = f"adb wait-for-device"
    return_value = os.system(cmd)
    error = check_return_value(return_value, cmd)
    if (error != 0):
        return error
    if push_run_main_on_hexagon_binaries() != 0:
        return 1
    test_type = testname_dict[test_name]
    lib_name = test_name + '.so'
    if clean_tests(test_type) != 0:
        return 1

    #Same as in push_tests(), but we are pushing only one library file
    cmd = f"adb shell mkdir -p /vendor/qhl/{test_type}"
    return_value = os.system(cmd)
    error = check_return_value(return_value, cmd)
    if (error != 0):
        return error

    cmd = f"adb shell cp -v //vendor/bin/*run_main_on_hexagon* /vendor/qhl/{test_type}/"
    return_value = os.system(cmd)
    error = check_return_value(return_value, cmd)
    if (error != 0):
        return error

    cmd = f"adb shell chmod 777 /vendor/qhl/{test_type}/run_main_on_hexagon"
    return_value = os.system(cmd)
    error = check_return_value(return_value, cmd)
    if (error != 0):
        return error

    cmd = f"adb push output/dsp/{test_type}/{lib_name} /vendor/qhl/{test_type}"
    return_value = os.system(cmd)
    error = check_return_value(return_value, cmd)
    if (error != 0):
        return error

    #Enable routing of runtime FARF messages to logcat
    command_string = "echo 0x1f > /vendor/lib/rfsa/dsp/sdk/run_main_on_hexagon.farf"
    try:
        process = subprocess.run(['adb', 'shell', command_string], check=True)
    except subprocess.CalledProcessError as e:
        print(f"Error: {e}")
        return 1

    if test_type in ['qhmath', 'qhblas', 'qhcomplex', 'qhdsp/fft']:
        command_string = f'export DSP_LIBRARY_PATH=/vendor/lib/rfsa/dsp/sdk && cd /{DSP_OUT}/{test_type} && ./run_main_on_hexagon {DSP_DOMAIN} /{DSP_OUT}/{test_type}/{lib_name} unsigned_pd={UNSIGNED_PD}'
    elif test_type == 'qhdsp/filters':
        push_test_data(test_type)
        #Extract IIR/FIR info. from the testname
        test_type_category = test_name.split('_')[2]
        #Users can change the below files as per their use case. Current run is for fixed point IIR for low pass filters.
        input_file      = 'White_noise_m6dBFs_2s_1ch_48000_float.wav'
        ref_file        = 'White_noise_m6dBFs_2s_1ch_48000_float_' + test_type_category.upper() + '_LPF_2kHz_REF.wav'
        C_output_file   = 'White_noise_m6dBFs_2s_1ch_48000_float_' + test_type_category.upper() + '_LPF_2kHz_DUT_C.wav'
        ASM_output_file = 'White_noise_m6dBFs_2s_1ch_48000_float_' + test_type_category.upper() + '_LPF_2kHz_DUT_ASM.wav'
        #Change the below flag to '-fHP' for high pass filtering case
        flag = '-fLP'
        command_string = f'export DSP_LIBRARY_PATH=/vendor/lib/rfsa/dsp/sdk && cd {DSP_OUT}/{test_type} && ./run_main_on_hexagon {DSP_DOMAIN} {DSP_OUT}/{test_type}/{lib_name} unsigned_pd={UNSIGNED_PD} -i{DSP_OUT}/{test_type}/test_data/inputs/{input_file} -r{DSP_OUT}/{test_type}/test_data/refs/{ref_file} -dc{DSP_OUT}/{test_type}/test_data/outputs/{C_output_file} -da{DSP_OUT}/{test_type}/test_data/outputs/{ASM_output_file} {flag}'

    elif test_type == 'qhdsp/decimation':
        if push_test_data(test_type) != 0:
            return 1
        #Extract IIR/FIR info. from the testname
        test_type_category = test_name.split('_')[2]
        #Users can change the below files as per their use case. Current run is for fixed point IIR for low pass filters.
        input_file  = 'sine_multitone_1s_1ch_48000_16bPCM.wav'
        ref_file    = 'sine_multitone_1s_1ch_24000_16bPCM_' + test_type_category.upper() + '_deci_REF.wav'
        output_file = 'sine_multitone_1s_1ch_24000_16bPCM_' + test_type_category.upper() + '_deci_DUT.wav'
        #Change the below flag as per the decimation factor (currently the decimation factor is 48000/24000 = 2)
        flag = '-f2'
        command_string = f'export DSP_LIBRARY_PATH=/vendor/lib/rfsa/dsp/sdk && cd /{DSP_OUT}/{test_type} && ./run_main_on_hexagon {DSP_DOMAIN} /{DSP_OUT}/{test_type}/{lib_name} unsigned_pd={UNSIGNED_PD} -i/{DSP_OUT}/{test_type}/test_data/inputs/{input_file} -r/{DSP_OUT}/{test_type}/test_data/refs/{ref_file} -d/{DSP_OUT}/{test_type}/test_data/outputs/{output_file} {flag}'

    else: #If test_type is 'qhdsp/interpolation'
        if push_test_data(test_type) != 0:
            return 1

        #Extract IIR/FIR info. from the testname
        test_type_category = test_name.split('_')[2]

        #Users can change the below files as per their use case. Current run is for fixed point IIR for low pass filters.
        input_file  = 'sine_multitone_1s_1ch_48000_16bPCM.wav'
        ref_file    = 'sine_multitone_1s_1ch_96000_16bPCM_' + test_type_category.upper() + '_interp_REF.wav'
        output_file = 'sine_multitone_1s_1ch_96000_16bPCM_' + test_type_category.upper() + '_interp_DUT.wav'

        command_string = f'export DSP_LIBRARY_PATH=/vendor/lib/rfsa/dsp/sdk && cd /{DSP_OUT}/{test_type} && ./run_main_on_hexagon {DSP_DOMAIN} /{DSP_OUT}/{test_type}/{lib_name} unsigned_pd={UNSIGNED_PD} -i/{DSP_OUT}/{test_type}/test_data/inputs/{input_file} -r/{DSP_OUT}/{test_type}/test_data/refs/{ref_file} -d/{DSP_OUT}/{test_type}/test_data/outputs/{output_file}'

    try:
        process = subprocess.run(['adb', 'shell', command_string], check=True, capture_output=True)
        output = process.stdout
        print(output, end='')
        with open(REPORT_DSP, "a") as f:
            f.write(str(output))
    except subprocess.CalledProcessError as e:
        print(f"Error: {e}")
        return 1

    if clean_tests(test_type) != 0:
        return 1

    return 0


def run_accuracy_tests_on_simulator():
    run_only_accuracy = sys.argv[4].upper().split('=')[1]
    LIBS = ['qhmath', 'qhblas', 'qhcomplex']
    TEST_TYPE = ['test']

    for tsttype in TEST_TYPE:
        for lib in LIBS:
            print(f"Running accuracy tests on simulator for {lib}")
            with open(REPORT_SIM, "a") as f:
                f.write(f"Running accuracy tests on simulator for {lib}\n")
            dir_path = 'output/sim/' + lib
            for filename in os.listdir(dir_path):
                if filename.startswith(tsttype):
                    cmd = f"{HEXAGON_SIM} {HEX_SIM_ARG} {dir_path}/{filename} 2>&1 | grep -v hexagon-sim | tee -a {REPORT_SIM}"
                    return_value = os.system(cmd)
                    error = check_return_value(return_value, cmd)
                    if (error != 0):
                        return error

    return 0


def run_benchmark_tests_on_simulator():
    LIBS = ['qhmath', 'qhblas', 'qhcomplex']
    TEST_TYPE = ['bench']
    for tsttype in TEST_TYPE:
        for lib in LIBS:
            print(f"Running benchmark tests on simulator for {lib}")
            with open(REPORT_SIM, "a") as f:
                f.write(f"Running benchmark tests on simulator for {lib}\n")
            dir_path = 'output/sim/' + lib
            for filename in os.listdir(dir_path):
                if filename.startswith(tsttype):
                    cmd = f"{HEXAGON_SIM} {HEX_SIM_ARG_TIMING} {dir_path}/{filename} 2>&1 | grep -v hexagon-sim | tee -a {REPORT_SIM}"
                    return_value = os.system(cmd)
                    error = check_return_value(return_value, cmd)
                    if (error != 0):
                        return error

    return 0


def run_combined_tests_on_simulator():
    lib = 'qhdsp/fft'
    print(f"Running combined tests on simulator for {lib}")
    with open(REPORT_SIM, "a") as f:
        f.write(f"Running combined tests on simulator for {lib}\n")
    dir_path = 'output/sim/' + lib
    for filename in os.listdir(dir_path):
        cmd = f"{HEXAGON_SIM} {HEX_SIM_ARG_TIMING} {dir_path}/{filename} 2>&1 | grep -v hexagon-sim | tee -a {REPORT_SIM}"
        return_value = os.system(cmd)
        error = check_return_value(return_value, cmd)
        if (error != 0):
            return error

    lib = 'qhdsp/filters'
    print(f"Running combined tests on simulator for {lib}")
    with open(REPORT_SIM, "a") as f:
        f.write(f"Running combined tests on simulator for {lib}\n")
    dir_path = 'output/sim/' + lib
    for filename in os.listdir(dir_path):
        for input_type in ['16bPCM', 'float']:
            for filter_type in ['IIR', 'FIR']:
                if filter_type.lower() in filename:
                    for variant in ['LPF_2kHz', 'HPF_10kHz']:
                        last_arg = '-fLP' if variant == 'LPF_2kHz' else '-fHP'
                        name_of_input = 'White_noise_m6dBFs_2s_1ch_48000_' + input_type + '.wav'
                        name_of_ref_output = 'White_noise_m6dBFs_2s_1ch_48000_' + input_type + '_' + filter_type + '_' + variant + '_REF.wav'
                        name_of_C_output = 'White_noise_m6dBFs_2s_1ch_48000_' + input_type + '_' + filter_type + '_' + variant + '_DUT_C.wav'
                        name_of_ASM_output = 'White_noise_m6dBFs_2s_1ch_48000_' + input_type + '_' + filter_type + '_' + variant + '_DUT_ASM.wav'
                        cmd = f"{HEXAGON_SIM} {HEX_SIM_ARG_TIMING} {dir_path}/{filename} -- -i{lib}/test_data/inputs/{name_of_input} -r{lib}/test_data/refs/{name_of_ref_output} -dc{lib}/test_data/outputs/{name_of_C_output} -da{lib}/test_data/outputs/{name_of_ASM_output} {last_arg} 2>&1 | grep -v hexagon-sim | tee -a {REPORT_SIM}"
                        return_value = os.system(cmd)
                        error = check_return_value(return_value, cmd)
                        if (error != 0):
                           return error


    lib = 'qhdsp/decimation'
    print(f"Running combined tests on simulator for {lib}")
    with open(REPORT_SIM, "a") as f:
        f.write(f"Running combined tests on simulator for {lib}\n")
    dir_path = 'output/sim/' + lib
    for filename in os.listdir(dir_path):
        for input_type in ['16bPCM', 'float']:
            for sampling_freq in ['24000', '12000']:
                decimation_factor = int(48000/int(sampling_freq))
                last_arg = '-f' + str(decimation_factor)
                for filter_type in ['IIR_deci', 'FIR_deci']:
                    if filter_type.lower() in filename:
                        name_of_input = 'sine_multitone_1s_1ch_48000_' + input_type + '.wav'
                        name_of_ref_output = 'sine_multitone_1s_1ch_' + sampling_freq + '_' + input_type + '_' + filter_type + '_REF.wav'
                        name_of_output = 'sine_multitone_1s_1ch_' + sampling_freq + '_' + input_type + '_' + filter_type + '_DUT.wav'
                        cmd = f"{HEXAGON_SIM} {HEX_SIM_ARG_TIMING} {dir_path}/{filename} -- -i{lib}/test_data/inputs/{name_of_input} -r{lib}/test_data/refs/{name_of_ref_output} -d{lib}/test_data/outputs/{name_of_output} {last_arg} 2>&1 | grep -v hexagon-sim | tee -a {REPORT_SIM}"
                        return_value = os.system(cmd)
                        error = check_return_value(return_value, cmd)
                        if (error != 0):
                            return error

    lib = 'qhdsp/interpolation'
    print(f"Running combined tests on simulator for {lib}")
    with open(REPORT_SIM, "a") as f:
        f.write(f"Running combined tests on simulator for {lib}\n")
    dir_path = 'output/sim/' + lib
    for filename in os.listdir(dir_path):
        for input_type in ['16bPCM', 'float']:
            name_of_input = 'sine_multitone_1s_1ch_48000_' + input_type + '.wav'
            name_of_ref_output = 'sine_multitone_1s_1ch_96000_' + input_type + '_IIR_interp_REF.wav'
            name_of_output = 'sine_multitone_1s_1ch_96000_' + input_type + '_IIR_interp_DUT.wav'
            cmd = f"{HEXAGON_SIM} {HEX_SIM_ARG_TIMING} {dir_path}/{filename} -- -i{lib}/test_data/inputs/{name_of_input} -r{lib}/test_data/refs/{name_of_ref_output} -d{lib}/test_data/outputs/{name_of_output} 2>&1 | grep -v hexagon-sim | tee -a {REPORT_SIM}"
            return_value = os.system(cmd)
            error = check_return_value(return_value, cmd)
            if (error != 0):
                return error

    return 0


def run_all_on_simulator():
    #Run accuracy tests
    if run_accuracy_tests_on_simulator() != 0:
        return 1

    #Run benchmark tests
    if run_benchmark_tests_on_simulator() != 0:
        return 1

    #Run combined accuracy & benchmark tests
    if run_combined_tests_on_simulator() != 0:
        return 1

    return 0


def run_sub_lib_on_simulator(sub_lib):
    if sub_lib in ['qhmath', 'qhblas', 'qhcomplex']:
        #Run accuracy and benchmark tests seperately.
        TEST_TYPE = ['test', 'bench']
        for tsttype in TEST_TYPE:
            type_of_test = 'accuracy' if (tsttype == 'test') else 'benchmark'
            print(f"Running {type_of_test} tests on simulator for {sub_lib}")
            with open(REPORT_SIM, "a") as f:
                f.write(f"Running {type_of_test} tests on simulator for {sub_lib}\n")
            dir_path = 'output/sim/' + sub_lib
            for filename in os.listdir(dir_path):
                if filename.startswith(tsttype):
                    cmd = f"{HEXAGON_SIM} {HEX_SIM_ARG} {dir_path}/{filename} 2>&1 | grep -v hexagon-sim | tee -a {REPORT_SIM}"
                    return_value = os.system(cmd)
                    error = check_return_value(return_value, cmd)
                    if (error != 0):
                        return error

    #Below libraries have both accuracy and benchmark tests combined.
    elif sub_lib == 'qhdsp/fft':
        print(f"Running combined tests on simulator for {sub_lib}")
        with open(REPORT_SIM, "a") as f:
            f.write(f"Running combined tests on simulator for {sub_lib}\n")
        dir_path = 'output/sim/' + sub_lib
        for filename in os.listdir(dir_path):
            cmd = f"{HEXAGON_SIM} {HEX_SIM_ARG_TIMING} {dir_path}/{filename} 2>&1 | grep -v hexagon-sim | tee -a {REPORT_SIM}"
            return_value = os.system(cmd)
            error = check_return_value(return_value, cmd)
            if (error != 0):
                return error

    elif sub_lib == 'qhdsp/filters':
        print(f"Running combined tests on simulator for {sub_lib}")
        with open(REPORT_SIM, "a") as f:
            f.write(f"Running combined tests on simulator for {sub_lib}\n")
        dir_path = 'output/sim/' + sub_lib
        for filename in os.listdir(dir_path):
           for input_type in ['16bPCM', 'float']:
                for filter_type in ['IIR', 'FIR']:
                    if filter_type.lower() in filename:
                        for variant in ['LPF_2kHz', 'HPF_10kHz']:
                            last_arg = '-fLP' if variant == 'LPF_2kHz' else '-fHP'
                            name_of_input = 'White_noise_m6dBFs_2s_1ch_48000_' + input_type + '.wav'
                            name_of_ref_output = 'White_noise_m6dBFs_2s_1ch_48000_' + input_type + '_' + filter_type + '_' + variant + '_REF.wav'
                            name_of_C_output = 'White_noise_m6dBFs_2s_1ch_48000_' + input_type + '_' + filter_type + '_' + variant + '_DUT_C.wav'
                            name_of_ASM_output = 'White_noise_m6dBFs_2s_1ch_48000_' + input_type + '_' + filter_type + '_' + variant + '_DUT_ASM.wav'
                            cmd = f"{HEXAGON_SIM} {HEX_SIM_ARG_TIMING} {dir_path}/{filename} -- -i{sub_lib}/test_data/inputs/{name_of_input} -r{sub_lib}/test_data/refs/{name_of_ref_output} -dc{sub_lib}/test_data/outputs/{name_of_C_output} -da{sub_lib}/test_data/outputs/{name_of_ASM_output} {last_arg} 2>&1 | grep -v hexagon-sim | tee -a {REPORT_SIM}"
                            return_value = os.system(cmd)
                            error = check_return_value(return_value, cmd)
                            if (error != 0):
                                return error

    elif sub_lib == 'qhdsp/decimation':
        print(f"Running combined tests on simulator for {sub_lib}")
        with open(REPORT_SIM, "a") as f:
            f.write(f"Running combined tests on simulator for {sub_lib}\n")
        dir_path = 'output/sim/' + sub_lib
        for filename in os.listdir(dir_path):
            for input_type in ['16bPCM', 'float']:
                for sampling_freq in ['24000', '12000']:
                    decimation_factor = int(48000/int(sampling_freq))
                    last_arg = '-f' + str(decimation_factor)
                    for filter_type in ['IIR_deci', 'FIR_deci']:
                        if filter_type.lower() in filename:
                            name_of_input = 'sine_multitone_1s_1ch_48000_' + input_type + '.wav'
                            name_of_ref_output = 'sine_multitone_1s_1ch_' + sampling_freq + '_' + input_type + '_' + filter_type + '_REF.wav'
                            name_of_output = 'sine_multitone_1s_1ch_' + sampling_freq + '_' + input_type + '_' + filter_type + '_DUT.wav'
                            cmd = f"{HEXAGON_SIM} {HEX_SIM_ARG_TIMING} {dir_path}/{filename} -- -i{sub_lib}/test_data/inputs/{name_of_input} -r{sub_lib}/test_data/refs/{name_of_ref_output} -d{sub_lib}/test_data/outputs/{name_of_output} {last_arg} 2>&1 | grep -v hexagon-sim | tee -a {REPORT_SIM}"
                            return_value = os.system(cmd)
                            error = check_return_value(return_value, cmd)
                            if (error != 0):
                                return error

    elif sub_lib == 'qhdsp/interpolation':
        print(f"Running combined tests on simulator for {sub_lib}")
        with open(REPORT_SIM, "a") as f:
            f.write(f"Running combined tests on simulator for {sub_lib}\n")
        dir_path = 'output/sim/' + sub_lib
        for filename in os.listdir(dir_path):
            for input_type in ['16bPCM', 'float']:
                name_of_input = 'sine_multitone_1s_1ch_48000_' + input_type + '.wav'
                name_of_ref_output = 'sine_multitone_1s_1ch_96000_' + input_type + '_IIR_interp_REF.wav'
                name_of_output = 'sine_multitone_1s_1ch_96000_' + input_type + '_IIR_interp_DUT.wav'
                cmd = f"{HEXAGON_SIM} {HEX_SIM_ARG_TIMING} {dir_path}/{filename} -- -i{sub_lib}/test_data/inputs/{name_of_input} -r{sub_lib}/test_data/refs/{name_of_ref_output} -d{sub_lib}/test_data/outputs/{name_of_output} 2>&1 | grep -v hexagon-sim | tee -a {REPORT_SIM}"
                return_value = os.system(cmd)
                error = check_return_value(return_value, cmd)
                if (error != 0):
                    return error

    else:
        print(f"Invalid library/sub-library name!")
        return 1

    return 0


def run_single_test_on_simulator(test_name):
    test_type = testname_dict[test_name]
    testtype_flag_dict = { 'test':HEX_SIM_ARG, 'bench':HEX_SIM_ARG_TIMING}

    flag = testtype_flag_dict[test_name.split('_')[0]]

    dir_path = 'output/sim/' + test_type

    print(f"Running {test_name} on simulator:")
    with open(REPORT_SIM, "a") as f:
        f.write(f"Running {test_name} on simulator:\n")

    if test_type in ['qhmath', 'qhblas', 'qhcomplex', 'qhdsp/fft']:
        cmd = f"{HEXAGON_SIM} {flag} {dir_path}/{test_name} 2>&1 | grep -v hexagon-sim | tee -a {REPORT_SIM}"
        return_value = os.system(cmd)
        error = check_return_value(return_value, cmd)
        if (error != 0):
            return error

    elif test_type == 'qhdsp/filters':
        #Extract IIR/FIR info. from the testname
        test_type_category = test_name.split('_')[2]

        #Users can change the below files as per their use case. Current run is for fixed point IIR for low pass filters.
        input_file      = 'White_noise_m6dBFs_2s_1ch_48000_16bPCM.wav'
        ref_file        = 'White_noise_m6dBFs_2s_1ch_48000_16bPCM_' + test_type_category.upper() + '_LPF_2kHz_REF.wav'
        C_output_file   = 'White_noise_m6dBFs_2s_1ch_48000_16bPCM_' + test_type_category.upper() + 'IIR_LPF_2kHz_DUT_C.wav'
        ASM_output_file = 'White_noise_m6dBFs_2s_1ch_48000_16bPCM_' + test_type_category.upper() + 'IIR_LPF_2kHz_DUT_ASM.wav'
        #Change the below flag to '-fHP' for high pass filtering case
        last_arg = '-fLP'
        cmd = f"{HEXAGON_SIM} {HEX_SIM_ARG_TIMING} {dir_path}/{test_name} -- -i{test_type}/test_data/inputs/{input_file} -r{test_type}/test_data/refs/{ref_file} -dc{test_type}/test_data/outputs/{C_output_file} -da{test_type}/test_data/outputs/{ASM_output_file} {last_arg} 2>&1 | grep -v 'hexagon-sim' | tee -a {REPORT_SIM}"
        return_value = os.system(cmd)
        error = check_return_value(return_value, cmd)
        if (error != 0):
            return error

    elif test_type == 'qhdsp/decimation':
        #Extract IIR/FIR info. from the testname
        test_type_category = test_name.split('_')[2]

        #Users can change the below files as per their use case. Current run is for fixed point IIR for low pass filters.
        input_file  = 'sine_multitone_1s_1ch_48000_16bPCM.wav'
        ref_file    = 'sine_multitone_1s_1ch_24000_16bPCM_' + test_type_category.upper() + '_deci_REF.wav'
        output_file = 'sine_multitone_1s_1ch_24000_16bPCM_' + test_type_category.upper() + '_deci_DUT.wav'
        #Change the below flag as per the decimation factor (currently the decimation factor is 48000/24000 = 2)
        last_arg = '-f2'

        cmd = f"{HEXAGON_SIM} {HEX_SIM_ARG_TIMING} {dir_path}/{test_name} -- -i{test_type}/test_data/inputs/{input_file} -r{test_type}/test_data/refs/{ref_file} -d{test_type}/test_data/outputs/{output_file} {last_arg} 2>&1 | grep -v hexagon-sim | tee -a {REPORT_SIM}"
        return_value = os.system(cmd)
        error = check_return_value(return_value, cmd)
        if (error != 0):
            return error

    else: #If test_type is 'qhdsp/interpolation'
        #Extract IIR/FIR info. from the testname
        test_type_category = test_name.split('_')[2]

        #Users can change the below files as per their use case. Current run is for fixed point IIR for low pass filters.
        input_file  = 'sine_multitone_1s_1ch_48000_16bPCM.wav'
        ref_file    = 'sine_multitone_1s_1ch_96000_16bPCM_' + test_type_category.upper() + '_interp_REF.wav'
        output_file = 'sine_multitone_1s_1ch_96000_16bPCM_' + test_type_category.upper() + '_interp_DUT.wav'

        cmd = f"{HEXAGON_SIM} {HEX_SIM_ARG_TIMING} {dir_path}/{test_name} -- -i{test_type}/test_data/inputs/{input_file} -r{test_type}/test_data/refs/{ref_file} -d{test_type}/test_data/outputs/{output_file} 2>&1 | grep -v hexagon-sim | tee -a {REPORT_SIM}"
        return_value = os.system(cmd)
        error = check_return_value(return_value, cmd)
        if (error != 0):
            return error

    return 0


def main():
    if len(sys.argv) == 2:          #One argument passed e.g. python run_tests_new_dsp.py <DSP_ARCH>. Clean-build and run all the tests on target (by default)
        try:
            process = subprocess.run(['make', 'clean', f'V={Q6VERSION}'], check=True)
            process = subprocess.run(['make', f'V={Q6VERSION}'], check=True)
        except subprocess.CalledProcessError as e:
            print(f"Error: {e}")
            sys.exit(1)

        if run_all() != 0:
            sys.exit(1)

    elif len(sys.argv) == 3:        #Two arguments passed e.g. python run_tests_new_dsp.py <DSP_ARCH> simulator=YES/NO . Clean build (by default) and run all tests on simulator (if YES)
        run_on_simulator = sys.argv[2]
        try:
            process = subprocess.run(['make', 'clean', f'V={Q6VERSION}'], check=True)
            process = subprocess.run(['make', f'V={Q6VERSION}'], check=True)
        except subprocess.CalledProcessError as e:
            print(f"Error: {e}")
            sys.exit(1)

        if (run_on_simulator.upper().split('=')[1]) == 'YES':
            if run_all_on_simulator() != 0:
                sys.exit(1)
        else:
            if run_all() != 0:
                sys.exit(1)

    elif len(sys.argv) == 4:        #Three arguments passed e.g. python run_tests_new_dsp.py <DSP_ARCH> simulator=YES/NO clean_build=YES/NO
        run_on_simulator = sys.argv[2]
        clean_build = sys.argv[3]
        #Do a clean build if clean_build=YES
        if clean_build.upper().split('=')[1] == "YES":
            try:
                process = subprocess.run(['make', 'clean', f'V={Q6VERSION}'], check=True)
                process = subprocess.run(['make', f'V={Q6VERSION}'])
            except subprocess.CalledProcessError as e:
                print(f"Error: {e}")
                sys.exit(1)

        #Do incremental build if clean_build=NO
        else:
            try:
                process = subprocess.run(['make', f'V={Q6VERSION}'])
            except subprocess.CalledProcessError as e:
                print(f"Error: {e}")
                sys.exit(1)
        if run_on_simulator.upper().split('=')[1] == 'YES':
            if run_all_on_simulator() != 0:
                sys.exit(1)
        else:
            if run_all() != 0:
                 sys.exit(1)

    elif len(sys.argv) == 5:        #Four arguments passed e.g. python run_tests_new_dsp.py <DSP_ARCH> simulator=YES/NO clean_build=YES/NO name_of_file
                                    #                      or   python run_tests_dsp.py <DSP_ARCH> simulator=YES/NO clean_build=YES/NO LIB=qhmath
                                    #                      or   python run_tests_dsp.py <DSP_ARCH> simulator=YES/NO clean_build=YES/NO run_only_accuracy=YES  
        run_on_simulator = sys.argv[2].upper().split('=')[1]
        clean_build = sys.argv[3].upper().split('=')[1]

        #Do a clean build if clean_build=YES
        if clean_build == "YES":
            try:
                process = subprocess.run(['make', 'clean', f'V={Q6VERSION}'])
                process = subprocess.run(['make', f'V={Q6VERSION}'])
            except subprocess.CalledProcessError as e:
                print(f"Error: {e}")
                sys.exit(1)

        #Do incremental build if clean_build=NO
        else:
            try:
                process = subprocess.run(['make', f'V={Q6VERSION}'])
            except subprocess.CalledProcessError as e:
                print(f"Error: {e}")
                sys.exit(1)

        if 'LIB' in sys.argv[4]:
            sub_lib_name = sys.argv[4].split('=')[1]
            if run_on_simulator == 'YES':
                if run_sub_lib_on_simulator(sub_lib_name) != 0:
                    sys.exit(1)
            else:
                if run_sub_lib(sub_lib_name) != 0:
                    sys.exit(1)
        elif 'run_only_accuracy' in sys.argv[4]:
            run_only_accuracy = sys.argv[4].upper().split('=')[1]
            if((run_only_accuracy == 'YES') and (run_on_simulator == 'YES')):
                if run_accuracy_tests_on_simulator() != 0:
                    sys.exit(1)
            elif((run_only_accuracy == 'NO') and (run_on_simulator == 'YES')):
                if run_all_on_simulator() != 0:
                    sys.exit(1)
            elif((run_only_accuracy == 'YES') and (run_on_simulator == 'NO')):
                if run_all() != 0:
                    sys.exit(1)
            elif((run_only_accuracy == 'NO') and (run_on_simulator == 'NO')):
                if run_all() != 0:
                    sys.exit(1)
            else:
                print("Invalid combination of arguments\n")
                sys.exit(1)
        else:
            test_name = sys.argv[4]
            if run_on_simulator == 'YES':
                if run_single_test_on_simulator(test_name) != 0:
                    sys.exit(1)
            else:
                if run_single_test(test_name) != 0:
                    sys.exit(1)

    else:
        print('Invalid usage of Python script')
        sys.exit(1)

    print('QHL tests executed successfully')
    sys.exit(0)

if __name__ == "__main__":
    main()
