//
// Created by HP on 2026/12/24.
//
#include "ravel/tensorrt/ravel_trt.h"

ravel::logger::RavelLogger& ravel::tensorrt::ravel_trt_logger(){
    static logger::RavelLogger logger;
    return logger;
}