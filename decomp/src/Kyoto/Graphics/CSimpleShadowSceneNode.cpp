#include "Kyoto/Graphics/CSimpleShadowSceneNode.hpp"

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CGraphicsStreamBuilder.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CSceneRenderBins.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/CSceneRenderSort.hpp"
#include "Kyoto/Graphics/CScopedGraphicsDepthBias.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Materials/CMaterialScalarData.hpp"
#include "Kyoto/Materials/CMaterialTextureTokenData.hpp"
#include "Kyoto/Materials/CSimpleShadowMaterialData.hpp"
#include "Kyoto/Materials/NMaterialSimpleShadow.hpp"
#include "rstl/optional_object.hpp"

namespace {
// The names are guesses.
inline TCachedToken< CGraphicsTextureToken > GetTexture(const CSimpleShadowSceneNodeCreateData& createData) {
  return TCachedToken< CGraphicsTextureToken >(createData.mStore->GetObj(
      CObjectTag('TXTR', createData.mTexture, createData.mRequester, nullptr)));
}

inline rstl::single_ptr< CMaterialInstanceData >
BuildMaterial(const CSimpleShadowSceneNodeCreateData& createData) {
  return NMaterialSimpleShadow::build_simple_shadow_instance(
      rstl::single_ptr< CMaterialTextureTokenData >(NEW CMaterialTextureTokenData(
          NMaterialSimpleShadow::get_simple_shadow_texture_data_id(), GetTexture(createData),
          STextureUsageInfo(0, ETextureFilter(1), ETextureWrap(0), ETextureWrap(0), ETextureWrap(0),
                            ETextureBorder(-1)))),
      rstl::single_ptr< CMaterialScalarData >(
          NEW CMaterialScalarData(NMaterialSimpleShadow::get_simple_shadow_opacity_data_id(), 1.f)),
      rstl::single_ptr< CSimpleShadowMaterialData >(
          NEW CSimpleShadowMaterialData(NMaterialSimpleShadow::get_simple_shadow_bounds_data_id())));
}

inline CMeshRenderable BuildRenderable(const rstl::auto_ptr< CMaterialInstanceData >& material) {
  const auto quad = CGraphicsStreamBuilder::BuildUniformTexturedQuad(EBufferType(0), 0.f,
                                                                     CGraphicsStreamBuilder::kQO_Front);
  return CMeshRenderable(CTransform4f::skIdentity, TDrawFlags(), quad.first, quad.second,
                         CAABox(CVector3f(-1.f, -1.f, 0.f), CVector3f(1.f, 1.f, 0.f)), material, kPrim_TriangleStrip, 0,
                         quad.second->GetIndexCount());
}
} // namespace

CSimpleShadowSceneNode::CSimpleShadowSceneNode(TNodeId id, const CSimpleShadowSceneNodeCreateData& createData,
                                               const rstl::ncrc_ptr< CSimpleShadowSceneNodeData >& data)
: CRenderSceneNode(id, createData, data)
, mMaterial(BuildMaterial(createData).release())
, mTexture(static_cast< CMaterialTextureTokenData* >(
      mMaterial->TextureData(NMaterialSimpleShadow::get_simple_shadow_texture_data_id())))
, mOpacity(mMaterial->Scalar(NMaterialSimpleShadow::get_simple_shadow_opacity_data_id()))
, mClipBounds(static_cast< CSimpleShadowMaterialData* >(
      mMaterial->ComplexData(NMaterialSimpleShadow::get_simple_shadow_bounds_data_id())))
, mRenderable(BuildRenderable(mMaterial))
, mDepthBias(createData.mDepthBias) {
  mRenderable.State().SetDepthMode(SDepthModeState(kDTE_Enabled, ECompareFunction(4), kDWE_Disabled));
  mRenderable.State().SetBlendMode(SBlendModeState(EBlendMode(2)));
}

CSimpleShadowSceneNode::~CSimpleShadowSceneNode() {}

void CSimpleShadowSceneNode::PullTransferData(CScene& scene) {
  CRenderSceneNode::PullTransferData(scene);
  if (mActive) {
    const CSimpleShadowSceneNodeData& data = static_cast< const CSimpleShadowSceneNodeData& >(*mData);
    *mOpacity = data.mOpacity;
    mClipBounds->SetVertexClipBounds(data.mVertexClipBounds);
    mClipBounds->SetTexcoordClipBounds(data.mTexcoordClipBounds);
    mRenderable.SetTransform(data.mTransform);
  }
}

void CSimpleShadowSceneNode::PreRenderForContextConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                                           const CSceneRenderContext& renderContext,
                                                           CSceneRenderBins& bins) {
  CRenderSceneNode::PreRenderForContextConcurrent(scene, context, renderContext, bins);
  x31_2_ = CheckNodePassesQuery(*renderContext.mQuery, mRenderable);
  if (x31_2_) {
    bins.Sort(kSRS_Sorted).AddSortEntry(SSceneRenderSortEntry(this, 0, 5.f, mRenderable.GetBounds()));
  }
}

void CSimpleShadowSceneNode::RenderDepthSortedEntry(const CScene& scene, CGraphicsDeviceContext& context,
                                                    CSceneRenderContext& renderContext,
                                                    const SSceneRenderSortEntry& entry) const {
  rstl::optional_object< CScopedGraphicsDepthBias > depthBias;
  if (mDepthBias != 0.f) {
    depthBias.emplace(context, GetBounds(), mDepthBias);
  }
  CRenderSceneNode::RenderDepthSortedEntry(scene, context, renderContext, entry);
  mRenderable.RenderUnsorted(context, renderContext, nullptr);
}

const CTransform4f& CSimpleShadowSceneNode::GetTransform() const { return mRenderable.GetTransform(); }

const CAABox& CSimpleShadowSceneNode::GetBounds() const { return CAABox::skInvertedBox; }

const CMaterialTextureTokenData* CSimpleShadowSceneNode::GetTextureData() const { return mTexture; }
