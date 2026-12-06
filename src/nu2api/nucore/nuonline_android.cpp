#include "decomp.h"
#include "nu2api/nucore/nuonline.h"
#include "nu2api/nucore/nupad.h"
// This translation unit owns the header's six VuVec statics in the original ELF.
#include "nu2api/nucore/nuvuvec.hpp"

extern "C" {
i32 g_signedinUser = -1;
i32 g_newsignin = -1;
i32 g_signedinProfiles[4];
i32 g_changedProfiles[4];
i32 g_changedSettings[4];
i32 g_signinUIFinishedDisplaying;
}

i32 NuOnlineAchievementAchievedProfile(i32, i32, NUONLINEACHIEVEMENTCALLBACK) {
    STUBBED();
    return 0;
}

extern "C" {
    i32 NuOnlineAchievementAchievedExPS(i32 player, i32 achievement, NUONLINEACHIEVEMENTCALLBACK callback) {
        if ((u32)player > 2) return 0;
        return NuOnlineAchievementAchievedProfile(g_nupadMapping[player].port, achievement, callback);
    }
    i32 NuOnlineAchievementAchievedPS(i32 achievement, NUONLINEACHIEVEMENTCALLBACK callback) {
        return NuOnlineAchievementAchievedProfile(g_signedinUser, achievement, callback);
    }
    i32 NuOnlineHasPlayerDownloadedPS(u32) {
        STUBBED();
        return 0;
    }
    i32 NuOnlineHasPlayerSignedInExPS(void) {
        STUBBED();
        return 0;
    }
    i32 NuOnlineHasPlayerSignedInPS(void) { return g_signedinUser != -1; }
    void NuOnlineInitPS(void) {
        STUBBED();
    }
    void NuOnlineSetContextExPS(i32 player, i32 context, i32 value) {
        if ((u32)player <= 2) NuOnlineSetContextProfilePS(g_nupadMapping[player].port, context, value);
    }
    void NuOnlineSetContextPS(i32 context, i32 value) { NuOnlineSetContextProfilePS(g_signedinUser, context, value); }
    void NuOnlineSetDefaultContextExPS(i32 player, i32 context, i32 value) {
        if ((u32)player <= 2) NuOnlineSetDefaultContextProfilePS(g_nupadMapping[player].port, context, value);
    }
    void NuOnlineSetDefaultContextPS(i32 context, i32 value) {
        NuOnlineSetDefaultContextProfilePS(g_signedinUser, context, value);
    }
    void NuOnlineSetDefaultPresenceModeExPS(i32 player, i32 mode) {
        if ((u32)player <= 2) NuOnlineSetDefaultPresenceModeProfilePS(g_nupadMapping[player].port, mode);
    }
    void NuOnlineSetDefaultPresenceModePS(i32 mode) {
        NuOnlineSetDefaultPresenceModeProfilePS(g_signedinUser, mode);
    }
    void NuOnlineSetPresenceModeExPS(i32 player, i32 mode) {
        if ((u32)player <= 2) NuOnlineSetPresenceModeProfilePS(g_nupadMapping[player].port, mode);
    }
    void NuOnlineSetPresenceModePS(i32 mode) { NuOnlineSetPresenceModeProfilePS(g_signedinUser, mode); }
    void NuOnlineSetProfilePlayer(void) {
        STUBBED();
    }
    void NuOnlineSetPropertyExPS(i32 player, i32 property, i32 size, void *data) {
        if ((u32)player <= 2) NuOnlineSetPropertyProfilePS(g_nupadMapping[player].port, property, size, data);
    }
    void NuOnlineSetPropertyPS(i32 property, i32 size, void *data) {
        NuOnlineSetPropertyProfilePS(g_signedinUser, property, size, data);
    }
    i32 NuOnlineSignInPlayerPS(void) {
        STUBBED();
        return 0;
    }
}
void NuOnlineResetProfiles() {
    g_signedinUser = -1;
}
void NuOnlineSetPresenceModeProfilePS(i32, i32) {
    STUBBED();
}
void NuOnlineSetDefaultPresenceModeProfilePS(i32, i32) {
    STUBBED();
}
void NuOnlineSetContextProfilePS(i32, i32, i32) {
    STUBBED();
}
void NuOnlineSetDefaultContextProfilePS(i32, i32, i32) {
    STUBBED();
}

void NuOnlineSetPropertyProfilePS(i32, i32, i32, void *) {
    STUBBED();
}
