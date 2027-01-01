#pragma once

#include "Kyoto/Alloc/TPooledThreadAllocator.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class ISceneNodeHandle;

// A set of nodes that is handed from the game's side to the graphics thread's when it has changed. The names of the
// fields are guesses.
class CSceneNodeHandleCollection {
public:
  typedef rstl_pool::TPooledThreadAllocator< IAllocator::ECategory(6) > TAllocator;
  typedef rstl::vector< rstl::rc_ptr< ISceneNodeHandle >, TAllocator > THandles;

  CSceneNodeHandleCollection();
  ~CSceneNodeHandleCollection();

  bool HasNodeHandle(const rstl::rc_ptr< ISceneNodeHandle >& node) const;
  void AddNodeHandle(const rstl::rc_ptr< ISceneNodeHandle >& node);
  void RemoveNodeHandle(const rstl::rc_ptr< ISceneNodeHandle >& node);
  void UpdateFrom(const CSceneNodeHandleCollection& other);
  void Clear();

  inline const THandles& GetHandles() const { return mHandles; }
  inline int GetRevision() const { return mRevision; } // the name is a guess

private:
  int mRevision;
  THandles mHandles;
};
CHECK_SIZEOF(CSceneNodeHandleCollection, 0x18);
