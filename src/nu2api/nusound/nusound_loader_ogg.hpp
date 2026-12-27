#pragma once

#include "nu2api/nucore/fixed_width.h"
#include "nu2api/nusound/nusound_loader.hpp"

#include <vorbis/vorbisfile.h>

class NuSoundHeaderOGG : public NuSoundFileStreamDesc<FileHeaderOGG, 744> {
  public:
    u16 format_id;
    u16 num_channels;
    u32 sample_rate;
    u32 samples_per_second;
    u16 block_size;
    u16 bits_per_channel;
    u16 extended_data_size;
    u8 extended_data[0x16];
    OggVorbis_File ogg_file;
    u64 encoded_length_bytes;
    u64 decoded_length_bytes;
    u64 length_samples;
    f32 length_seconds;

    NuSoundHeaderOGG() = default;

    DataFormat GetDecodedDataFormat() const {
        return DataFormat::ZERO;
    }
    u64 GetEncodedLengthBytes() const {
        return encoded_length_bytes;
    }
    u64 GetLengthSamples() const {
        return length_samples;
    }
    f32 GetLengthSeconds() const {
        return length_seconds;
    }
    u64 GetDataOffset() const {
        return 0;
    }
    u32 GetNumChannels() const {
        return num_channels;
    }
    u32 GetSampleRate() const {
        return sample_rate;
    }
    u32 GetBitsPerChannel() const {
        return bits_per_channel;
    }
    u32 GetBlockSize() const {
        return block_size;
    }
    DataFormat GetEncodedDataFormat() const {
        return DataFormat::THREE;
    }
    u64 GetDecodedLengthBytes() const {
        return decoded_length_bytes;
    }
    u32 GetInterleaveSize() const {
        return bits_per_channel / 8;
    }
    u16 GetFormatID() const {
        return format_id;
    }
    u16 GetExtendedDataSize() const {
        return extended_data_size;
    }
    void *GetExtendedData() const {
        return (void *)extended_data;
    }
};

class NuSoundLoaderOGG : public NuSoundLoader {
  public:
    static i32 sMemoryUsed;

    class OGGFileCallbacks {
      private:
        NUFILE file;

      public:
        ~OGGFileCallbacks() {
        }

        virtual void SetFile(NUFILE file);
        virtual i32 Read(void *dest, u32 size);
        virtual i32 Seek(i32 offset, u32 origin);
        virtual void Close();
        virtual i32 GetPosition() const;
        virtual NUFILE GetFile() const;
    };

    NuSoundLoaderOGG();
    ~NuSoundLoaderOGG();

    NuSoundStreamDesc::DataFormat GetDecodedDataFormat();
    NuSoundStreamDesc *CreateHeader();

    bool SeekPCMSample(u64 index);
    bool SeekTime(f64 seconds);
    virtual i32 ReadHeader(NuSoundStreamDesc *header);
    i32 OpenFileForStreaming(const char *path, bool flag);
    bool SeekRawData(u64 position);
    void Close();

    static int OggCallbackClose(void *callbacks);
    static int OggCallbackSeek(void *callbacks, i64 offset, i32 origin); // NOLINT(google-runtime-int)
    static long OggCallbackTell(void *callbacks);                        // NOLINT(google-runtime-int)

  private:
    OggVorbis_File field_0x1c;
    OGGFileCallbacks file_callbacks;
    void *buffer;

    void FreeMemoryBuffer();

    static usize OggCallbackRead(void *dest, usize count, usize size, void *callbacks);
};
