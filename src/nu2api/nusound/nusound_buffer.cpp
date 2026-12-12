#include "nu2api/nusound/nusound_buffer.hpp"

#include "nu2api/nucore/nuthread.h"

NuSoundCriticalSection NuSoundBuffer::sCriticalSection;

NuSoundBuffer::NuSoundBuffer() {
    this->context.read_size = 0;
    this->context.size2 = 0;
    this->context.start_of_stream = 0;
    this->context.end_of_stream = 0;
    this->context.field5_0x20 = 0;
    this->context.size3 = 0;

    this->address = NULL;
    this->lock_count = 0;
    this->size = 0;
    this->memory_buffer = NULL;
    this->allocated = 0;
    this->memory_discipline = NuSoundSystem::MemoryDiscipline::SAMPLE;
}

NuSoundBuffer::NuSoundBuffer(char *address, u64 size) {
    this->context.start_of_stream = 0;
    this->context.end_of_stream = 0;
    this->context.read_size = 0;
    this->context.size2 = 0;
    this->context.field5_0x20 = 0;
    this->context.size3 = 0;
    this->allocated = 1;
    this->memory_buffer = (NuSoundMemoryBuffer *)0x0;
    this->lock_count = 0;

    Provide(address, size);
}

NuSoundBuffer::~NuSoundBuffer() {
}

i32 NuSoundBuffer::Provide(char *address, u64 size) {
    this->address = address;
    this->allocated = 1;
    this->size = size;

    return 1;
}

void NuSoundBuffer::Free() {
    if (this->memory_buffer != NULL) {
        NuSoundSystem::FreeMemory(this->memory_discipline, (usize)this->memory_buffer, this->size);
    }

    this->context.start_of_stream = 0;
    this->context.end_of_stream = 0;

    this->address = NULL;
    this->size = 0;
    this->memory_buffer = NULL;

    this->context.read_size = 0;
    this->context.size2 = 0;
    this->context.size3 = 0;
    this->context.field5_0x20 = 0;
}

void *NuSoundBuffer::GetAddress() const {
    return this->address;
}

u64 NuSoundBuffer::GetBufferSize() const {
    return this->size;
}

u32 NuSoundBuffer::GetSegmentSize(u32 segments, u32 alignment) const {
    u32 result = (u32)GetBufferSize() / segments;
    if (segments != 0) {
        for (u32 index = 0; index < segments; index++) {
            u32 segment_size = (u32)GetBufferSize() / segments;
            u32 segment_start = segment_size * index;
            u32 aligned_start = (segment_start + alignment - 1) & -alignment;
            u32 available = ((u32)GetBufferSize() / segments + segment_start) - aligned_start;
            if (result > available) {
                result = available;
            }
        }
    }
    return result;
}

void *NuSoundBuffer::GetSegmentAddress(u32 index, u32 segments, u32 alignment) const {
    u8 *address = (u8 *)this->address;
    u8 *segment = address + (u32)(GetBufferSize() / segments) * index;
    return (void *)ALIGN((usize)segment, alignment);
}

NuSoundBuffer::Context &NuSoundBuffer::GetCurrentContext() {
    return this->context;
}

void NuSoundBuffer::SetCurrentContext(Context &context) {
    this->context = context;
}

void NuSoundBuffer::Lock() {
    sCriticalSection.Lock();

    // libTTapp.so 0x31e46d: only the first lock of a pool-backed buffer
    // fetches the address (a provided buffer keeps its address always).
    if (this->lock_count == 0 && this->allocated == 0) {
        this->address = this->memory_buffer->Lock("NuSoundBuffer::Lock()");
    }

    this->lock_count++;

    sCriticalSection.Unlock();
}

void NuSoundBuffer::Unlock() {
    sCriticalSection.Lock();

    this->lock_count--;

    if (this->lock_count == 0 && this->allocated == 0) {
        this->memory_buffer->Unlock();
        this->address = NULL;
    }

    sCriticalSection.Unlock();
}

bool NuSoundBuffer::IsLocked() const {
    return this->lock_count > 0;
}

bool NuSoundBuffer::IsAllocated() const {
    if (this->allocated == 0) {
        return this->memory_buffer != NULL;
    } else {
        return true;
    }
}

i32 NuSoundBuffer::Allocate(u64 size, NuSoundSystem::MemoryDiscipline disc) {
    if (IsAllocated()) {
        if (size <= this->size) {
            return 1;
        }
    }
    if (IsAllocated()) {
        Free();
    }

    this->memory_buffer = (NuSoundMemoryBuffer *)NuSoundSystem::_AllocMemory(
        disc, size, 4, "i:/SagaTouch-Android_9176564/nu2api.2013/nusound/nusound_buffer.cpp:53");
    if (this->memory_buffer == NULL) {
        if (size <= NuSoundSystem::GetFreeMemory(disc)) {
            return -2;
        }
        return -1;
    }
    this->address = this->memory_buffer;
    this->size = size;
    this->memory_discipline = disc;
    return 1;
}
