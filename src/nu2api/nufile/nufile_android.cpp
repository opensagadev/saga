// Original nufile_android.cpp. Its other functions (nufile.c and the NuPSFile
// family in android/nufile_android.cpp) still live in separate files.
#include "nu2api_nufile_types.h"
#include <stdio.h>
#include <string.h>
#include "nu2api/nucore/nuvuvec.hpp"
#include "nu2api/nucore/numemory.h"
#include "nu2api/nufile/nufile.h"

extern "C" {
    static void *dirnames[16];
    static i32 numdirs;

    i32 NuSysDirOpen(void) {
        return 0;
    }

    i32 NuSysDirClose(i32 index) {
        NuMemoryGet()->GetThreadMem()->BlockFree(dirnames[index], 0);
        dirnames[index] = NULL;
        --numdirs;
        return 0;
    }

    i32 NuSysDirRead(void) {
        return 0;
    }
}
