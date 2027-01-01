#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CMeshRenderable.hpp"
#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "Kyoto/Graphics/CSimpleGeomSceneNodeProxy.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2i.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

// What the game's side leaves for the node, and the node for it. The names of the fields are guesses.
class CSimpleGeomSceneNodeData : public CRenderSceneNodeData {
public:
  CSimpleGeomSceneNodeData();

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }

  bool mColorChanged : 1;
  bool mFrameChanged : 1;
  bool mBoundsChanged : 1;
  CColor4f mColor;
  uint mFrame;
  CAABox mBounds; // before the scene's transform
};
CHECK_SIZEOF(CSimpleGeomSceneNodeData, 0x70);
CHECK_OFFSETOF(CSimpleGeomSceneNodeData, mColor, 0x40);

// A texture, or a part of it, on four corners. The names of the fields are guesses.
class CSimpleGeomSceneNode : public CRenderSceneNode {
public:
  CSimpleGeomSceneNode(TNodeId id, const CSimpleGeomSceneNodeCreateData& createData,
                       const rstl::ncrc_ptr< CSimpleGeomSceneNodeData >& data);
  ~CSimpleGeomSceneNode() override;
  void PullTransferData(CScene& scene) override;
  void PreRenderForContextConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                     const CSceneRenderContext& renderContext, CSceneRenderBins& bins) override;
  void RenderDepthSortedEntry(const CScene& scene, CGraphicsDeviceContext& context,
                              CSceneRenderContext& renderContext, const SSceneRenderSortEntry& entry) const override;
  void RenderZPass(const CScene& scene, CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                   const SSceneRenderSortEntry& entry) const override;
  const CAABox& GetBounds() const override;
  const CTransform4f& GetTransform() const override;
  float GetDepthBias() const override;

protected:
  rstl::optional_object< TCachedToken< CGraphicsTextureToken > > mTexture;
  bool mPixelPerfect; // as large as the texture
  bool mDepthOnly;
  bool mWriteDepth;
  bool mTestDepth;
  bool mMultiply;
  bool mSnapToPixels;
  bool mFlipVertically;
  CVector2i mTextureSize;
  uint mFrame;
  CVector2i mGrid;
  CVector2i mTileSize;
  CSimpleGeomSceneNodeCreateData::TCorners mCorners;
  rstl::auto_ptr< CMaterialInstanceData > mMaterial;
  CMeshRenderable mRenderable;
  CAABox mBounds;
  SRenderDepthBiasOverrideData mDepthBias;
  CTransform4f mScale;
};
CHECK_SIZEOF(CSimpleGeomSceneNode, 0x2b8);
