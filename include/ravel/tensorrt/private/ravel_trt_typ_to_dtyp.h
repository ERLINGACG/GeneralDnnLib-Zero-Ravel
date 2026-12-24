//
// Created by HP on 2026/12/23.
//

#ifndef RAVEL_TRT_TYP_TO_CUD_H
#define RAVEL_TRT_TYP_TO_CUD_H
#include <NvInferRuntimeBase.h>

#include "ravel/common/data/ravel_data_type.h"

namespace ravel::tensorrt {

    inline data::RavelDataType fromTrt(nvinfer1::DataType t) {
        switch (t) {
        case nvinfer1::DataType::kFLOAT: return data::RavelFp32{};
        case nvinfer1::DataType::kHALF:  return data::RavelFp16{};
        case nvinfer1::DataType::kINT32: return data::RavelInt32{};
        case nvinfer1::DataType::kINT64: return data::RavelInt64{};
        case nvinfer1::DataType::kINT8:  return data::RavelInt8{};
        default: return data::RavelNone();
        }
    }

    inline data::RavelIO  ioFromTrt(nvinfer1::TensorIOMode t){
        switch (t)
        {
            case nvinfer1::TensorIOMode::kINPUT:  return data::RavelInput();
            case nvinfer1::TensorIOMode::kOUTPUT: return data::RavelOutput();
            default: return data::RavelIONone();
        }
    }
}
#endif //RAVEL_TRT_TYP_TO_CUD_H
