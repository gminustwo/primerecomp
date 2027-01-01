#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/CHandleIndexer.hpp"
#include "Kyoto/Graphics/CContextSceneNode.hpp"
#include "Kyoto/Graphics/CContextSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CDecalContextSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/CDecalMaterialOverride.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/pair.hpp"
#include "rstl/vector.hpp"
#include "types.h"

struct SCollisionDecalDesc;

// How a mark looks from now on. The names of the fields are guesses.
class CCollisionDecalTransferInfo {
public:
  CCollisionDecalTransferInfo(rstl::ncrc_ptr< CDecalMaterialOverride >&& override1,
                              rstl::ncrc_ptr< CDecalMaterialOverride >&& override2, uint flags);

  uint mFlags;
  rstl::ncrc_ptr< CDecalMaterialOverride > mOverride1; // of both layers
  rstl::ncrc_ptr< CDecalMaterialOverride > mOverride2;
};
CHECK_SIZEOF(CCollisionDecalTransferInfo, 0x28);

// What changed about the marks since the renderer took it the last time. The names of the inline functions and the field
// are guesses.
class CCollisionDecalTransferData {
public:
  typedef rstl::pair< uint, CCollisionDecalTransferInfo > TItem;

  void TransferTo(CCollisionDecalTransferData& other);

  inline void Add(uint decal, const CCollisionDecalTransferInfo& info) {
    const ulong count = ulong(long(mItems.size() + 1));
    if (count > ulong(long(mItems.capacity()))) {
      ulong capacity = ulong(long(mItems.capacity() == 0 ? 1 : mItems.capacity() * 2));
      while (capacity < count) {
        capacity *= 2;
      }
      mItems.reserve(capacity);
    }
    mItems.push_back(TItem(decal, info));
  }
  inline void Remove(uint decal) {
    for (rstl::vector< TItem >::iterator it = mItems.begin(); it != mItems.end();) {
      if (it->first == decal) {
        it = mItems.erase(it);
      } else {
        ++it;
      }
    }
  }

  inline rstl::vector< TItem >& Items() { return mItems; }

private:
  rstl::vector< TItem > mItems;
};
CHECK_SIZEOF(CCollisionDecalTransferData, 0x10);

// What both sides of the node share.
class CCollisionDecalContextSceneNodeData : public CContextSceneNodeData {
public:
  CCollisionDecalContextSceneNodeData();
  ~CCollisionDecalContextSceneNodeData() override;

  CCollisionDecalTransferData mTransferData;
  float mRenderTime; // what the marks cost the renderer (guess)
};
CHECK_SIZEOF(CCollisionDecalContextSceneNodeData, 0x28);

// The marks of shots on walls, all in one node. The names of the fields are guesses.
class CDecalContextSceneNodeMPTProxy : public CContextSceneNodeProxy {
public:
  static CDecalContextSceneNodeMPTProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene, bool active, ushort list,
                                               const CDecalContextSceneNodeCreateData& createData);
  CDecalContextSceneNodeMPTProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                 const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                 const rstl::ncrc_ptr< CCollisionDecalContextSceneNodeData >& data, bool active,
                                 ushort list);
  ~CDecalContextSceneNodeMPTProxy() override;
  void PushTransferData() override;

  uint AddCollisionDecal(const SCollisionDecalDesc& desc);
  void RemoveCollisionDecal(uint decal);
  void SetCollisionDecalData(uint decal, const CCollisionDecalTransferInfo& info);
  inline float GetRenderTime() const { return mRenderTime; } // the name is a guess

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

private:
  CHandleIndexer x68_;
  CHandleIndexer mDecals;
  CCollisionDecalTransferData mTransferData;
  float mRenderTime;
};
CHECK_SIZEOF(CDecalContextSceneNodeMPTProxy, 0xb0);
