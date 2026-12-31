#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Alloc/IAllocator.hpp"
#include "Kyoto/CHandleIndexer.hpp"
#include "Kyoto/Graphics/CContextSceneNode.hpp"
#include "Kyoto/Graphics/CContextSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CDecalContextSceneNodeCreateData.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/pair.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

struct SDecalDesc;

class CDecalTransformInfo {
public:
  CDecalTransformInfo(const CTransform4f& xf, const CVector3f& halfSize);

  CTransform4f mTransform;
  CVector3f mHalfSize;
};
CHECK_SIZEOF(CDecalTransformInfo, 0x3c);

// What changed about the marks since the renderer took it the last time. The names of the fields are guesses.
class CDecalTransferData {
public:
  typedef rstl::tracked_allocator< IAllocator::ECategory(7), IAllocator::EHint(0), 8 > TAllocator;

  CDecalTransferData();

  void Reserve(ulong count); // of each kind
  void TransferTo(CDecalTransferData& other);

  rstl::vector< rstl::pair< uint, bool >, TAllocator > mActivations;
  rstl::vector< rstl::pair< uint, CColor4f >, TAllocator > mColors;
  rstl::vector< rstl::pair< uint, CDecalTransformInfo >, TAllocator > mTransforms;
};
CHECK_SIZEOF(CDecalTransferData, 0x30);

// What both sides of the node share.
class CDecalContextSceneNodeData : public CContextSceneNodeData {
public:
  CDecalContextSceneNodeData();
  ~CDecalContextSceneNodeData() override;

  CDecalTransferData mTransferData;
};
CHECK_SIZEOF(CDecalContextSceneNodeData, 0x40);

// Marks on what is around them, all in one node. The names of the fields are guesses.
class CDecalContextSceneNodeProxy : public CContextSceneNodeProxy {
public:
  static CDecalContextSceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene, bool active, ushort list,
                                            const CDecalContextSceneNodeCreateData& createData);
  CDecalContextSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                              const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                              const rstl::ncrc_ptr< CDecalContextSceneNodeData >& data, bool active, ushort list);
  ~CDecalContextSceneNodeProxy() override;
  void PushTransferData() override;

  uint AddDecal(const SDecalDesc& decal); // -1 when there is no room
  void RemoveDecal(uint decal);
  void SetDecalAlbedo(uint decal, const CColor4f& color);
  void SetDecalTransform(uint decal, const CTransform4f& xf, const CVector3f& halfSize);
  void SetDecalActivation(uint decal, bool active);

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

private:
  CHandleIndexer mDecals;
  CDecalTransferData mTransferData;
  int mDecalCount;
};
CHECK_SIZEOF(CDecalContextSceneNodeProxy, 0xb8);
