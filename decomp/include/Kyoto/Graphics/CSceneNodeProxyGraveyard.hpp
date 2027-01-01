#pragma once

#include "Kyoto/Alloc/NPool.hpp"
#include "Kyoto/Alloc/TPooledThreadAllocator.hpp"
#include "Kyoto/Threads/CJob.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/shared_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CSceneNodeProxy;

namespace NSceneNodeProxy {

// The scene's side of a node's end is quick, taking the game's side apart is not: that waits here. Several threads can
// add to it and empty it at the same time. The names of the fields are guesses.
class CSceneNodeProxyGraveyardNew {
public:
  CSceneNodeProxyGraveyardNew();
  ~CSceneNodeProxyGraveyardNew();

  int GetCount() const;
  void AddProxy(CSceneNodeProxy* proxy);
  void ProcessGraveyard(const rstl::optional_object< float >& timeLimit); // in seconds; without one, all of them

private:
  static const int kBins = 4;

  NPool::SLockSet< kBins > mBins;
  rstl::vector< CSceneNodeProxy*, rstl_pool::TPooledThreadAllocator< IAllocator::ECategory(6) > > mProxies[kBins];
};
CHECK_SIZEOF(CSceneNodeProxyGraveyardNew, 0x60);

// The one that everybody shares, for as long as somebody needs it.
class CSceneNodeProxyGraveyard {
public:
  CSceneNodeProxyGraveyard();
  ~CSceneNodeProxyGraveyard();

  static void ProcessGraveyard(const rstl::optional_object< float >& timeLimit);
  static void AddRef();
  static void DecRef();
  static CSceneNodeProxyGraveyard* Instance();
  static void AddProxyNodeToGraveyard(CSceneNodeProxy* proxy);
  static void QueueGraveyardProcessingJob();

private:
  int mRefCount;
  rstl::single_ptr< CSceneNodeProxyGraveyardNew > mProxies;
  rstl::strong_ptr< NJobSystem::CJob > mJob;
};
CHECK_SIZEOF(CSceneNodeProxyGraveyard, 0x20);

} // namespace NSceneNodeProxy
