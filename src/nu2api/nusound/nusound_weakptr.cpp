#include "nusound_weakptr.hpp"

class NuSoundBufferCallback;
template void NuSoundWeakPtrObj<NuSoundBufferCallback>::Link(NuSoundWeakPtrListNode *);
template void NuSoundWeakPtr<NuSoundBufferCallback>::Set(NuSoundBufferCallback *ptr);
