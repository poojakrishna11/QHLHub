ifeq ($(OS),Windows_NT)
SHELL=com.exe
else
SHELL=/bin/bash
endif

ifeq ($(V),v81)
	Q6VERSION = v81
else ifeq ($(V),v79)
	Q6VERSION = v79
else ifeq ($(V),v75)
	Q6VERSION = v75
else ifeq ($(V),v73)
	Q6VERSION = v73
else ifeq ($(V),v69)
	Q6VERSION = v69
else
	Q6VERSION = v68
endif

OUTPUT_DIR = output

INCLUDE_ROOT_DIR = ../inc
HEXAGON_SDK_ROOT := $(subst \,/,$(HEXAGON_SDK_ROOT))
ifeq ($(OS),Windows_NT)
	LIBS_BIN_DIR = $(HEXAGON_SDK_ROOT)/libs/qhl/scalar/hexagon_ReleaseG_$(DEFAULT_TOOLS_VARIANT)_$(Q6VERSION)
	LIBS_HVX_BIN_DIR = ../hexagon_ReleaseG_$(DEFAULT_TOOLS_VARIANT)_$(Q6VERSION)
	GTEST_BIN_DIR = $(HEXAGON_SDK_ROOT)/utils/googletest/hexagon_ReleaseG_$(DEFAULT_TOOLS_VARIANT)_$(Q6VERSION)/ship
else
	LIBS_BIN_DIR = $(HEXAGON_SDK_ROOT)/libs/qhl/scalar/hexagon_ReleaseG_$(DEFAULT_TOOLS_VARIANT)_$(Q6VERSION)
	LIBS_HVX_BIN_DIR = ../hexagon_ReleaseG_$(DEFAULT_TOOLS_VARIANT)_$(Q6VERSION)
	GTEST_BIN_DIR = $(HEXAGON_SDK_ROOT)/utils/googletest/hexagon_ReleaseG_$(DEFAULT_TOOLS_VARIANT)_$(Q6VERSION)/ship
endif

# Note: default source folder, this is only for debug purpose
SRC_FF = qhmath_hvx
TARGET_DIR = $(DEFAULT_HEXAGON_TOOLS_ROOT)/Tools/target/hexagon/lib/$(Q6VERSION)/G0/pic

all : info qhl_libs qhl_hvx_libs gtest_libs
	@$(MAKE) --no-print-directory compile SRC_FF=common TARGETS=$(COMMON_OBJS)
	@$(MAKE) --no-print-directory compile SRC_FF=qhmath_hvx
	@$(MAKE) --no-print-directory compile SRC_FF=qhblas_hvx
	@$(MAKE) --no-print-directory compile SRC_FF=qhdsp_hvx
	@$(MAKE) --no-print-directory compile SRC_FF=qhdsp_hvx/image_processing
	@$(MAKE) --no-print-directory compile SRC_FF=qhdsp_hvx/sparse_convolution
	@$(MAKE) --no-print-directory compile SRC_FF=qhdsp_hvx/lms
	@$(MAKE) --no-print-directory compile SRC_FF=qhdsp_hvx/fft
	@$(MAKE) --no-print-directory compile SRC_FF=qhdsp_hvx/filters


CC = ${DEFAULT_HEXAGON_TOOLS_ROOT}/Tools/bin/hexagon-clang
CXX = ${DEFAULT_HEXAGON_TOOLS_ROOT}/Tools/bin/hexagon-clang++
AR = ${DEFAULT_HEXAGON_TOOLS_ROOT}/Tools/bin/hexagon-ar
QHL_DIR=$(HEXAGON_SDK_ROOT)/libs/qhl/scalar
QHL_HVX_DIR=../
GTEST_DIR=$(HEXAGON_SDK_ROOT)/utils/googletest
LIBPOSIX_DIR=$(HEXAGON_SDK_ROOT)/rtos/qurt/computev$(Q6VERSION)/lib/pic

INC_DIRS = qhmath qhcomplex qhdsp qhblas internal
INC_DIRS += qhdsp_hvx qhblas_hvx qhmath_hvx
LIBS = qhdsp qhcomplex qhblas qhmath
LIBS_HVX = qhdsp_hvx qhblas_hvx qhmath_hvx

INCLUDES = $(patsubst %, -I$(INCLUDE_ROOT_DIR)/%,$(INC_DIRS))
STATIC_LIBS = $(patsubst %, $(LIBS_HVX_BIN_DIR)/lib%.a,$(LIBS_HVX))
STATIC_LIBS += $(patsubst %, $(LIBS_BIN_DIR)/lib%.a,$(LIBS))
# Add all GoogleTest libraries (lib*.a) from gtest_v79_ship directory
STATIC_LIBS += $(wildcard $(GTEST_BIN_DIR)/*.a)
STATIC_LIBS += $(wildcard $(LIBPOSIX_DIR)/libqurt.a)

CPLUS_LIBS_CANDIDATES := \
  $(TARGET_DIR)/libc++.so \
  $(TARGET_DIR)/libc++.so.1 \
  $(TARGET_DIR)/libc++.so.1.0 \
  $(TARGET_DIR)/libc++abi.so \
  $(TARGET_DIR)/libc++abi.so.1 \
  $(TARGET_DIR)/libc++abi.so.1.0
CPLUS_LIBS := $(wildcard $(CPLUS_LIBS_CANDIDATES))

INCLUDES += -Iinc -Icommon
INCLUDES += -Iqhdsp_hvx/fft/test_data
INCLUDES += -I$(HEXAGON_SDK_ROOT)/incs -I$(HEXAGON_SDK_ROOT)/incs/HAP -I$(HEXAGON_SDK_ROOT)/utils/examples -I$(HEXAGON_SDK_ROOT)/rtos/qurt -I$(HEXAGON_SDK_ROOT)/rtos/qurt/compute$(Q6VERSION)/include/posix -I$(HEXAGON_SDK_ROOT)/rtos/qurt/compute$(Q6VERSION)/include/qurt -I$(HEXAGON_SDK_ROOT)/rtos/qurt/compute$(Q6VERSION)/include/
INCLUDES += -I$(HEXAGON_SDK_ROOT)/incs/stddef
INCLUDES += -I$(HEXAGON_SDK_ROOT)/libs/qhl/scalar/inc/qhblas -I$(HEXAGON_SDK_ROOT)/libs/qhl/scalar/inc/qhmath -I$(HEXAGON_SDK_ROOT)/libs/qhl/scalar/inc/qhcomplex
INCLUDES += -I$(TARGET_DIR) -I$(DEFAULT_HEXAGON_TOOLS_ROOT)/Tools/target/hexagon/lib/
# Add GoogleTest include directory
INCLUDES += -I$(HEXAGON_SDK_ROOT)/utils/googletest/gtest/include
INCLUDES += -I$(HEXAGON_SDK_ROOT)/utils/googletest/gtest/include/gtest

CFLAGS_SIM = -mhvx -mhvx-length=128B -m$(Q6VERSION) -fPIC -fno-builtin -O2 -G0 -c -Wall -Werror -DBENCH_QHL $(INCLUDES)
CXXFLAGS_SIM = -mhvx -mhvx-length=128B -m$(Q6VERSION) -fPIC -std=c++14 -fno-builtin -O2 -G0 -c -Wall -Werror -fno-exceptions -fno-rtti -DBENCH_QHL $(INCLUDES)
CXXFLAGS_SIM += -DGTEST_HAS_PTHREAD=0
CFLAGS_DSP = -mhvx -mhvx-length=128B -m$(Q6VERSION) -fPIC -fno-builtin -O2 -G0 -c -Wall -Werror -DBENCH_QHL -DRUN_ON_ADSP $(INCLUDES)
CXXFLAGS_DSP = -mhvx -mhvx-length=128B -m$(Q6VERSION) -fPIC -std=c++14 -fno-builtin -O2 -G0 -c -Wall -Werror -fno-exceptions -fno-rtti -DBENCH_QHL -DRUN_ON_ADSP $(INCLUDES)
CXXFLAGS_DSP += -DGTEST_HAS_PTHREAD=0

LDFLAGS_SIM = -shared -mhvx -mhvx-length=128B -m$(Q6VERSION) -fPIC -G0
LDFLAGS_DSP = -shared -mhvx -mhvx-length=128B -m$(Q6VERSION) -fPIC -G0 -Wl,-Bsymbolic-functions

SRC_FILES = $(wildcard $(SRC_FF)/*.c)
SRC_FILES += $(wildcard $(SRC_FF)/*.cpp)

COMMON_OBJS := $(patsubst %.c,$(OUTPUT_DIR)/sim/obj/%.o,$(wildcard common/*.c))

ifeq ($(SRC_FF),qhdsp_hvx/fft)
	STATIC_LIBS := $(COMMON_OBJS) $(STATIC_LIBS)
endif

ifeq ($(SRC_FF), qhmath_hvx)
	STATIC_LIBS := $(COMMON_OBJS) $(STATIC_LIBS)
endif

LIBS_SIM = $(STATIC_LIBS)
LIBS_DSP = $(STATIC_LIBS)

OBJS_SIM := $(patsubst %.c,$(OUTPUT_DIR)/sim/obj/%.o,$(SRC_FILES))
OBJS_SIM_CXX := $(patsubst %.cpp,$(OUTPUT_DIR)/sim/obj/%.o,$(SRC_FILES))
OBJS_DSP := $(patsubst %.c,$(OUTPUT_DIR)/dsp/obj/%.o,$(SRC_FILES))
OBJS_DSP_CXX := $(patsubst %.cpp,$(OUTPUT_DIR)/dsp/obj/%.o,$(SRC_FILES))
TARGETS_SIM := $(patsubst %.c,$(OUTPUT_DIR)/sim/%_qhl.so,$(SRC_FILES))
TARGETS_SIM_CXX := $(patsubst %.cpp,$(OUTPUT_DIR)/sim/%_qhl.so,$(SRC_FILES))
TARGETS_DSP := $(patsubst %.c,$(OUTPUT_DIR)/dsp/%_qhl.so,$(SRC_FILES))
TARGETS_DSP_CXX := $(patsubst %.cpp,$(OUTPUT_DIR)/dsp/%_qhl.so,$(SRC_FILES))
TARGETS := $(TARGETS_SIM) $(TARGETS_DSP) $(TARGETS_DSP_CXX) $(TARGETS_SIM_CXX)

$(OUTPUT_DIR)/sim/obj/$(SRC_FF)/%.o : $(SRC_FF)/%.c
	@$(CC) $(CFLAGS_SIM) -DSIM_RUN=1 $< -o $@

$(OUTPUT_DIR)/sim/obj/$(SRC_FF)/%.o : $(SRC_FF)/%.cpp
	@$(CC) $(CXXFLAGS_SIM) -DSIM_RUN=1 $< -o $@

$(OUTPUT_DIR)/dsp/obj/$(SRC_FF)/%.o : $(SRC_FF)/%.c
	@$(CC) $(CFLAGS_DSP) $< -o $@

$(OUTPUT_DIR)/dsp/obj/$(SRC_FF)/%.o : $(SRC_FF)/%.cpp
	@$(CXX) $(CXXFLAGS_DSP) $< -o $@
	
$(OUTPUT_DIR)/sim/$(SRC_FF)/%_qhl.so : $(OUTPUT_DIR)/sim/obj/$(SRC_FF)/%.o
	@$(CC) -DSIM_RUN=1 $(LDFLAGS_SIM) -o $@ $< $(LIBS_SIM) $(CPLUS_LIBS)
	@echo [Simulator] Build done: $@

$(OUTPUT_DIR)/dsp/$(SRC_FF)/%_qhl.so : $(OUTPUT_DIR)/dsp/obj/$(SRC_FF)/%.o
	@$(CXX) $(LDFLAGS_DSP) -o $@ $< $(LIBS_DSP) $(CPLUS_LIBS)
	@echo [DSP] Build done: $@

compile : checkdirs $(TARGETS)
	@echo Target done: $(SRC_FF)
	@echo ------------------------------

# --- directories

# Workaraund for Windows : create parents directories
ADIRS = $(OUTPUT_DIR) \
		$(OUTPUT_DIR)/sim $(OUTPUT_DIR)/sim/$(SRC_FF) $(OUTPUT_DIR)/sim/obj $(OUTPUT_DIR)/sim/obj/$(SRC_FF) \
		$(OUTPUT_DIR)/dsp $(OUTPUT_DIR)/dsp/$(SRC_FF) $(OUTPUT_DIR)/dsp/obj $(OUTPUT_DIR)/dsp/obj/$(SRC_FF)

ifeq ($(OS),Windows_NT)
	# MKDIR = mkdir -p # work with gow
	MKDIR = mkdir
	DIRS = $(subst /,\,$(ADIRS))
else
	MKDIR = mkdir -p
	DIRS = $(ADIRS)
endif

$(DIRS):
	-@$(MKDIR) $@

checkdirs: $(DIRS)

clean :
	rm -rf $(OUTPUT_DIR)

info :
	@echo Compile tests and benchmarks for HVX on $(Q6VERSION) Hexagon architecture
qhl_libs:
	cd ${QHL_DIR} && build_cmake hexagon DSP_ARCH=${Q6VERSION}
qhl_hvx_libs:
	cd ${QHL_HVX_DIR} && build_cmake hexagon DSP_ARCH=${Q6VERSION}
gtest_libs:
	cd ${GTEST_DIR} && build_cmake hexagon DSP_ARCH=${Q6VERSION}		
# Makefile debugging trick:
# call print-VARIABLE to see the runtime value of any variable
print-% :
	@echo '$*="$($*)"'
