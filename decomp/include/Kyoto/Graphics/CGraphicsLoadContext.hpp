#pragma once

#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class IObj;

// Work of the loaders for the graphics thread.
class IGraphicsLoadQueueCommand {
public:
  virtual ~IGraphicsLoadQueueCommand() {}
  virtual bool IsReleaseCommand() const = 0;
  // Whether it is done; if not it is called again.
  virtual bool Execute(const rstl::optional_object< float >& seconds) = 0;
};

class CGraphicsLoadProxy {
public:
  static bool IsLoadQueueFull();
  static void AddCommandToLoadQueue(rstl::single_ptr< IGraphicsLoadQueueCommand >&& command);
};

// How far the loading of one of the graphics' resources is, for both threads. The names of the values are guesses, and
// those of the functions' results.
class CGraphicsLoadContext {
public:
  enum EStatus {
    kS_Start,
    kS_Read,
    kS_Unknown2,
    kS_Unknown3,
    kS_Reading,
    kS_Unknown5,
    kS_Unknown6,
    kS_Processing,
    kS_Finished,
    kS_Releasing,
    kS_Released,
    kS_Failed,
  };
  enum EResult { kR_NotDone, kR_Done, kR_Failed };

  CGraphicsLoadContext();
  virtual ~CGraphicsLoadContext() = 0;
  virtual EResult FinishResource_GraphicsThread(const rstl::optional_object< float >& seconds) = 0;
  virtual EResult DestroyObject_GraphicsThread(IObj* object, const rstl::optional_object< float >& seconds) = 0;
  virtual EResult DestroyObject_AnyThread(IObj* object) = 0;

  void SetStatus(EStatus status);
  inline EStatus GetStatus() const { return EStatus(__atomic_load_n(&mStatus, __ATOMIC_ACQUIRE)); }

private:
  int mStatus;
};
CHECK_SIZEOF(CGraphicsLoadContext, 0x10);

inline CGraphicsLoadContext::~CGraphicsLoadContext() {}

class CGraphicsLoadQueueCommand_FinishResource : public IGraphicsLoadQueueCommand {
public:
  CGraphicsLoadQueueCommand_FinishResource(const rstl::ncrc_ptr< CGraphicsLoadContext >& context);
  ~CGraphicsLoadQueueCommand_FinishResource() override;
  bool IsReleaseCommand() const override;
  bool Execute(const rstl::optional_object< float >& seconds) override;

private:
  rstl::ncrc_ptr< CGraphicsLoadContext > mContext;
};
CHECK_SIZEOF(CGraphicsLoadQueueCommand_FinishResource, 0x18);

class CGraphicsLoadQueueCommand_ReleaseResource : public IGraphicsLoadQueueCommand {
public:
  CGraphicsLoadQueueCommand_ReleaseResource(const rstl::ncrc_ptr< CGraphicsLoadContext >& context, IObj* object);
  ~CGraphicsLoadQueueCommand_ReleaseResource() override;
  bool IsReleaseCommand() const override;
  bool Execute(const rstl::optional_object< float >& seconds) override;

private:
  rstl::ncrc_ptr< CGraphicsLoadContext > mContext;
  IObj* mObject;
};
CHECK_SIZEOF(CGraphicsLoadQueueCommand_ReleaseResource, 0x20);

// A part of a resource's file. The names of the fields are guesses.
struct SGraphicsLoadBuffer {
  SGraphicsLoadBuffer();

  uchar* mData; // where it is unpacked to
  uint mSize;
  uint mSourceOffset;
  uint mSourceSize;
};
CHECK_SIZEOF(SGraphicsLoadBuffer, 0x18);

bool should_transfer_load_memory_ownership();
