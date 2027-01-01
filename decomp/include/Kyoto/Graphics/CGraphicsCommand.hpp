#pragma once

#include "Kyoto/Alloc/IAllocator.hpp"
#include "Kyoto/Basics/NHardwareContext.hpp"
#include "Kyoto/Math/CAABox2i.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CGraphicsFrameToken;
class CGraphicsSyncToken;
class IGraphicsContext;

// What a command for the graphics thread is about. The names are guesses, by what the thread does then.
enum EGraphicsCommand {
  kGC_InitializeFrame,
  kGC_FinalizeFrame,
  kGC_BeginFrame,
  kGC_EndFrame,
  kGC_CaptureFrame,
  kGC_PresentFrame,
  kGC_Shutdown,
  kGC_FlushQueue,
  kGC_ProcessSyncToken,
  kGC_ProcessMaterialArchive,
  kGC_FlushUnusedMaterialPermutations,
  kGC_Scene = 12,
  kGC_RenderJob,
  kGC_CreateContext,
  kGC_DeleteContext,
  kGC_UseContext,
  kGC_ResizeContext,
  kGC_SetContextStatus,
  kGC_SetHardwareMode,
  kGC_Nothing = 21, // only that much is known: nothing is done for it
  kGC_Custom = 23,
  kGC_TickMainThreadMaintenance,
  kGC_ReleaseToBackground
};

// Something that the game's thread has the graphics thread do. They have a pool of their own.
class CGraphicsCommand {
public:
  explicit CGraphicsCommand(EGraphicsCommand command);
  virtual ~CGraphicsCommand();

  bool IsAllocatedFromCommandPool() const;

  static void* operator new(size_t size, const char* file, const char* type);
  static void* operator new(size_t size, const char* file, const char* type, IAllocator::EHint hint);
  static void operator delete(void* ptr, size_t size);
  static void operator delete(void* ptr, const char* file, const char* type);
  static void operator delete(void* ptr, const char* file, const char* type, IAllocator::EHint hint);
  static void* allocate(size_t size);
  static void deallocate(void* ptr);

  inline EGraphicsCommand GetCommand() const { return mCommand; } // the name is a guess

private:
  EGraphicsCommand mCommand;
};
CHECK_SIZEOF(CGraphicsCommand, 0x10);

// Has a token told that the graphics thread is here. The names of the fields of all these are guesses.
class CGraphicsProcessSyncToken : public CGraphicsCommand {
public:
  explicit CGraphicsProcessSyncToken(const rstl::ncrc_ptr< CGraphicsSyncToken >& token);
  ~CGraphicsProcessSyncToken() override;

  rstl::ncrc_ptr< CGraphicsSyncToken > mToken;
};
CHECK_SIZEOF(CGraphicsProcessSyncToken, 0x20);

// Reads an archive of materials, from a file or from memory.
class CGraphicsProcessMaterialArchiveCommand : public CGraphicsCommand {
public:
  struct SInfo {
    explicit SInfo(const rstl::string& path);
    SInfo(const rstl::rc_ptr< uchar >& data, uint size);

    rstl::string mPath;
    rstl::rc_ptr< uchar > mData;
    uint mSize;
  };
  CHECK_SIZEOF(SInfo, 0x30);

  explicit CGraphicsProcessMaterialArchiveCommand(const SInfo& info);
  ~CGraphicsProcessMaterialArchiveCommand() override;

  SInfo mInfo;
};
CHECK_SIZEOF(CGraphicsProcessMaterialArchiveCommand, 0x40);

// Does what it wants itself.
class CGraphicsCustomCommand : public CGraphicsCommand {
public:
  CGraphicsCustomCommand();
  ~CGraphicsCustomCommand() override;
  virtual void Execute() const = 0; // the name is a guess
};
CHECK_SIZEOF(CGraphicsCustomCommand, 0x10);

class CGraphicsBeginFrameCommand : public CGraphicsCommand {
public:
  inline explicit CGraphicsBeginFrameCommand(const rstl::ncrc_ptr< CGraphicsFrameToken >& token)
  : CGraphicsCommand(kGC_BeginFrame), mToken(token) {}
  ~CGraphicsBeginFrameCommand() override;

  rstl::ncrc_ptr< CGraphicsFrameToken > mToken;
};
CHECK_SIZEOF(CGraphicsBeginFrameCommand, 0x20);

class CGraphicsFlushQueueCommand : public CGraphicsCommand {
public:
  inline explicit CGraphicsFlushQueueCommand(const rstl::ncrc_ptr< CGraphicsFrameToken >& token)
  : CGraphicsCommand(kGC_FlushQueue), mToken(token) {}
  ~CGraphicsFlushQueueCommand() override;

  rstl::ncrc_ptr< CGraphicsFrameToken > mToken;
};
CHECK_SIZEOF(CGraphicsFlushQueueCommand, 0x20);

class CGraphicsContextCommand : public CGraphicsCommand {
public:
  inline CGraphicsContextCommand(EGraphicsCommand command, const rstl::ncrc_ptr< IGraphicsContext >& context)
  : CGraphicsCommand(command), mContext(context) {}
  ~CGraphicsContextCommand() override;

  rstl::ncrc_ptr< IGraphicsContext > mContext;
};
CHECK_SIZEOF(CGraphicsContextCommand, 0x20);

class CGraphicsContextResizeCommand : public CGraphicsContextCommand {
public:
  inline CGraphicsContextResizeCommand(const rstl::ncrc_ptr< IGraphicsContext >& context, const CAABox2i& bounds)
  : CGraphicsContextCommand(kGC_ResizeContext, context), mBounds(bounds) {}

  CAABox2i mBounds;
};
CHECK_SIZEOF(CGraphicsContextResizeCommand, 0x30);

class CGraphicsSetContextStatusCommand : public CGraphicsContextCommand {
public:
  inline CGraphicsSetContextStatusCommand(const rstl::ncrc_ptr< IGraphicsContext >& context, uint status)
  : CGraphicsContextCommand(kGC_SetContextStatus, context), mStatus(status) {}

  uint mStatus;
};
CHECK_SIZEOF(CGraphicsSetContextStatusCommand, 0x28);

class CGraphicsSetHardwareModeCommand : public CGraphicsCommand {
public:
  inline CGraphicsSetHardwareModeCommand(NHardwareContext::EMode mode,
                                         const NHardwareContext::SClockRates& clockRates)
  : CGraphicsCommand(kGC_SetHardwareMode), mMode(mode), mClockRates(clockRates) {}

  NHardwareContext::EMode mMode;
  NHardwareContext::SClockRates mClockRates;
};
CHECK_SIZEOF(CGraphicsSetHardwareModeCommand, 0x20);
