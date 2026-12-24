project(gdlz_ravel_cuda)

set(GDLZ_RAVEL_CUDA_SOURCE
        buffer/ravel_cuda_buffer.cpp
)



if (RAVEL_CUDA_MONOLITHIC)

    add_library(gdlz_ravel_cuda_objs OBJECT buffer/ravel_cuda_buffer.cpp)

    target_include_directories(gdlz_ravel_cuda_objs
            PUBLIC $<BUILD_INTERFACE:${THIS_INCLUDE_DIRS}> $<INSTALL_INTERFACE:include>
            PRIVATE ${CUDA_INCLUDE_DIRS})
else ()
    add_library(gdlz_ravel_cuda SHARED ${GDLZ_RAVEL_CUDA_SOURCE})
    target_include_directories(
            gdlz_ravel_cuda
            PUBLIC
            $<BUILD_INTERFACE:${THIS_INCLUDE_DIRS}>
            $<INSTALL_INTERFACE:include>
            PRIVATE ${CUDA_INCLUDE_DIRS}
    )

    target_link_directories(gdlz_ravel_cuda PRIVATE
            ${CUDA_LIB_DIRS}
    )
    target_link_libraries(gdlz_ravel_cuda PRIVATE
            cudart
    )
    if(MSVC AND DELAY_LOAD_LIB)
        # ---- 延迟加载：DLL 名必须精确匹配实际文件名 ----
        target_link_options(gdlz_ravel_cuda PRIVATE
                /DELAYLOAD:cudart64_12.dll
        )

        target_link_libraries(gdlz_ravel_cuda PRIVATE delayimp)

    endif()
    install(TARGETS gdlz_ravel_cuda EXPORT gdlz_ravel_cuda
            RUNTIME DESTINATION bin
            LIBRARY DESTINATION lib
            ARCHIVE DESTINATION lib)

    install(DIRECTORY ${THIS_INCLUDE_DIRS}/ravel DESTINATION include)   # 头文件
    install(EXPORT gdlz_ravel_cuda  FILE gdlz_ravel_cudaConfig.cmake    # 导出给 find_package
            DESTINATION lib/cmake/gdlz_ravel_cuda)

endif ()




