#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Graphics/CRenderSceneNodeProxy.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGuiOccludedSpriteSceneNodeData;
class CSceneProxy;

class CGuiOccludedSpriteSceneNodeCreateData : public CRenderSceneNodeCreateData {
public:
  CGuiOccludedSpriteSceneNodeCreateData(const CRenderSceneNodeCreateData& data, uint maxInstances);

  uint mMaxInstances; // guess
};
CHECK_SIZEOF(CGuiOccludedSpriteSceneNodeCreateData, 0x10);

namespace NGuiOccludedSprite {
// One point. The names are guesses.
// Which category it is counted in is a guess.
typedef rstl::tracked_allocator< IAllocator::ECategory(7), IAllocator::EHint(0), 8 > TAllocator;

struct SOcclusionInstance {
  SOcclusionInstance(const TUniqueId& id, const CVector3f& position, const CVector2f& size, bool visible);

  TUniqueId mId;
  CVector3f mPosition;
  CVector2f mSize;
  bool mInReach : 1;
  bool mVisible : 1;
};
} // namespace NGuiOccludedSprite

// Asks the graphics chip which of some points can be seen: each is a small square whose pixels it counts.
class CGuiOccludedSpriteSceneNodeProxy : public CRenderSceneNodeProxy {
public:
  static CGuiOccludedSpriteSceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                 const CGuiOccludedSpriteSceneNodeCreateData& data, bool active);
  CGuiOccludedSpriteSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                   const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                   const rstl::ncrc_ptr< CGuiOccludedSpriteSceneNodeData >& data,
                                   const CGuiOccludedSpriteSceneNodeCreateData& createData, bool active);
  ~CGuiOccludedSpriteSceneNodeProxy() override;
  void PushTransferData() override;

  // What the player's own rays have found. The second only adds.
  void UpdateVisible(const TUniqueId& id, bool inReach, bool visible);
  void AddOcclusionInstance(const TUniqueId& id, const CVector3f& position, const CVector2f& size, bool visible);
  bool IsObjectVisible(const TUniqueId& id) const; // and in reach
  bool IsObjectVisibleToRender(const TUniqueId& id) const;

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }

private:
  rstl::vector< NGuiOccludedSprite::SOcclusionInstance, NGuiOccludedSprite::TAllocator > mInstances; // for the next frame
  rstl::vector< NGuiOccludedSprite::SOcclusionInstance, NGuiOccludedSprite::TAllocator > mResults;
};
CHECK_SIZEOF(NGuiOccludedSprite::SOcclusionInstance, 0x1c);
CHECK_SIZEOF(CGuiOccludedSpriteSceneNodeProxy, 0xb8);
