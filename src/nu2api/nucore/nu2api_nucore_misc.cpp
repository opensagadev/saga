#include "decomp.h"
#include "nu2api_nucore_types.h"
#include "nu2api/numath/nuvec4.h"
#include "nu2api/nu3d/nuspecial.h"
#include "nu2api/nu3d/ShaderManagerOpenGL.h"
#include "nu2api/nucore/NuDynamicLight.h"
#include "nu2api/nucore/nugcutscene.h"
#include "nu2api/nu3d/nugscn.h"
#include "nu2api/nu3d/android/nutex_ios_ex.h"
#include "nu2api/nu3d/android/nutex_android.h"
#include "nu2api/nu3d/nudlist.h"
#include "nu2api/nu3d/numtl.h"
#include "nu2api/nu3d/nurndrstat.h"
#include "nu2api/nu3d/nushader.h"
#include "nu2api/nu3d/nushader_plain.h"
#include "nu2api/nu3d/nutex.h"
#include "nu2api/nucore/nuhgobj.h"
#include "nu2api/nucore/nuanim3.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/nuplatform/nuplatform.h"
#include <GLES2/gl2.h>
#include <string.h>
#include <stdio.h>
#include <math.h>

// NuIOSDLGeom2DCallback is transcribed in android/nuiosdl_gl.cpp (original 0x29d1a0).

i32 NuIOS_GetInAppProduct(i32, NuIOS_InAppProduct *) {
    return 0;
}

i32 NuIOS_GetPurchaseResult() {
    return 0;
}

void NuIOS_DisplaySystemAlert(char const *) {
}

i32 NuIOS_IsProductPurchased(char *) {
    return 0;
}

i32 NuIOS_GetInAppProductByID(char *, NuIOS_InAppProduct *) {
    return 0;
}

void NuIOS_GetNumInAppPurchases() {
}

i32 NuIOS_PurchaseInAppProduct(char *) {
    return 0;
}

i32 NuIOS_CanMakeInAppPurchases() {
    return 0;
}

void NuIOS_RestoreInAppPurchases() {
}

// NuDebrisRendererFlushBuffers is transcribed in android/nuptl_android.c (original 0x296f35).

i32 NuIOS_IsProductPurchasedByNum(i32) {
    return 0;
}

void NuIOS_CateInAppPurchaseManager() {
}

i32 NuIOS_GetInAppProductIdentifier(i32, NuIOS_InAppProduct *) {
    return 0;
}

i32 NuIOS_PurchaseInAppProductByNum(i32) {
    return 0;
}

i32 NuIOS_AreInAppPurchasesAvailable() {
    return 0;
}

extern "C" {
    f32 FOG_DENSITY = 0.015f;
    u32 NuLgtFadeSpot = 0x80808080;
    u32 NuLgtOldFadeSpot = 0x80808080;
    u32 NuLgtSeed = 12345;
}

void NuMemory::MemErrorHandler::CloseDump(NuMemoryManager *, u32) {
}

void NuMemory::MemErrorHandler::Dump(NuMemoryManager *, u32, char const *) {
}

void NuMemory::MemErrorHandler::HandleError(NuMemoryManager *, NuMemoryManager::ErrorCode, char const *) {
}

void NuMemory::MemErrorHandler::OpenDump(NuMemoryManager *, char const *, u32 &) {
}
