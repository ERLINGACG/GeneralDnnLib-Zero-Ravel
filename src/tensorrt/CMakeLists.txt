project(gdlz_ravel_trt)

set(GDLZ_RAVEL_TRT_SOURCES
        ravel_trt.cpp
)

add_library(gdlz_ravel_trt SHARED ${GDLZ_RAVEL_TRT_SOURCES})

target_include_directories(
        gdlz_ravel_trt
        PUBLIC
            $<BUILD_INTERFACE:${THIS_INCLUDE_DIRS}>
            $<INSTALL_INTERFACE:include>
        PRIVATE ${TRT_INCLUDE_DIRS}
)

# ---- 正常的导入库链接（不可缺少）----
target_link_libraries(gdlz_ravel_trt PRIVATE
        ${TRT_LIB_DIRS}/nvinfer_10.lib
        ${TRT_LIB_DIRS}/nvinfer_plugin_10.lib
)

if(MSVC AND DELAY_LOAD_LIB)
    # ---- 延迟加载：DLL 名必须精确匹配实际文件名 ----
    target_link_options(gdlz_ravel_trt PRIVATE
            /DELAYLOAD:nvinfer_10.dll
            /DELAYLOAD:nvinfer_plugin_10.dll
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
