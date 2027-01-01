#pragma once

#include "Kyoto/Graphics/CGraphicsBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsEventToken.hpp"
#include "Kyoto/Graphics/NGraphicsServerCmdProc.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CGraphicsDeviceContext;

// Memory for the vertices and instances of one picture. The names of the fields are guesses.
namespace NParticleGfxMem {

// Memory that is used up from the front. When nothing more fits, it waits until the graphics card is done with it.
struct SBufferChunk {
  enum EState { kS_Open, kS_Full, kS_Waiting };

  rstl::ncrc_ptr< CGraphicsBufferToken > mBuffer;
  rstl::ncrc_ptr< CGraphicsEventToken > mEvent;
  uint mUsed = 0;
  EState mState = kS_Open;
  rstl::optional_object< SGraphicsBufferLockDesc > mLock;
  int mBusy = 0; // somebody is writing to it
};
CHECK_SIZEOF(SBufferChunk, 0x50);

struct SData {
  inline SData() : mChunks(32), mUsers(0) {}
  ~SData();

  rstl::reserved_vector< SBufferChunk, 32 > mChunks;
  int mUsers;
};
CHECK_SIZEOF(SData, 0xa10);

void add_ref();
void dec_ref();
void begin_frame();
void end_frame(CGraphicsDeviceContext& context);
void before_shutdown();

struct CAlloc {
  inline CAlloc() : mChunk(-1), mData(nullptr), mOffset(0) {}

  int mChunk; // -1 without memory
  uchar* mData;
  uint mOffset;
};
CHECK_SIZEOF(CAlloc, 0x18);

// The memory can be written for as long as it lives.
class CScopedAlloc {
public:
  CScopedAlloc(CGraphicsDeviceContext& context, CAlloc* alloc, uint size, uint alignment);
  ~CScopedAlloc();

  inline uchar* GetData() const { return mAlloc->mData; } // null when there was no room

private:
  CGraphicsDeviceContext& mContext;
  CAlloc* mAlloc;
};
CHECK_SIZEOF(CScopedAlloc, 0x10);

CAlloc open_alloc(CGraphicsDeviceContext& context, uint size, uint alignment);
void close_alloc(CGraphicsDeviceContext& context, CAlloc& alloc);
const CGraphicsBufferToken* buffer_for_alloc(const CAlloc& alloc);
void initialize_buffer_chunk(SBufferChunk& chunk, uint size);
bool graphics_device_status_changed_callback(NGraphicsServerCmdProc::EDeviceStatus status);

extern SData sData;
extern NGraphicsServerCmdProc::SStatusChangedCallback sDeviceChangedCallback;

} // namespace NParticleGfxMem
