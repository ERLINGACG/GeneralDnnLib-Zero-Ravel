project(gdlz_ravel_trt)

set(GDLZ_RAVEL_TRT_SOURCES

        export/ravel_trt_log_export.cpp

        runtime/ravel_trt_runtime.cpp

        private/ravel_trt_engine_impl.cpp
        private/ravel_trt_ctx_impl.cpp

        engine/ravel_trt_engine.cpp
        engine/ravel_trt_engine_load.cpp
        engine/ravel_trt_engine_get.cpp
        engine/ravel_trt_engine_config.cpp

        ctx/ravel_trt_ctx.cpp
        ctx/ravel_ctx_shape.cpp
        ctx/ravel_ctx_data.cpp
        ctx/ravel_ctx_config.cpp
)

add_library(gdlz_ravel_trt SHARED ${GDLZ_RAVEL_TRT_SOURCES})

target_include_directories(
        gdlz_ravel_trt
        PUBLIC
            $<BUILD_INTERFACE:${THIS_INCLUDE_DIRS}>
            $<INSTALL_INTERFACE:include>
        PRIVATE ${TRT_INCLUDE_DIRS} ${CUDA_INCLUDE_DIRS}
)

# ---- 正常的导入库链接（不可缺少）----
target_link_directories(gdlz_ravel_trt PRIVATE
        ${TRT_LIB_DIRS}
        ${CUDA_LIB_DIRS}
)

if (RAVEL_CUDA_MONOLITHIC)
    target_link_libraries(gdlz_ravel_trt PRIVATE
            gdlz_ravel_cuda_objs
            nvinfer_10
            nvinfer_plugin_10
            cudart
            nvonnxparser_10
    )
else ()
    target_link_libraries(gdlz_ravel_trt PRIVATE
            gdlz_ravel_cuda
            nvinfer_10
            nvinfer_plugin_10
            cudart
            nvonnxparser_10
    )
endif ()



if(MSVC AND DELAY_LOAD_LIB)
    # ---- 延迟加载：DLL 名必须精确匹配实际文件名 ----
    target_link_options(gdlz_ravel_trt PRIVATE
            /DELAYLOAD:nvinfer_10.dll
            /DELAYLOAD:nvinfer_plugin_10.dll
            /DELAYLOAD:nvonnxparser_10.dll
            /DELAYLOAD:cudart64_12.dll
            /DELAYLOAD:cublas64_12.dll
            /DELAYLOAD:cublasLt64_12.dll
    )

    target_link_libraries(gdlz_ravel_trt PRIVATE delayimp)

endif()

install(TARGETS gdlz_ravel_trt EXPORT gdlz_ravel_trt
        RUNTIME DESTINATION bin
        LIBRARY DESTINATION lib
        ARCHIVE DESTINATION lib)

install(DIRECTORY ${THIS_INCLUDE_DIRS}/ravel DESTINATION include)   # 头文件
install(EXPORT gdlz_ravel_trt  FILE gdlz_ravel_trtConfig.cmake    # 导出给 find_package
        DESTINATION lib/cmake/gdlz_ravel_trt)

if (BUILD_TO_TEST)

    if (RAVEL_CUDA_MONOLITHIC)
        add_executable(test_ravel_trt test/ravel_trt_test.cpp)
        target_link_libraries(test_ravel_trt PRIVATE gdlz_ravel_trt)
    else ()
        add_executable(test_ravel_trt test/ravel_trt_test.cpp)
        target_link_libraries(test_ravel_trt PRIVATE gdlz_ravel_trt gdlz_ravel_cuda)
    endif ()

endif()
