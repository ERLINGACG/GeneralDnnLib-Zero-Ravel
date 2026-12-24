cmake_minimum_required(VERSION 4.0)
project(GeneralDnnLib_Zero_Ravel)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(BUILD_TO_TEST OFF CACHE BOOL "Build the test")
if(MSVC)
    enable_language(CUDA)
    set(CMAKE_CUDA_ARCHITECTURES "86")  # 对应3050TI的Ampere架构
    add_definitions(-DUNICODE -D_UNICODE)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /arch:AVX2 /fp:fast /openmp")
    set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} /O2 /DNDEBUG /GL")
    set(CMAKE_EXE_LINKER_FLAGS_RELEASE "${CMAKE_EXE_LINKER_FLAGS_RELEASE} /LTCG")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /utf-8")
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} /utf-8")
    add_compile_definitions(_CRT_SECURE_NO_WARNINGS)
endif()



option(BUILD_TO_TEST "Build the test"      OFF)   # 只写一次，用户随时 -D 覆盖
option(BUILD_TO_TRT  "Build the trt core"  ON)
option(ENABLE_CUDA   "Enable the cuda"     ON)

option(RAVEL_CUDA_MONOLITHIC "compile cuda sources into dependent targets" ON)

IF (WIN32)
    set(DELAY_LOAD_LIB OFF CACHE BOOL "Delay load the lib")
ENDIF ()

set(THIS_INCLUDE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/include)

IF (ENABLE_CUDA OR BUILD_TO_TRT)

    set(CUDA_INCLUDE_DIRS CACHE STRING "CUDA include dirs")
    set(CUDA_LIB_DIRS CACHE STRING "CUDA lib dirs")
    message("CUDA_INCLUDE_DIRS: ${CUDA_INCLUDE_DIRS}")
    message("CUDA_LIB_DIRS: ${CUDA_LIB_DIRS}")
    add_subdirectory(src/cuda)

ENDIF ()

IF (BUILD_TO_TRT)
    set(TRT_INCLUDE_DIRS CACHE STRING "TensorRT include dirs")
    set(TRT_LIB_DIRS     CACHE STRING "TensorRT lib dirs")
    message("IS DELAY_LOAD_LIB: ${DELAY_LOAD_LIB}")
    message("TRT_INCLUDE_DIRS: ${TRT_INCLUDE_DIRS}")
    message("TRT_LIB_DIRS:     ${TRT_LIB_DIRS}")
    add_subdirectory(src/tensorrt)


ENDIF()



