#pragma once

#include "Kyoto/Graphics/CFogShapeSceneNodeProxy.hpp"
#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

namespace NFogShape {
enum EMode : int { kM_Height, kM_Depth }; // the names of the values are guesses
} // namespace NFogShape

// The names of the fields are guesses.
class CFogShapeSceneNodeData : public CRenderSceneNodeData {
public:
  CFogShapeSceneNodeData();

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }

  CVector2f mHeightRange;
};
CHECK_SIZEOF(CFogShapeSceneNodeData, 0x48);

// Fog over the whole picture, colored by the height or by the distance.
class CFogShapeSceneNode final : public CRenderSceneNode {
public:
  CFogShapeSceneNode(CScene& scene, TNodeId id, const CFogShapeSceneNodeCreateData& createData,
                     const rstl::ncrc_ptr< CFogShapeSceneNodeData >& data);
  ~CFogShapeSceneNode() override;
  void PullTransferData(CScene& scene) override;
  void PreRenderForContextConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                     const CSceneRenderContext& renderContext, CSceneRenderBins& bins) override;
  void RenderDepthSortedEntry(const CScene& scene, CGraphicsDeviceContext& context,
                              CSceneRenderContext& renderContext, const SSceneRenderSortEntry& entry) const override;
  const CAABox& GetBounds() const override;
  const CTransform4f& GetTransform() const override;

private:
  CVector4f BuildColorRampTransform(const CTransform4f& camera) const;

  NFogShape::EMode mMode;
  rstl::single_ptr< CMaterialInstanceData > mMaterial;
  rstl::single_ptr< CMaterialInstanceData > mDepthFxMaterial;
  rstl::single_ptr< CMaterialInstanceData > mAdditiveDepthFxMaterial;
  CVector2f mHeightRange; // bottom and top
};
CHECK_SIZEOF(CFogShapeSceneNode, 0x58);
