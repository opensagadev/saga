#include "nu2api/nusound/nusound_loader.hpp"
#include "nu2api/nusound/nusound_system.hpp"

#include "nu2api/numath/nufloat.h"
#include "nu2api/nucore/nustring.h"

#include <string.h>

NuSoundLoader::NuSoundLoader() {
    this->file = 0;
    this->field2_0x8 = 0;
    this->field3_0xc = 0;
    this->desc = NULL;
    this->oom = NULL;
}

NuSoundLoader::~NuSoundLoader() {
}

void NuSoundLoader::CloseStream() {
    this->Close();
}

u64 NuSoundLoader::Deinterleave(char *data, i32 length, char **dest, i32 sample_size,
                                NuSoundSystem::ChannelConfig config) {
    i32 channels = (i32)config;
    i32 frames = length / (sample_size * channels);
    u64 copied = 0;

    for (i32 frame = 0; frame < frames; frame++) {
        for (i32 channel = 0; channel < channels; channel++) {
            for (i32 byte = 0; byte < sample_size; byte++) {
                *dest[channel] = *data;
                dest[channel]++;
                data++;
                copied++;
            }
        }
    }
    return copied;
}

void *NuSoundLoader::GetChannelAddress(NuSoundBuffer *buffer, NuSoundStreamDesc *desc,
                                       NuSoundSystem::AudioChannel channel) {
    i32 channels = (i32)desc->GetNumChannels();
    u64 channel_size = buffer->GetBufferSize() / (i64)channels;
    return (char *)buffer->GetAddress() + (u32)channel_size * (i32)channel;
}

void NuSoundLoader::ReleaseHeader(NuSoundStreamDesc *desc) {
    desc->~NuSoundStreamDesc();
    NuSoundSystem::FreeMemory(NuSoundSystem::MemoryDiscipline::SCRATCH, reinterpret_cast<usize>(desc), 0);
}

i32 NuSoundLoader::LoadFromFile(const char *name, NuSoundStreamDesc *desc, NuSoundBuffer *buffer,
                                NuSoundOutOfMemCallback *oom) {
    this->oom = oom;
    this->path = name;

    NUFILE file = NuFileOpen(const_cast<char *>(name), NUFILE_READ);
    this->file = file;

    if (file == 0) {
        return 2;
    }

    return Load(desc, buffer);
}

i32 NuSoundLoader::Load(NuSoundStreamDesc *desc, NuSoundBuffer *buffer) {
    i32 result = ReadHeader(desc);
    if (result != 1) {
        Close();
        return result;
    }

    bool decode_on_open = desc->DecodeStreamOnOpen();
    bool use_decoded_length = NuStrIStr(const_cast<char *>(this->path), "coin") != NULL ||
                              NuStrIStr(const_cast<char *>(this->path), "counter") != NULL ||
                              NuStrIStr(const_cast<char *>(this->path), "fs_") != NULL ||
                              NuStrIStr(const_cast<char *>(this->path), "saber") != NULL || decode_on_open;
    u64 length = use_decoded_length ? desc->GetDecodedLengthBytes() : desc->GetEncodedLengthBytes();

    result = buffer->Allocate(length, NuSoundSystem::MemoryDiscipline::SAMPLE);
    if (result != 1) {
        if (this->oom != NULL) {
            if (result == -2) {
                if (!this->oom->CompactMemory((u32)length)) {
                    Close();
                    return 5;
                }
            } else if (!this->oom->ReleaseMemory((u32)length)) {
                Close();
                return 5;
            }
        }
        result = buffer->Allocate(length, NuSoundSystem::MemoryDiscipline::SAMPLE);
        if (result != 1) {
            Close();
            return 5;
        }
    }

    this->desc = desc;
    buffer->Lock();
    memset(buffer->GetAddress(), 0, length);
    SeekRawData(0);
    u64 read = ReadData(buffer->GetAddress(), length);

    NuSoundBuffer::Context context;
    context.read_size = read;
    context.size2 = read;
    context.size3 = 0;
    context.start_of_stream = 1;
    context.end_of_stream = 1;
    context.field5_0x20 = 0;
    buffer->SetCurrentContext(context);
    buffer->Unlock();

    if (read == 0) {
        Close();
        buffer->Free();
        return 4;
    }
    Close();
    return 1;
}

i32 NuSoundLoader::OpenForStreaming(const char *path, f64 length, NuSoundStreamDesc *desc, bool param4) {
    i32 ret = OpenFileForStreaming(path, param4);
    if (ret != 1) {
        return ret;
    }

    ret = ReadHeader(desc);
    if (ret != 1) {
        Close();
        return ret;
    }

    this->desc = desc;

    if (SeekTime(NuFmod(length, desc->GetLengthSeconds())) == 0) {
        SeekTime(0);
    }

    return 1;
}

NuSoundBuffer::Context NuSoundLoader::FillStreamBuffer(NuSoundBuffer *buffer, bool param3) {
    NuSoundBuffer::Context context = NuSoundBuffer::Context();

    memset(&context, 0, sizeof(context));

    if (this->file == 0) {
        return context;
    }

    buffer->Lock();
    u8 *data = (u8 *)buffer->GetAddress();
    u64 buffer_size = buffer->GetBufferSize();

    while (context.size2 < buffer_size) {
        u64 read_size = buffer_size - context.size2;
        u64 size = ReadData(data, read_size);
        context.read_size += size;
        context.size2 += size;
        data += size;

        if (read_size != size) {
            SeekRawData(0);
            context.size3 = context.read_size;
            u64 size_limit = buffer->GetBufferSize();
            u64 encoded_size = this->desc->GetEncodedLengthBytes();
            if (size_limit >= encoded_size || !param3) {
                context.end_of_stream = 1;
                break;
            }
        }
    }
    buffer->SetCurrentContext(context);
    buffer->Unlock();
    return context;
}

bool NuSoundLoader::SeekRawData(u64 position) {
    if (this->desc == NULL || this->desc->GetEncodedLengthBytes() < position || this->file == 0) {
        return 0;
    } else {
        u64 data_offset = this->desc->GetDataOffset();
        NuFileSeek(this->file, data_offset + position, NUFILE_SEEK_START);
        return 1;
    }
}

i32 NuSoundLoader::OpenFileForStreaming(char const *name, bool) {
    this->file = NuFileOpen(const_cast<char *>(name), NUFILE_READ);

    return this->file == 0 ? 2 : 1;
}

void NuSoundLoader::Close() {
    if (this->file != 0) {
        NuFileClose(this->file);
    }
    this->file = 0;
}

u64 NuSoundLoader::ReadData(void *dest, u64 size) {
    LOG_DEBUG("NuSoundLoader::ReadData: dest=%p, size=%lu", dest, size);

    u64 read = 0;

    if (this->file != 0) {
        read = NuFileRead(this->file, dest, size);
    }

    return read;
}
