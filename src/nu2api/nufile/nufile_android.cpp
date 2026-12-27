// Original nufile_android.cpp: the host device table, the generic NuFile
// helpers, the NuPSFile family and the NuSysDir stubs were one translation unit.
#include "nu2api_nufile_types.h"
#include "nu2api/nufile/android/nufile_android.h"

#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include "decomp.h"
#include "java/asset_manager.h"
#include "nu2api/nuandroid/ios_graphics.h"
#include "nu2api/nucore/nuapi.h"
#include "nu2api/nucore/numemory.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/nucore/nuthread.h"
#include "nu2api/nucore/nuvuvec.hpp"
#include "nu2api/nufile/nufile.h"
#include "nu2api/nufile/tmclient.h"

TMClient *the_tm_client;

extern "C" {
    i32 g_badGameDiscStatus;
    char application_dir[256];
    NUFILE_DEVICE host_device = {
        0,
        0,
        0xe,
        0,
        '/',

        0x400,
        -1,
        -1,

        -1,
        {0, 0, 0, 0},
        "d:",
        2,
        2,
        "",
        "Host Xbox 360 filesystem",
        "",
        "",
        "",

        &DEV_FormatName,
        &DEVHOST_Interrogate,
    };
} // extern "C"

i32 read_critical_section = -1;

static FILE *g_fileHandles[32] = {NULL};
static void *dirnames[16];
static i32 numdirs;

extern "C" {
    i32 DEVHOST_Interrogate(NUFILE_DEVICE *device) {
        device->status = 1;

        return 1;
    }

    i32 DEV_FormatName(NUFILE_DEVICE *device, char *formatted_name, char *path, i32 buf_size) {
        char buf[512];
        i32 device_name_len;
        char *subpath;
        i32 path_pos;
        i32 path_len;
        i32 sep_pos;
        char *root;

        device_name_len = NuStrLen(device->name);

        if (NuStrNICmp(path, device->name, device_name_len) == 0) {
            sep_pos = NuStrLen(device->name);
            subpath = &path[sep_pos];

            if (*subpath == '\\' || *subpath == '/') {
                NuStrCpy(buf, path);
                root = device->root;
            } else {
                root = device->root;
                NuStrCpy(buf, root);
                NuStrCat(buf, device->cur_dir);
                NuStrCat(buf, subpath);
            }
        } else {
            root = device->root;
            NuStrCpy(buf, root);
            NuStrCat(buf, device->cur_dir);
            NuStrCat(buf, path);
        }

        path_pos = NuStrLen(root);
        NuFileCorrectSlashes(device, buf + path_pos);
        NuFileReldirFix(device, buf);

        path_len = NuStrLen(buf);
        if (buf_size > path_len) {
            NuStrCpy(formatted_name, buf);
            return 1;
        }

        return 0;
    }

    i32 NuFileExists(char *name) {
        LOG_DEBUG("name=%s", name);

        return NuFileSize(name) > 0;
    }

    i32 DEVCDDVDROM_Interrogate(NUFILE_DEVICE *device) {
        device->status = 1;
        return 1;
    }

    i32 DEVMEMORYCARD_Interrogate(NUFILE_DEVICE *device) {
        device->status = 1;
        return 1;
    }

    void NuFileSetBadGameDisc(void) {
        g_badGameDiscStatus = 1;
    }

    i32 NuFileCheckBadGameDiscStatus(void) {
        return g_badGameDiscStatus;
    }
} // extern "C"

NUPSFILE NuGetFileHandlePS(void) {
    for (i32 i = 0; i < 32; i++) {
        if (g_fileHandles[i] == NULL) {
            return i;
        }
    }

    return -1;
}

NUPSFILE NuPSFileOpen(char *filepath, NUFILEMODE mode) {
    NUPSFILE ps_file;
    FILE *file;

    if (mode == NUFILE_MODE_CNT) {
        return -1;
    }

    char path[0x400] = {0};
    NuStrCpy(path, filepath);

    for (char *cursor = path; *cursor != '\0'; cursor++) {
        if (*cursor == '\\') {
            *cursor = '/';
        }
    }

    ps_file = NuGetFileHandlePS();

    file = NULL;
    switch (mode) {
        case NUFILE_READ:
            file = fopen(path, "rb");
            break;
        case NUFILE_WRITE:
            file = fopen(path, "wb");
            break;
        case NUFILE_APPEND:
            file = fopen(path, "ab+");
            break;
        default:
            return -1;
    }

    if (file == NULL) {
        return -1;
    }

    g_fileHandles[ps_file] = file;

    LOG_DEBUG("Opened file %s with index %d", path, ps_file);
    return ps_file;
}

i32 NuPSFileClose(NUPSFILE index) {
    fclose(g_fileHandles[index]);
    g_fileHandles[index] = NULL;
    return 1;
}

i32 NuPSFileRead(NUPSFILE index, void *dest, i32 len) {
    return fread(dest, 1, len, g_fileHandles[index]);
}

i32 NuPSFileWrite(NUPSFILE index, const void *src, i32 len) {
    LOG_DEBUG("index=%d, src=%p, len=%zu", index, src, len);

    FILE **files = g_fileHandles;
    return fwrite(src, 1, len, files[index]);
}

i64 NuPSFileLSeek(NUPSFILE index, i64 offset, NUFILESEEK seekMode) {
    LOG_DEBUG("file=%d, offset=0x%llx, seekMode=%d", index, offset, seekMode);

    i32 whence = 0;

    switch (seekMode) {
        case NUFILE_SEEK_START:
            whence = SEEK_SET;
            break;
        case NUFILE_SEEK_CURRENT:
            whence = SEEK_CUR;
            break;
        case NUFILE_SEEK_END:
            whence = SEEK_END;
            break;
    }

    i64 value = 0;

    if (fseek(g_fileHandles[index], offset, whence) == 0) {
        value = ftell(g_fileHandles[index]);
    }

    return value;
}

void NuPSFileInitDevices(i32 device_id, i32 reboot_iop, i32 eject) {
    if (nuapi_use_target_manager) {
        the_tm_client = new TMClient(nuapi_use_target_manager, nuapi_target_manager_mac_address);
    }

    read_critical_section = NuThreadCreateCriticalSection();
    chdir(NuIOS_GetAppBundlePath());
}

extern "C" {
    void NuFileSetAppDirectory(char *path) {
        strcpy(application_dir, path);
    }

    void NuFileGetAppDirectory(char *dest) {
        strcpy(dest, application_dir);
    }

    i32 NuFileRename(void) {
        STUBBED();
        return 0;
    }

    i32 NuFileCreateDir(void) {
        STUBBED();
        return 0;
    }

    i32 NuFileCreatePath(void) {
        STUBBED();
        return 0;
    }

    /* The original Android implementations return these fixed results. */
    i32 NuFileGetInfo(char *path, NUFILE_INFO *info) {
        (void)path;
        (void)info;
        return 1;
    }

    NUFILE NuFileOpenDir(char *path) {
        (void)path;
        STUBBED();
        return 0;
    }

    i32 NuFileReadDir(NUFILE file, void *entry) {
        (void)file;
        (void)entry;
        STUBBED();
        return 0;
    }

    void NuFileCloseDir(NUFILE file) {
        (void)file;
        STUBBED();
    }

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
} // extern "C"
