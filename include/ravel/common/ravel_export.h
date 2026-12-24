//
// Created by HP on 2026/12/22.
//

#ifndef RAVEL_EXPORT_H
#define RAVEL_EXPORT_H
#ifdef WIN32
    #define  RAVEL_API __declspec(dllexport)
    #define  RAVEL_C_API extern "C" RAVEL_API
#else
    #define  RAVEL_API
    #define  RAVEL_C_API
#endif

#endif //RAVEL_EXPORT_H
