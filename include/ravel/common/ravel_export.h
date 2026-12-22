//
// Created by HP on 2026/12/22.
//

#ifndef RAVEL_EXPORT_H
#define RAVEL_EXPORT_H
#ifdef WIN32
    #define  RAVEL_EXPORTS __declspec(dllexport)
#else
    #define  RAVEL_EXPORTS
#endif

#endif //RAVEL_EXPORT_H
