#pragma once

#include "Kyoto/Alloc/CMemory.hpp"
#include "rstl/intrusive_list.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CObjectId;

// The parts of a movie player. The times are microseconds. Most names inside are guesses.
namespace NMovie {

enum ELoop { kL_No, kL_Yes };
enum EForceComplete { kFC_No, kFC_Yes };

struct SConfig; // how a track is packed, in the console's own words
struct SBuffer; // some data on its way from one part to the next

// Blocks of the same size, each free one with the address of the next.
class CPool {
public:
  explicit CPool(ulong blockSize);

  void* AllocBlock(); // null when none is free
  void FreeBlock(void* block);
  // How many fit into the memory.
  ulong AddFreeBlocks(void* memory, ulong size);
  ulong CountFreeBlocks() const;
  inline ulong GetBlockSize() const { return mBlockSize; }

protected:
  struct SBlock {
    SBlock* mNext;
  };

  ulong mBlockSize;
  SBlock* mFree;
};
CHECK_SIZEOF(CPool, 0x10);

// The same, with memory of its own that grows.
class CBlockAllocator : public CPool {
public:
  CBlockAllocator(ulong blockSize, ulong alignment, ulong count, ulong growBy);
  ~CBlockAllocator();

  void Increase(ulong count);
  void Clear();
  void* Alloc();
  bool Free(void* block);

private:
  // At the end of the memory it stands for.
  struct SChunk : rstl::intrusive_list_hook< SChunk, 0, true > {
    inline explicit SChunk(ulong size) : mSize(size) {}
    inline void* GetMemory() { return reinterpret_cast< uchar* >(this) - mSize; }

    ulong mSize;
  };

  ulong mAlignment;
  ulong mGrowBy; // 0: only as many as there are
  ulong mBlockCount;
  rstl::intrusive_list< rstl::intrusive_inheritance_hook_accessor< rstl::intrusive_list_hook< SChunk, 0, true > > > mChunks;
};
CHECK_SIZEOF(CBlockAllocator, 0x40);

// Takes the tracks out of the file.
class IExtractor {
public:
  enum ETrackType { kTT_Audio, kTT_Video };

  virtual ~IExtractor() {}
  virtual bool IsInitialized() const = 0;
  virtual int GetTrackCount() const = 0;
  virtual const SConfig& GetTrackConfig(int track) const = 0;
  virtual ETrackType GetTrackType(int track) const = 0;
  virtual const rstl::string& GetTrackName(int track) const = 0;
  virtual long GetTrackDuration(int track) const = 0;
  virtual int GetTrackBitRate(int track) const = 0;
  virtual int GetTrackWidth(int track) const = 0;
  virtual int GetTrackHeight(int track) const = 0;
  virtual int GetTrackFrameRate(int track) const = 0;
  virtual int GetTrackChannelCount(int track) const = 0;
  virtual int GetTrackSampleRate(int track) const = 0;
  // Of the piece that comes next.
  virtual int GetSampleTrack() = 0;
  virtual bool IsSampleDue(long time) = 0;
  virtual void ReadSample(SBuffer* buffer) = 0;
  virtual void Advance(ELoop loop) = 0;
  virtual bool IsAtEnd() = 0;
};

class IDecoder {
public:
  virtual ~IDecoder() {}
  virtual int GetOutputSize() const = 0;
  virtual int GetOutputAlignment() const = 0;
  virtual SBuffer* GetInputBuffer() = 0; // null when it has none left
  virtual void QueueInputBuffer(SBuffer* buffer) = 0;
  virtual bool Decode(SBuffer* output) = 0;
  virtual bool IsAtEnd() const = 0;
};

class IPlayer {
public:
  virtual ~IPlayer() {}
  virtual SBuffer* GetBuffer() = 0; // null when it has none left
  virtual void QueueBuffer(SBuffer* buffer) = 0;
  // Whether it played some more. The other time is where the sound is then.
  virtual bool Play(long time, long& played) = 0;
  virtual void Pause() = 0;
  virtual void Render() = 0;
  virtual bool IsFinished() const = 0;
};

rstl::single_ptr< IExtractor > make_extractor(const CObjectId& id, int storeId);
rstl::single_ptr< IExtractor > make_extractor(const rstl::string& name);
rstl::single_ptr< IDecoder > make_audio_decoder(const SConfig& config);
rstl::single_ptr< IDecoder > make_video_decoder(const SConfig& config);
rstl::single_ptr< IPlayer > make_audio_player(int bufferSize, int alignment, int channels, int sampleRate, float volume,
                                              long preload);
rstl::single_ptr< IPlayer > make_video_player(int bufferSize, int alignment, int frameRate);

} // namespace NMovie
