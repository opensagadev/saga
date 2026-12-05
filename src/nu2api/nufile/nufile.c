#include "nu2api/nufile/nufile.h"

#include "decomp.h"

#include "nu2api/nucore/nustring.h"
#include <string.h>

i32 g_badGameDiscStatus = 0;
char application_dir[256] = {0};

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

i32 NuFileCreatePath(void) {
    STUBBED();
    return 0;
}

i32 NuFileCreateDir(void) {
    STUBBED();
    return 0;
}

void NuFileCloseDir(NUFILE file) {
    (void)file;
    STUBBED();
}

NUFILE NuFileOpenDir(char *path) {
    (void)path;
    STUBBED();
    return 0;
}

/* The original Android implementations return these fixed results. */
i32 NuFileGetInfo(char *path, NUFILE_INFO *info) {
    (void)path;
    (void)info;
    return 1;
}

i32 NuFileRename(void) {
    STUBBED();
    return 0;
}

void NuFileSetBadGameDisc(void) {
    g_badGameDiscStatus = 1;
}

i32 NuFileCheckBadGameDiscStatus(void) {
    return g_badGameDiscStatus;
}

void NuFileSetAppDirectory(char *path) {
    strcpy(application_dir, path);
}

void NuFileGetAppDirectory(char *dest) {
    strcpy(dest, application_dir);
}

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

i32 NuFileReadDir(NUFILE file, void *entry) {
    (void)file;
    (void)entry;
    STUBBED();
    return 0;
}

i32 NuFileExists(char *name) {
    LOG_DEBUG("name=%s", name);

    return NuFileSize(name) > 0;
}
