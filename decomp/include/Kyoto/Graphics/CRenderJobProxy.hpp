#pragma once

#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CRenderJobMsg;
class CRenderManager;
class CScene;
class CSceneProxy;

// Something the graphics thread does when the game tells it to.
class IRenderJob {
public:
  virtual ~IRenderJob();
  virtual void Execute(CRenderManager& manager, CScene* scene) = 0;
  virtual void HandleMsg(CRenderManager& manager, const CRenderJobMsg& msg) = 0;
};

// Makes a job on the graphics thread.
class IRenderJobBuilder {
public:
  virtual ~IRenderJobBuilder();
  virtual rstl::ncrc_ptr< IRenderJob > Build() const = 0;
};

template < typename T >
class CTemplatedRenderJobBuilder : public IRenderJobBuilder {
public:
  ~CTemplatedRenderJobBuilder() override {}
  rstl::ncrc_ptr< IRenderJob > Build() const override { return rstl::make_ncrc_ptr< T >(); }
};

// What the game's side has of a job.
class IRenderJobHandle {
public:
  virtual ~IRenderJobHandle() = 0;
};
CHECK_SIZEOF(IRenderJobHandle, 0x8);

class CRenderJobHandle : public IRenderJobHandle {
public:
  // The names are guesses.
  inline CRenderJobHandle() : mIndex(-1) {}
  inline int GetIndex() const { return mIndex; }
  inline void SetIndex(int index) { mIndex = index; }

private:
  int mIndex; // the job's place in the CRenderManager
};
CHECK_SIZEOF(CRenderJobHandle, 0x10);

// The game's end of a job.
class CRenderJobProxy {
public:
  CRenderJobProxy(const rstl::ncrc_ptr< IRenderJobBuilder >& builder);
  ~CRenderJobProxy();

  void Execute(const rstl::ncrc_ptr< CSceneProxy >& scene) const;
  void SendMsg(const CRenderJobMsg& msg) const;

private:
  rstl::ncrc_ptr< IRenderJobHandle > mHandle; // the name is a guess
};
CHECK_SIZEOF(CRenderJobProxy, 0x10);
