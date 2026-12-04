#pragma once

#include "decomp.h"

#include <pthread.h>

#include "nu2api/nucore/numemory.h"
#include "nu2api/nufile/nufile.h"
#include "nu2api/nusound/nusound_buffer.hpp"
#include "nu2api/nusound/nusound_streamdesc.hpp"

class NuSoundLoaderWAV;

class NuThreadEvent {
  public:
    pthread_mutex_t mutex;
    pthread_cond_t cond;
    bool a;
    bool b;

    NuThreadEvent() {
        pthread_mutex_init(&mutex, NULL);
        pthread_cond_init(&cond, NULL);
        a = false;
        b = false;
    }
    ~NuThreadEvent() {
        pthread_mutex_destroy(&mutex);
        pthread_cond_destroy(&cond);
    }

    void Set() {
        pthread_mutex_lock(&mutex);
        if (!a) {
            bool broadcast = b;
            a = true;
            if (!broadcast) {
                pthread_cond_signal(&cond);
            } else {
                pthread_cond_broadcast(&cond);
            }
        }
        pthread_mutex_unlock(&mutex);
    }
};

class NuSoundLoader {
  protected:
    NUFILE file;
    i32 field2_0x8;
    i32 field3_0xc;
    NuSoundStreamDesc *desc;
    NuSoundOutOfMemCallback *oom;
    const char *path;

  public:
    NuSoundLoader();

    static void operator delete(void *allocation) {
        NuMemoryGet()->GetThreadMem()->BlockFree(allocation, 0);
    }

    void CloseStream();
    static u64 Deinterleave(char *data, int length, char **dest, int sample_size, NuSoundSystem::ChannelConfig config);
    static void *GetChannelAddress(NuSoundBuffer *, NuSoundStreamDesc *, NuSoundSystem::AudioChannel);
    // libTTapp calls this after clearing its loader pointer.  The routine never
    // reads `this`; exposing that original static-style semantic to sanitizer
    // builds avoids manufacturing a non-null object that the target did not use.
    SAGA_HOST_STATIC void ReleaseHeader(NuSoundStreamDesc *);
    i32 LoadFromFile(const char *name, NuSoundStreamDesc *desc, NuSoundBuffer *buffer, NuSoundOutOfMemCallback *oom);
    i32 Load(NuSoundStreamDesc *desc, NuSoundBuffer *buffer);

    // virtual methods
    virtual ~NuSoundLoader();

    virtual NuSoundStreamDesc *CreateHeader() = 0;

    virtual i32 OpenForStreaming(const char *path, f64 param2, NuSoundStreamDesc *desc, bool param4);
    virtual NuSoundBuffer::Context FillStreamBuffer(NuSoundBuffer *buffer, bool param2);

    virtual bool SeekRawData(u64 position);
    virtual bool SeekPCMSample(u64 index) = 0;
    virtual bool SeekTime(f64 seconds) = 0;

    virtual i32 OpenFileForStreaming(const char *path, bool unused);
    virtual void Close();

    virtual i32 ReadHeader(NuSoundStreamDesc *desc) = 0;
    virtual u64 ReadData(void *buffer, u64 size);
};

// Canonical WAV fmt header; overlays the head of the stream desc
// (ReadRIFFHeaderChunk reads its 18 on-disk bytes straight into the desc fields).
struct FileHeaderWAV {
    u16 format;
    u16 num_channels;
    u32 sample_rate;
    u32 byte_rate;
    u16 block_size;
    u16 bits_per_channel;
    u16 extended_size;
};

// Size of the fmt chunk as stored on disk (the struct itself pads to 20 bytes).
#define FILEHEADERWAV_DISK_SIZE 18
DECOMP_ASSERT(offsetof(FileHeaderWAV, extended_size) + sizeof(u16) == FILEHEADERWAV_DISK_SIZE, "FileHeaderWAV size");

struct FileHeaderOGG;

// Retail inserts this header-typed layer between NuSoundStreamDesc and the
// concrete WAV/OGG descriptions; it only contributes its own destructors.
template <typename Header, i32 HeaderSize> class NuSoundFileStreamDesc : public NuSoundStreamDesc {
  public:
    virtual ~NuSoundFileStreamDesc() {
    }
};

// Stream desc for WAV / MIB files: raw PCM, encoded and decoded format are
// identical, so these sources never need a decoder.
class NuSoundHeaderWAV : public NuSoundFileStreamDesc<FileHeaderWAV, FILEHEADERWAV_DISK_SIZE> {
  public:
    u16 format_id;
    u16 num_channels;
    u32 sample_rate;
    u32 samples_per_second;
    u16 block_size;
    u16 bits_per_channel;
    u16 extended_data_size;
    u16 extended_data;
    u64 encoded_length_bytes;
    u64 data_position; // absolute file offset of the data chunk

    DataFormat GetDecodedDataFormat() const override {
        return DataFormat::ZERO;
    }
    DataFormat GetEncodedDataFormat() const override {
        return DataFormat::ZERO;
    }
    u64 GetEncodedLengthBytes() const override {
        return this->encoded_length_bytes;
    }
    u64 GetDecodedLengthBytes() const override {
        return this->encoded_length_bytes;
    }
    u64 GetLengthSamples() const override {
        return GetEncodedLengthBytes() / (static_cast<i32>(GetBitsPerChannel()) / 8);
    }
    f32 GetLengthSeconds() const override {
        return (f32)GetLengthSamples() / (f32)(i32)GetSampleRate();
    }
    u64 GetDataOffset() const override {
        return this->data_position;
    }
    u32 GetNumChannels() const override {
        return this->num_channels;
    }
    u32 GetSampleRate() const override {
        return this->sample_rate;
    }
    u32 GetBitsPerChannel() const override {
        return this->bits_per_channel;
    }
    u32 GetBlockSize() const override {
        return this->block_size;
    }
    u32 GetInterleaveSize() const override {
        return 0;
    }
    u16 GetFormatID() const override {
        return this->format_id;
    }
    u16 GetExtendedDataSize() const override {
        return this->extended_data_size;
    }
    void *GetExtendedData() const override {
        return (void *)&this->extended_data;
    }
};

class NuSoundLoaderWAV : public NuSoundLoader {
  public:
    // One RIFF chunk header as read from the file.
    struct ChunkInfo {
        u32 id;
        u32 size;
    };

    // Per-request entry for the RIFF chunk walker: the expected chunk ids
    // (fmt / data), the reader callbacks and the found chunk infos + state.
    struct ChunkReadRequest {
        u32 chunk_id;
        u32 (*reader)(i32 file, NuSoundStreamDesc *desc, const ChunkInfo &info, NuSoundLoaderWAV *loader);
        u32 state;
        ChunkInfo chunk_info;
    };

    NuSoundLoaderWAV();
    ~NuSoundLoaderWAV();

    NuSoundStreamDesc *CreateHeader() override;
    i32 ReadHeader(NuSoundStreamDesc *desc) override;
    bool SeekPCMSample(u64 index) override;
    bool SeekTime(f64 seconds) override;

    static u32 ReadDataChunk(i32 file, NuSoundStreamDesc *desc, const ChunkInfo &info, NuSoundLoaderWAV *loader);
    static u32 ReadRIFFHeaderChunk(i32 file, NuSoundStreamDesc *desc, const ChunkInfo &info, NuSoundLoaderWAV *loader);
    u32 FindChunk(i32 file, u32 id, ChunkInfo &info);
    u32 FindChunks(i32 file, NuSoundStreamDesc *desc, ChunkReadRequest *requests, u32 count);
    static u32 MakeFourCC(char *cc);
    static void EndianFlipWAVHeader(FileHeaderWAV *header);
};
