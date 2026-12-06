#ifndef WASM_RECOMP_PROTOS_H
#define WASM_RECOMP_PROTOS_H
/* Declarations for functions that librecomp implements in C++ (librecomp/src/*.cpp)
   but that have no declaration in any installed header. Signatures are taken from
   the definitions (all are void f(uint8_t* rdram, recomp_context* ctx)). */
#include "recomp.h"
#ifdef __cplusplus
extern "C" {
#endif
void osDpGetStatus_recomp(uint8_t* rdram, recomp_context* ctx);
void osDpSetStatus_recomp(uint8_t* rdram, recomp_context* ctx);
void __osPiGetAccess_recomp(uint8_t* rdram, recomp_context* ctx);
void __osPiRelAccess_recomp(uint8_t* rdram, recomp_context* ctx);
void osYieldThread_recomp(uint8_t* rdram, recomp_context* ctx);
void osPfsInitPak_recomp(uint8_t* rdram, recomp_context* ctx);
/* These four are called by the game but not defined by librecomp at all. */
void __osSiGetAccess_recomp(uint8_t* rdram, recomp_context* ctx);
void __osSiRawStartDma_recomp(uint8_t* rdram, recomp_context* ctx);
void __osSiRelAccess_recomp(uint8_t* rdram, recomp_context* ctx);
void osViGetCurrentLine_recomp(uint8_t* rdram, recomp_context* ctx);
void osPfsInit_recomp(uint8_t* rdram, recomp_context* ctx);
#ifdef __cplusplus
}
#endif
#endif
