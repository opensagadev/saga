#pragma once

#include "nu2api/nucore/common.h"
#include "nu2api/nucore/nuelist.hpp"
#include "nu2api/nusound/nulist.hpp"

#include "decomp.h"

class NuSoundEffect;

class NuSoundBus : public NuEListEntry<NuSoundBus> {
    f32 output_mix[8];
    NuSoundBus *parent_bus;
    NuList<NuSoundEffect *> effects;
    char name[128];

  public:
    NuSoundBus(const char *name, bool is_master);
    NuSoundBus(const char *name, NuSoundBus *parent);
    ~NuSoundBus();

    const char *GetName();

    bool AddEffect(NuSoundEffect *);
    void RemoveEffect(NuSoundEffect *);
    void ApplyFinalMix(float *);
    void GetOutputMix(float *);
    void SetOutputMix(float);
    void SetOutputMix(float *);
    void SetOutputBus(NuSoundBus *);
};

DECOMP_ASSERT(sizeof(NuSoundBus) == 0xc8, "NuSoundBus size");
