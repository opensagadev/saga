#pragma once

#include "decomp.h"

// Declared here for the other units that use them.
class NuInputManager;
class NuVirtualTouchDevice;
extern NuInputManager *inputManager;
extern NuVirtualTouchDevice *inputTouchDevice;
extern bool used_touch_IDs[10];
extern i32 white;
extern i32 grey;
