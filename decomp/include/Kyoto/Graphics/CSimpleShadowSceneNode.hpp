#pragma once

#include "Kyoto/Graphics/CMeshRenderable.hpp"
#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "Kyoto/Graphics/CSimpleShadowSceneNodeProxy.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "rstl/auto_ptr.hpp"
#include "types.h"

class CMaterialTextureTokenData;
class CSimpleShadowMaterialData;

// What the game's side leaves for the shadow. The names of the fields are guesses.
class CSimpleShadowSceneNodeData : public CRenderSceneNodeData {
public:
  CSimpleShadowSceneNodeData();

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }

  float mOpacity;
  CVector4f mVertexClipBounds;
  CVector4f mTexcoordClipBounds;
};
CHECK_SIZEOF(CSimpleShadowSceneNodeData, 0x68);

// The names of the fields are guesses.
class CSimpleShadowSceneNode : public CRenderSceneNode {
public:
  CSimpleShadowSceneNode(TNodeId id, const CSimpleShadowSceneNodeCreateData& createData,
                         const rstl::ncrc_ptr< CSimpleShadowSceneNodeData >& data);
  ~CSimpleShadowSceneNode() override;
  void PullTransferData(CScene& scene) override;
  void PreRenderForContextConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                     const CSceneRenderContext& renderContext, CSceneRenderBins& bins) override;
  void RenderDepthSortedEntry(const CScene& scene, CGraphicsDeviceContext& context,
                              CSceneRenderContext& renderContext, const SSceneRenderSortEntry& entry) const override;
  const CAABox& GetBounds() const override;
  const CTransform4f& GetTransform() const override;

  const CMaterialTextureTokenData* GetTextureData() const;

private:
  rstl::auto_ptr< CMaterialInstanceData > mMaterial;
  // The three are the material's.
  CMaterialTextureTokenData* mTexture;
  float* mOpacity;
  CSimpleShadowMaterialData* mClipBounds;
  CMeshRenderable mRenderable;
  float mDepthBias;
};
CHECK_SIZEOF(CSimpleShadowSceneNode, 0x218);
