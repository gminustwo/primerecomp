#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Alloc/TPooledThreadAllocator.hpp"
#include "rstl/intrusive_list_hook.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CSceneNodeMsg;
class CSceneProxy;
class ISceneNodeHandle;

namespace rstl {
template < typename T >
class auto_ptr;
} // namespace rstl

class ISceneNodeBuilder;

// Something in a scene, seen from outside.
class CSceneNodeProxy {
public:
  typedef rstl::intrusive_list_hook< CSceneNodeProxy, 0, true > TSceneHook; // the name is a guess, like the hooks'
  typedef rstl::intrusive_list_hook< CSceneNodeProxy, 1, true > TSyncHook;  // like the other

  CSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                  const rstl::auto_ptr< ISceneNodeBuilder >& builder, bool active);
  virtual ~CSceneNodeProxy();
  virtual void PushTransferData() = 0;

  void SetActive(bool active);
  inline bool IsActive() const { return mActive; }
  inline const rstl::ncrc_ptr< CSceneProxy >& GetScene() const { return mScene; } // the name is a guess
  inline bool IsSceneActive() const { return mSceneActive; } // the name is a guess
  inline const rstl::rc_ptr< ISceneNodeHandle >& GetNode() const { return mNode; } // the name is a guess
  inline const rstl::ncrc_ptr< ISceneNodeHandle >& GetHandle() const { return mNode; } // the name is a guess
  void OnDelete();
  void SendMsg(const CSceneNodeMsg& msg);
  void __SetSceneActive(bool active);
  void __SyncToTransferBin();
  uchar GetSceneGroupId() const;

  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

  TSceneHook mSceneHook;
  TSyncHook mSyncHook; // the outermost scene's

private:
  friend class CSceneProxy;

  rstl::ncrc_ptr< CSceneProxy > mScene;
  rstl::ncrc_ptr< ISceneNodeHandle > mNode;
  bool mSceneActive : 1;
  bool mActive : 1;
  bool mInSyncList : 1; // the name is a guess
};
CHECK_SIZEOF(CSceneNodeProxy, 0x50);

namespace NSceneNodeProxy {
// Deletes it once it isn't drawn any more.
void move_scene_node_proxy_to_graveyard(CSceneNodeProxy* proxy);

// For a single_ptr.
struct graveyard_traits {
  inline void delete_ptr(CSceneNodeProxy* proxy) const { move_scene_node_proxy_to_graveyard(proxy); }
};

// For an ncrc_ptr. The names are guesses, and the category has none yet.
template < typename T >
using graveyard_control_block = rstl::rc_ptr_private::rc_ptr_custom_delete_control_block<
    T, rstl_pool::TPooledThreadAllocator< IAllocator::ECategory(6) >, void (*)(CSceneNodeProxy*),
    &move_scene_node_proxy_to_graveyard >;

template < typename T >
inline rstl::ncrc_ptr< T > make_scene_node_proxy_ptr(T* proxy) {
  if (proxy == nullptr) {
    return rstl::ncrc_ptr< T >();
  }
  rstl_pool::TPooledThreadAllocator< IAllocator::ECategory(6) > alloc;
  graveyard_control_block< T >* block;
  alloc.allocate(block, 1);
  ::new (static_cast< void* >(block)) graveyard_control_block< T >(1, rstl::move(alloc), proxy);
  return rstl::ncrc_ptr< T >(proxy, block);
}
} // namespace NSceneNodeProxy
