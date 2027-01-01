#pragma once

#include "types.h"

// The console's movie library: takes a file apart and decodes its tracks. The names of the functions and types are its own.
namespace movie {

enum Status { kStatus_Ok = 0, kStatus_EndOfStream = 0x2000 };
enum ContainerType { kContainer_Mpeg4 = 1 };
enum CacheSize { kCacheSize_2 = 2 };
enum DecoderType { kDecoder_VideoAvc = 1, kDecoder_AudioAac = 4 };
enum DecoderOutputFormat { kOutput_Audio = 1, kOutput_Video = 4 };
enum DecoderMode { kMode_1 = 1 };

typedef const char* StringValue;

// A track's or a piece's properties, by name.
class MediaData {
public:
  MediaData();
  MediaData(const MediaData& other);
  ~MediaData();

  void Clear();
  bool FindString(const char* name, StringValue* value) const;
  bool FindInt32(const char* name, int* value) const;
  bool FindInt64(const char* name, long* value) const;

private:
  void* mImplementation;
};
CHECK_SIZEOF(MediaData, 0x8);

class Buffer {
public:
  Buffer();
  Buffer(void* memory, ulong size);
  ~Buffer();

  uchar* Base() const;
  int Offset() const;
  ulong Size() const;

private:
  ulong x0_[8];
};
CHECK_SIZEOF(Buffer, 0x40);

// Where the extractor reads from.
class ClientStreamReader {
public:
  virtual ~ClientStreamReader() {}
  virtual bool Open(const char* path, void** handle) = 0;
  virtual ulong ReadAt(void* handle, long offset, void* to, ulong size) = 0;
  virtual bool Close(void* handle) = 0;
  virtual void GetSize(void* handle, long* size) = 0;
};

class Extractor {
public:
  Extractor(ContainerType type, CacheSize cache);
  ~Extractor();

  Status SetDataSource(ClientStreamReader* reader, const char* path);
  Status GetTrackCount(int* count);
  Status GetTrackConfiguration(int track, MediaData* configuration);
  Status SelectTrack(int track);
  Status GetTrackIndexForAvailableData(ulong* track);
  Status GetSampleTime(long* time);
  Status Read(Buffer* to);
  Status Advance();
  Status SeekTo(long time);

private:
  void* mImplementation;
  ulong x8_;
};
CHECK_SIZEOF(Extractor, 0x10);

struct DecoderEvents {
  inline DecoderEvents() : x0_(nullptr), x8_(nullptr), x10_(nullptr), x18_(nullptr) {}

  void* x0_;
  void* x8_;
  void* x10_;
  void* x18_;
};

class Decoder {
public:
  Decoder(DecoderType type, DecoderOutputFormat format, DecoderMode mode, int threadPriority);
  ~Decoder();

  Status RegisterClientEvents(DecoderEvents* events);
  Status Configure(MediaData* configuration);
  Status Start();
  Status Stop();
  Status AcquireInputBufferIndex(int* index, int* left);
  Status GetInputBuffer(int index, Buffer* buffer);
  Status SendInputBufferForDecode(int index, int offset, int size, long time, uint flags);
  Status AcquireOutputBufferIndex(int* index, long* time, uint* flags, int* left);
  Status GetOutputBuffer(int index, Buffer* to, MediaData* info);
  Status GetOutputFormat(MediaData* format);
  Status ReleaseOutputBufferIndex(int index);
  Status GetOutputBufferSize(int* size, int* alignment);

private:
  void* mImplementation;
  ulong x8_;
};
CHECK_SIZEOF(Decoder, 0x10);

int GetThreadPriority();
void SetAllocator(void* (*allocate)(ulong size, ulong alignment, void* user), void (*free)(void* memory, void* user),
                  void* (*reallocate)(void* memory, ulong size, void* user), void* user);
void SetCoreMask(ulong mask); // the processor cores that its threads may use

} // namespace movie
