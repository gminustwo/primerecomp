#include "Kyoto/Graphics/CStreamedGeometrySceneNode.hpp"

#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsState.hpp"
#include "Kyoto/Graphics/CGraphicsUtil.hpp"
#include "Kyoto/Graphics/CSceneRenderBins.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/CSceneRenderQuery.hpp"
#include "Kyoto/Graphics/CSceneRenderSort.hpp"
#include "Kyoto/Graphics/SProjectionState.hpp"
#include "Kyoto/Graphics/STextureUsageInfo.hpp"
#include "Kyoto/Materials/CMaterialExec.hpp"
#include "Kyoto/Materials/CMaterialInstance.hpp"
#include "Kyoto/Materials/CMaterialTextureRawData.hpp"
#include "Kyoto/Materials/CMaterialTextureTokenData.hpp"
#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp"
#include "Kyoto/Materials/NMaterialSimpleColor.hpp"
#include "Kyoto/Materials/NMaterialSimpleTexture.hpp"
#include "Kyoto/Materials/TMaterialInstanceData_TypedSingle.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "rstl/optional_object.hpp"

// Until a request says which. The name is a guess.
static const CColor4f skPink(1.f, 0.58f, 1.f, 1.f);

CStreamedGeometrySceneNode::CStreamedGeometrySceneNode(TNodeId id,
                                                       const CStreamedGeometrySceneNodeCreateData& createData,
                                                       const rstl::ncrc_ptr< CStreamedGeometrySceneNodeData >& data)
: CRenderSceneNode(id, createData, data)
, mSorted(true)
, mVertexBufferReady(false)
, mBounds(CVector3f(1e12f, 1e12f, 1e12f), CVector3f(-1e12f, -1e12f, -1e12f))
, mVertexBufferSize(0)
, mVertexColorMaterial(NMaterialSimpleColor::build_vertex_color_sample_instance())
, mTextureMaterial(NMaterialSimpleTexture::build_texture_sample_mod_color_instance(
      rstl::ncrc_ptr< CGraphicsTextureToken >(), skPink))
, mUntransformedTextureMaterial(NMaterialSimpleTexture::build_texture_sample_mod_color_untransformed_instance(
      rstl::ncrc_ptr< CGraphicsTextureToken >(), skPink)) {
  CGraphicsVertexComponentCollector components(3);
  components.Add(kVC_Position, kVDF_Float3);
  components.Add(kVC_TexCoord0, kVDF_Float2);
  components.Add(kVC_Color0, kVDF_Float4);
  components.Finalize();
  mVertexBuffer = CGraphicsUtil::BuildEmptyVertexBuffer(components.Components());
}

CStreamedGeometrySceneNode::~CStreamedGeometrySceneNode() {}

void CStreamedGeometrySceneNode::PullTransferData(CScene& scene) {
  CRenderSceneNode::PullTransferData(scene);
  mVertices.clear();
  mDrawRequests.clear();
  CStreamedGeometrySceneNodeData& data = static_cast< CStreamedGeometrySceneNodeData& >(*mData);
  if (data.mActive) {
    mVertices.swap(data.mVertices);
    mDrawRequests.swap(data.mDrawRequests);
    mSorted = data.mSorted;
    mBounds = data.mBounds;
  }
  mVertexBufferReady = false;
}

void CStreamedGeometrySceneNode::PreRenderForScene(CScene& scene) { CRenderSceneNode::PreRenderForScene(scene); }

void CStreamedGeometrySceneNode::ProcessRenderQuery(const CSceneRenderQuery& query, CSceneRenderQueryResult& result) {
  if (mActive && CheckNodePassesQuery(query, TDrawFlags(), GetBounds())) {
    result.Add(this);
  }
}

void CStreamedGeometrySceneNode::PreRenderForContextConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                                               const CSceneRenderContext& renderContext,
                                                               CSceneRenderBins& bins) {
  CRenderSceneNode::PreRenderForContextConcurrent(scene, context, renderContext, bins);
  if (!mDrawRequests.empty() && CheckNodePassesQuery(*renderContext.mQuery, mBounds)) {
    bins.Sort(mSorted ? kSRS_Sorted : kSRS_UnsortedConcurrent).AddSortEntry(SSceneRenderSortEntry(this, mBounds));
  }
}

void CStreamedGeometrySceneNode::RenderUnsortedEntryConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                                               const CSceneRenderContext& renderContext,
                                                               const SSceneRenderSortEntry& entry) const {
  Render(context);
}

void CStreamedGeometrySceneNode::Render(CGraphicsDeviceContext& context) const {
  if (mVertices.empty()) {
    return;
  }
  RebuildVertexBuffer(context);
  for (const SStreamedGeometryDrawRequest& request : mDrawRequests) {
    if (request.mRequestedBy != 1) {
      HandleDrawRequest(context, request, rstl::ncrc_ptr< CGraphicsTextureToken >(), nullptr);
    }
  }
}

void CStreamedGeometrySceneNode::RenderDepthSortedEntry(const CScene& scene, CGraphicsDeviceContext& context,
                                                        CSceneRenderContext& renderContext,
                                                        const SSceneRenderSortEntry& entry) const {
  Render(context);
}

const CAABox& CStreamedGeometrySceneNode::GetBounds() const { return mBounds; }

const CTransform4f& CStreamedGeometrySceneNode::GetTransform() const { return CTransform4f::skIdentity; }

void CStreamedGeometrySceneNode::RebuildVertexBuffer(CGraphicsDeviceContext& context) const {
  if (mVertexBufferReady || mVertices.empty()) {
    return;
  }
  const SStreamedGeometryVertex* const vertices = mVertices.data();
  CGraphicsUtil::ExpandVertexBufferIfRequired(*mVertexBuffer, 0, mVertexBufferSize,
                                              uint(mVertices.size() * sizeof(SStreamedGeometryVertex)));
  const CScopedGraphicsVertexBufferLocker lock(context, *mVertexBuffer, 0,
                                               CGraphicsVertexBufferToken::kLT_WriteDiscard);
  if (void* const out = lock.GetData()) {
    __builtin_memcpy(out, vertices, mVertices.size() * sizeof(SStreamedGeometryVertex));
  }
  mVertexBufferReady = true;
}

void CStreamedGeometrySceneNode::HandleDrawRequest(CGraphicsDeviceContext& context,
                                                   const SStreamedGeometryDrawRequest& request,
                                                   const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                                                   const CMaterialInstance* material) const {
  CGraphicsTransformCache& transforms = context.TransformCache();
  rstl::optional_object< CMatrix4f > oldProjection;
  rstl::optional_object< CTransform4f > oldViewToWorld;
  if (request.mViewProjectionType == SStreamedGeometryDrawRequest::kVPT_Normalized) {
    oldProjection.emplace(transforms.GetViewToClip());
    oldViewToWorld.emplace(transforms.GetRetroViewToWorld());
    transforms.BindRetroViewToWorld(CTransform4f::skIdentity);
    transforms.BindProjectionState(SProjectionState::BuildNormalizedOrthographic());
  }
  transforms.BindModelToWorld(request.mTransform);
  BindDrawRequestState(request, context);

  if (material != nullptr) {
    CMaterialExec::DrawMesh(context, *mVertexBuffer, *material, request.mPrimitive, request.mFirstVertex,
                            request.mVertexCount, EMaterialTechnique(-1));
  } else if (request.mTexture.valid() || texture) {
    CMaterialInstanceData* const textureMaterial =
        request.mViewProjectionType == SStreamedGeometryDrawRequest::kVPT_Normalized
            ? mUntransformedTextureMaterial.get()
            : mTextureMaterial.get();
    const STextureUsageInfo usage(0, request.mTextureFilterMode, request.mTextureWrapMode, request.mTextureWrapMode,
                                  request.mTextureWrapMode, ETextureBorder(-1));
    textureMaterial->BindColorData(NMaterialSimpleTexture::get_color_sample_data_id(), request.mTextureModColor);
    if (texture) {
      const TMaterialInstanceData_TypedSingle< CMaterialTextureRawData > textureData(
          skUnknownMaterialId, TMaterialFlags(), NMaterialSimpleTexture::get_texture_sample_data_id(), texture, usage);
      CMaterialExec::DrawMesh(context, *mVertexBuffer, CMaterialInstance({&textureData, textureMaterial}),
                              request.mPrimitive, request.mFirstVertex, request.mVertexCount, EMaterialTechnique(-1));
    } else {
      const TCachedToken< CGraphicsTextureToken > token(*request.mTexture);
      const TMaterialInstanceData_TypedSingle< CMaterialTextureTokenData > textureData(
          skUnknownMaterialId, TMaterialFlags(), NMaterialSimpleTexture::get_texture_sample_data_id(), token, usage);
      CMaterialExec::DrawMesh(context, *mVertexBuffer, CMaterialInstance({&textureData, textureMaterial}),
                              request.mPrimitive, request.mFirstVertex, request.mVertexCount, EMaterialTechnique(-1));
    }
  } else {
    CMaterialExec::DrawMesh(context, *mVertexBuffer, *mVertexColorMaterial, request.mPrimitive, request.mFirstVertex,
                            request.mVertexCount, EMaterialTechnique(-1));
  }

  if (request.mViewProjectionType == SStreamedGeometryDrawRequest::kVPT_Normalized) {
    transforms.BindProjection(*oldProjection);
    transforms.BindRetroViewToWorld(*oldViewToWorld);
  }
  UnbindDrawRequestState(request, context);
}

void CStreamedGeometrySceneNode::BindDrawRequestState(const SStreamedGeometryDrawRequest& request,
                                                      CGraphicsDeviceContext& context) const {
  CGraphicsState state;
  state.SetDepthMode(request.mDepthMode);
  state.SetBlendMode(request.mBlendMode);
  state.SetCullMode(ECullMode(request.mCullMode));
  if (request.mLineWidth != 1.f) {
    state.SetLineWidth(request.mLineWidth);
  }
  context.BindState(state);
}

// The line's width stays: it is set to the request's again.
void CStreamedGeometrySceneNode::UnbindDrawRequestState(const SStreamedGeometryDrawRequest& request,
                                                        CGraphicsDeviceContext& context) const {
  CGraphicsState state;
  if (request.mCullMode != kCM_Back) {
    state.SetCullMode(kCM_Back);
  }
  if (request.mLineWidth != 1.f) {
    state.SetLineWidth(request.mLineWidth);
  }
  if (!state.SetsNothing()) {
    context.BindState(state);
  }
}
