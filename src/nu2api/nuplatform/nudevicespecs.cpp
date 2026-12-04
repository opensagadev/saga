#include "decomp.h"
#include "nudevicespecs.hpp"

#include <GLES2/gl2.h>
#include <cstdlib>
#include <cstring>

#include "globals.h"
#include "nu2api/nucore/nustring.h"

NuDeviceSpecs *NuDeviceSpecs::ms_instance = NULL;

NuDeviceSpecs::NuDeviceSpecs() : specs(-2) {
    DetermineDeviceSpecs();
}

void NuDeviceSpecs::Create() {
    if (ms_instance != NULL) {
        return;
    }

    ms_instance = (NuDeviceSpecs *)malloc(sizeof(NuDeviceSpecs));
    ms_instance->DetermineDeviceSpecs();
}

void NuDeviceSpecs::Exists() {
    STUBBED();
}

void NuDeviceSpecs::Destroy() {
    if (ms_instance != NULL) {
        free(ms_instance);
        ms_instance = NULL;
    }
}

NuDeviceSpecs::~NuDeviceSpecs() {
}

void NuDeviceSpecs::DetermineDeviceSpecs() {
    char *vendor = (char *)glGetString(GL_VENDOR);
    char *renderer = (char *)glGetString(GL_RENDERER);
    char *version = (char *)glGetString(GL_VERSION);

    LOG_DEBUG("vendor: %s, renderer: %s, version: %s", vendor, renderer, version);

    glGetString(GL_SHADING_LANGUAGE_VERSION);

    this->specs = 3;

    bool adreno_320 = false;
    if (NuStrIStr(renderer, "Adreno") != NULL) {
        adreno_320 = NuStrIStr(renderer, "320") != NULL;
    }

    if (strstr(version, " 1.") != NULL) {
        this->specs = -1;
        return;
    }

    if (strstr(version, " 3.") != NULL) {
        if (!adreno_320) {
            this->specs = 3;
            if (NuStrIStr(vendor, "NVIDIA") != NULL && NuStrIStr(renderer, "Tegra") != NULL) {
                g_forceSysMemVbs = 1;
            }
            return;
        }
    } else if (strstr(version, " 2.") == NULL && !adreno_320) {
        this->specs = 3;
        return;
    }

    this->specs = 2;

    if (NuStrIStr(vendor, "Qualcomm") != NULL) {
        this->specs = 0;
        if (NuStrIStr(renderer, "Adreno") != NULL) {
            if (NuStrIStr(renderer, "320") != NULL) {
                this->specs = 2;
            }
            if (NuStrIStr(renderer, "330") != NULL) {
                this->specs = 2;
            }
        }
    } else if (NuStrIStr(vendor, "Imagination") != NULL) {
        this->specs = 0;
        if (NuStrIStr(renderer, "544MP") != NULL) {
            this->specs = 0;
        }
    } else if (NuStrIStr(vendor, "NVIDIA") != NULL) {
        this->specs = 0;
        if (NuStrIStr(renderer, "Tegra") != NULL) {
            this->specs = 3;
            if (NuStrICmp(renderer, "NVIDIA Tegra 3") == 0) {
                this->specs = 0;
            } else if (NuStrICmp(renderer, "NVIDIA Tegra 2") == 0) {
                this->specs = 0;
            }
        }
    } else if (NuStrIStr(vendor, "ARM") != NULL) {
        this->specs = 0;
        if (NuStrIStr(renderer, "Mali-T628") != NULL) {
            this->specs = 0;
        }
        if (NuStrIStr(renderer, "Mali-400") != NULL) {
            this->specs = 0;
        }
    }
}
