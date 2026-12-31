#include "GuiSys/CGuiFrameSceneNode.hpp"

#include "GuiSys/CGuiFrameRenderCommands.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/Graphics/CCameraSceneNode.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CLightSceneNode.hpp"
#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp" // skUnknownMaterialId
#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Graphics/CRenderModel.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSceneLightCache.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/CScopedDepthRangeResetter.hpp"
#include "Kyoto/Graphics/CScopedDrawState.hpp"
#include "Kyoto/Graphics/CScopedGraphicsDepthBias.hpp"
#include "Kyoto/Graphics/NModelFormat.hpp"
#include "Kyoto/Graphics/NRenderDebugDefaults.hpp"
#include "Kyoto/Graphics/STextureUsageInfo.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Materials/CMaterial.hpp"
#include "Kyoto/Materials/CMaterialColorData.hpp"
#include "Kyoto/Materials/CMaterialExec.hpp"
#include "Kyoto/Materials/CMaterialInstance.hpp"
#include "Kyoto/Materials/CMaterialTextureTokenData.hpp"
#include "Kyoto/Materials/NMaterialSimpleColor.hpp"
#include "Kyoto/Materials/SMaterialDrawInfo.hpp"
#include "Kyoto/Materials/TMaterialInstanceData_TypedSingle.hpp"
#include "MetroidPrime/NCustomRenderMPT.hpp"
#include "rstl/vector.hpp"

namespace {
typedef TMaterialInstanceData_TypedSingle< CMaterialColorData > TColorData;
typedef TMaterialInstanceData_TypedSingle< CMaterialTextureTokenData > TTextureData;

const CColor4f kBlack(0.f, 0.f, 0.f, 1.f);

inline const TCachedToken< CRenderModel > get_model(const CGuiFrameSceneNodeCreateData& data) {
  return data.mStore->GetObj(NModelFormat::build_model_tag(data.mModel, data.mId));
}

inline bool bind_buffers(CGraphicsDeviceContext& context, const CRenderModel& model, const CRenderMesh& mesh) {
  const CGraphicsVertexBufferToken* vertices = model.GetVertexBuffers()[mesh.GetVertexBufferIndex()].get();
  const rstl::ncrc_ptr< CGraphicsIndexBufferToken >& indices = model.GetIndexBuffers()[mesh.GetIndexBufferIndex()];
  return vertices != nullptr && indices.get() != nullptr && context.BindVertexBuffer(*vertices) &&
         context.BindIndexBuffer(*indices);
}

inline ECullMode cull_mode(bool cullFaces) { return cullFaces ? kCM_Back : kCM_None; }
} // namespace

CGuiFrameSceneNode::CGuiFrameSceneNode(TNodeId id, const CGuiFrameSceneNodeCreateData& createData,
                                       const rstl::ncrc_ptr< CGuiFrameSceneNodeData >& data)
: CRenderSceneNode(id, createData.mBase, data)
, mStore(createData.mStore)
, mAreaId(createData.mId)
, mModel(get_model(createData))
, mModelBounds(CAABox::skInvertedBox)
, mBounds(CAABox::skInvertedBox)
, mDepthBias(createData.mDepthBias)
, x11c_(createData.x6c_)
, mIsSetup(false) {
  mModel->Lock();
  TrySetup();
}

CGuiFrameSceneNode::~CGuiFrameSceneNode() {}

void CGuiFrameSceneNode::TrySetup() {
  if (!mModel.valid()) {
    return;
  }
  if (const CRenderModel* model = mModel->TryCache()) {
    if (model->GetMaterialCache().IsReady()) {
      mModelBounds = model->GetBounds();
      mIsSetup = true;
    }
  }
}

void CGuiFrameSceneNode::PullTransferData(CScene& scene) {
  CRenderSceneNode::PullTransferData(scene);
  if (!mIsSetup) {
    TrySetup();
  }
  if (!mActive) {
    return;
  }
  mTransform = mData->mTransform;
  const CAABox bounds = mModelBounds.GetTransformedAABox(GetTransform());
  if (!mBounds.GetMinPoint().IsEqualTo(bounds.GetMinPoint(), 1.1920929e-07f) ||
      !mBounds.GetMaxPoint().IsEqualTo(bounds.GetMaxPoint(), 1.1920929e-07f)) {
    mBounds = bounds;
  }
}

void CGuiFrameSceneNode::RenderUnsortedCustomConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                                        const CSceneRenderContext& renderContext,
                                                        const IRenderSceneNodeCustomData* data) const {
  if (data == nullptr || !mIsSetup) {
    return;
  }
  switch (data->GetId()) {
  case NCustomRender::kGFC_Setup:
    RenderCmdSetup(scene, context, renderContext, static_cast< const NCustomRender::CSetupGuiFrameCommand& >(*data));
    break;
  case NCustomRender::kGFC_Camera:
    RenderCmdCamera(scene, context, renderContext, static_cast< const NCustomRender::CGuiCameraCommand& >(*data));
    break;
  case NCustomRender::kGFC_Mesh:
    RenderCmdUnsortedNormal(scene, context, renderContext,
                            static_cast< const NCustomRender::CNormalMeshRenderCommand& >(*data));
    break;
  case NCustomRender::kGFC_Group:
    RenderCmdGroupNormal(scene, context, renderContext,
                         static_cast< const NCustomRender::CGroupRenderCommand& >(*data));
    break;
  case NCustomRender::kGFC_BatchedGroup:
    RenderCmdGroupBatched(scene, context, renderContext,
                          static_cast< const NCustomRender::CGroupRenderCommand& >(*data));
    break;
  case NCustomRender::kGFC_EnergyBar:
    RenderCmdUnsortedEnergyBar(scene, context, renderContext,
                               static_cast< const NCustomRender::CEnergyBarRenderCommand& >(*data));
    break;
  case NCustomRender::kGFC_SamusHelmet:
    RenderCmdSamusHelmet(scene, context, renderContext,
                         static_cast< const NCustomRender::CSamusHelmetRenderCommand& >(*data));
    break;
  case NCustomRender::kGFC_FaceReflection:
    RenderCmdFaceReflection(scene, context, renderContext,
                            static_cast< const NCustomRender::CFaceReflectionRenderCommand& >(*data));
    break;
  }
}

void CGuiFrameSceneNode::RenderCmdSetup(const CScene& scene, CGraphicsDeviceContext& context,
                                        const CSceneRenderContext& renderContext,
                                        const NCustomRender::CSetupGuiFrameCommand& command) const {
  rstl::optional_object< CScopedGraphicsDepthBias > depthBias;
  if (mDepthBias.x0_.valid() && *mDepthBias.x0_ != 0.f) {
    depthBias.emplace(context, mBounds, *mDepthBias.x0_);
  }
  const CVector2f range(command.x20_, command.x24_);
  context.SetDepthRanges(&range, 1);
}

void CGuiFrameSceneNode::RenderCmdCamera(const CScene& scene, CGraphicsDeviceContext& context,
                                         const CSceneRenderContext& renderContext,
                                         const NCustomRender::CGuiCameraCommand& command) const {
  context.TransformCache().BindProjection(command.mViewProjection);
  context.TransformCache().BindRetroViewToWorld(
      CTransform4f::LookAt(command.mPosition, command.mForward, CVector3f::skUpVector, 1.9073486e-06f));
}

void CGuiFrameSceneNode::RenderCmdUnsortedNormal(const CScene& scene, CGraphicsDeviceContext& context,
                                                 const CSceneRenderContext& renderContext,
                                                 const NCustomRender::CNormalMeshRenderCommand& command) const {
  const CRenderModel* model = GetRenderModel();
  if (model == nullptr) {
    return;
  }
  CGraphicsState state;
  state.SetDepthMode(command.mDepth);
  state.SetBlendMode(command.mBlend);
  context.BindState(state);
  context.TransformCache().BindModelToWorld(command.mTransform);
  const CScopedCullMode cullMode(context, cull_mode(command.mCullFaces));
  const TColorData color(skUnknownMaterialId, TMaterialFlags(), EMaterialDataId(0x20), command.mColor);
  CMaterialInstance instance;
  instance.Append(renderContext.mMaterialInstance);
  instance.Append(&color);
  SMaterialDrawInfo info(renderContext.mTechnique, renderContext.mPass, nullptr, 0, 0);
  model->SetupMaterialAndRenderMesh(context, model->GetMeshes()[uint(command.mMesh)], instance,
                                    renderContext.mFallbackMaterialInstance, renderContext.mFallbackTechnique, info);
}

void CGuiFrameSceneNode::RenderCmdGroupNormal(const CScene& scene, CGraphicsDeviceContext& context,
                                              const CSceneRenderContext& renderContext,
                                              const NCustomRender::CGroupRenderCommand& command) const {
  const CRenderModel* model = GetRenderModel();
  if (model == nullptr) {
    return;
  }
  CGraphicsState state;
  state.SetDepthMode(command.mDepth);
  state.SetBlendMode(command.mBlend);
  context.BindState(state);
  const CScopedCullMode cullMode(context, cull_mode(command.mCullFaces));
  TColorData color(skUnknownMaterialId, TMaterialFlags(), EMaterialDataId(0x20), kBlack);
  for (const NCustomRender::SGuiRenderGroup& group : command.mGroups) {
    color.Data().Color() = group.mColor;
    CMaterialInstance instance;
    instance.Append(renderContext.mMaterialInstance);
    instance.Append(&color);
    SMaterialDrawInfo info(renderContext.mTechnique, renderContext.mPass, nullptr, 0, 0);
    context.TransformCache().BindModelToWorld(group.mTransform);
    for (const uint index : group.mMeshIndexes) {
      const CRenderMesh& mesh = model->GetMeshes()[index];
      if (!bind_buffers(context, *model, mesh)) {
        return;
      }
      const CMaterial* material =
          model->SetupMaterialForRenderMesh(context, mesh, instance, renderContext.mFallbackMaterialInstance,
                                            renderContext.mFallbackTechnique, info);
      if (material != nullptr) {
        context.DrawIndexedPrimitives(kPrim_Triangles, 0, mesh.GetFirstIndex(), mesh.GetIndexCount());
        material->DetachMaterial(context, info);
      }
    }
  }
}

void CGuiFrameSceneNode::RenderCmdGroupBatched(const CScene& scene, CGraphicsDeviceContext& context,
                                               const CSceneRenderContext& renderContext,
                                               const NCustomRender::CGroupRenderCommand& command) const {
  const CRenderModel* model = GetRenderModel();
  if (model == nullptr) {
    return;
  }
  const NCustomRender::SGuiRenderGroup& first = command.mGroups[0];
  const CRenderMesh& firstMesh = model->GetMeshes()[first.mMeshIndexes[0]];
  CGraphicsState state;
  state.SetDepthMode(command.mDepth);
  state.SetBlendMode(command.mBlend);
  context.BindState(state);
  context.TransformCache().BindModelToWorld(first.mTransform);
  const CScopedCullMode cullMode(context, cull_mode(command.mCullFaces));
  const TColorData color(skUnknownMaterialId, TMaterialFlags(), EMaterialDataId(0x20), first.mColor);
  CMaterialInstance instance;
  instance.Append(renderContext.mMaterialInstance);
  instance.Append(&color);
  SMaterialDrawInfo info(renderContext.mTechnique, renderContext.mPass, nullptr, 0, 0);
  rstl::vector< SDrawInstancedIndexedIndirectData > draws;
  draws.reserve(command.mNumMeshes);
  for (const NCustomRender::SGuiRenderGroup& group : command.mGroups) {
    for (const uint index : group.mMeshIndexes) {
      const CRenderMesh& mesh = model->GetMeshes()[index];
      const SDrawInstancedIndexedIndirectData draw = {mesh.GetIndexCount(), 1, mesh.GetFirstIndex(), 0, 0};
      draws.push_back(draw);
    }
  }
  const CMaterial* material = model->SetupMaterialForRenderMesh(
      context, firstMesh, instance, renderContext.mFallbackMaterialInstance, renderContext.mFallbackTechnique, info);
  if (material != nullptr && bind_buffers(context, *model, firstMesh)) {
    context.DrawInstancedIndexedPrimitivesMulti(
        kPrim_Triangles, rstl::memory_array< const SDrawInstancedIndexedIndirectData >(draws.data(), draws.size()));
    material->DetachMaterial(context, info);
  }
}

void CGuiFrameSceneNode::RenderCmdUnsortedEnergyBar(const CScene& scene, CGraphicsDeviceContext& context,
                                                    const CSceneRenderContext& renderContext,
                                                    const NCustomRender::CEnergyBarRenderCommand& command) const {
  const CRenderModel* model = GetRenderModel();
  if (model == nullptr) {
    return;
  }
  CGraphicsState state;
  state.SetDepthMode(command.mDepth);
  state.SetBlendMode(command.mBlend);
  context.BindState(state);
  context.TransformCache().BindModelToWorld(command.mTransform);
  const CScopedCullMode cullMode(context, cull_mode(command.mCullFaces));
  TColorData color(skUnknownMaterialId, TMaterialFlags(), EMaterialDataId(0x20), kBlack);
  for (int part = 0; part < 3; ++part) {
    float start = 0.f;
    float end = 1.f;
    switch (part) {
    case 0:
      color.Data().Color() = command.mFilledColor;
      end = command.mFilled;
      break;
    case 1:
      color.Data().Color() = command.mShadowColor;
      start = command.mFilled;
      end = command.mShadow;
      break;
    case 2:
      color.Data().Color() = command.mEmptyColor;
      start = command.mShadow;
      break;
    }
    if (start == end) {
      continue;
    }
    CMaterialInstance instance;
    instance.Append(renderContext.mMaterialInstance);
    instance.Append(&color);
    SMaterialDrawInfo info(renderContext.mTechnique, renderContext.mPass, nullptr, 0, 0);
    const CRenderMesh& mesh = model->GetMeshes()[uint(command.mMesh)];
    if (!(start <= 0.f && end >= 1.f)) {
      // The bar is made of quads, from one end to the other.
      const float quads = float(mesh.GetIndexCount() / 6);
      const CRenderMesh range(ushort(mesh.GetMaterialIndex()), uchar(mesh.GetVertexBufferIndex()),
                              uchar(mesh.GetIndexBufferIndex()),
                              mesh.GetFirstIndex() + uint(__builtin_floorf(start * quads + 0.5f)) * 6,
                              uint(__builtin_floorf((end - start) * quads + 0.5f)) * 6, mesh.GetFlags());
      model->SetupMaterialAndRenderMesh(context, range, instance, renderContext.mFallbackMaterialInstance,
                                        renderContext.mFallbackTechnique, info);
    } else {
      model->SetupMaterialAndRenderMesh(context, mesh, instance, renderContext.mFallbackMaterialInstance,
                                        renderContext.mFallbackTechnique, info);
    }
    if (end >= 1.f) {
      break;
    }
  }
}

void CGuiFrameSceneNode::RenderCmdSamusHelmet(const CScene& scene, CGraphicsDeviceContext& context,
                                              const CSceneRenderContext& renderContext,
                                              const NCustomRender::CSamusHelmetRenderCommand& command) const {
  const CRenderModel* model = GetRenderModel();
  if (model == nullptr) {
    return;
  }
  CGraphicsTransformCache& transforms = context.TransformCache();
  const CMatrix4f previousProjection = transforms.GetViewToClip();
  const CTransform4f previousView = transforms.GetRetroViewToWorld();
  const CGraphicsState previousState = context.GetBoundState();
  const CTransform4f view = CTransform4f::LookAt(command.mPosition, command.mPosition + command.mForward,
                                                 CVector3f::skUpVector, 1.9073486e-06f);
  transforms.BindProjection(CGraphicsMath::BuildProjectionMatrix(command.mProjection));
  transforms.BindRetroViewToWorld(view);
  CGraphicsState state;
  state.SetDepthMode(SDepthModeState(kDM_TestAndWrite));
  state.SetBlendMode(SBlendModeState(kBM_Opaque));
  context.BindState(state);
  const CScopedCullMode cullMode(context, kCM_Back);
  const CScopedDepthRangeResetter depthRange(context, &command.x24_, 1);
  const CRenderMesh& firstMesh = model->GetMeshes()[command.mGroups[0].mMeshIndexes[0]];
  CMaterialInstance instance;
  instance.Append(renderContext.mMaterialInstance);
  if (renderContext.mPass == EMaterialPass(0)) {
    const rstl::single_ptr< CMaterialInstanceData > color =
        NMaterialSimpleColor::build_color_sample_instance(kBlack);
    instance.Append(color.get());
    for (const NCustomRender::SGuiRenderGroup& group : command.mGroups) {
      transforms.BindModelToWorld(group.mTransform);
      for (const uint index : group.mMeshIndexes) {
        const CRenderMesh& mesh = model->GetMeshes()[index];
        CMaterialExec::DrawIndexedMesh(context, model->GetVertexBuffer(mesh), model->GetIndexBuffer(mesh), instance,
                                       kPrim_Triangles, mesh.GetFirstIndex(), mesh.GetIndexCount(),
                                       kMT_None);
      }
    }
  } else {
    // What was bound stays when this can't be drawn.
    if (!bind_buffers(context, *model, firstMesh)) {
      return;
    }
    float width = 1.f;
    if (context.GetBoundFrameBuffer() != nullptr &&
        context.GetBoundFrameBuffer()->GetColorAttachment(0).get() != nullptr) {
      width = float(context.GetBoundFrameBuffer()->GetColorAttachment(0)->GetWidth());
    }
    const TColorData lighting(skUnknownMaterialId, TMaterialFlags(), EMaterialDataId(0x33),
                              CColor4f(NRenderDebugDefaults::skHelmetLightingIntensity, width, 1.f, 1.f));
    instance.Append(&lighting);
    SMaterialDrawInfo info(renderContext.mTechnique, renderContext.mPass, nullptr, 0, 0);
    for (const NCustomRender::SGuiRenderGroup& group : command.mGroups) {
      transforms.BindModelToWorld(group.mTransform);
      for (const uint index : group.mMeshIndexes) {
        const CRenderMesh& mesh = model->GetMeshes()[index];
        const CMaterial* material =
            model->SetupMaterialForRenderMesh(context, mesh, instance, renderContext.mFallbackMaterialInstance,
                                              renderContext.mFallbackTechnique, info);
        if (material != nullptr) {
          context.DrawIndexedPrimitives(kPrim_Triangles, 0, mesh.GetFirstIndex(), mesh.GetIndexCount());
          material->DetachMaterial(context, info);
        }
      }
    }
  }
  transforms.BindProjection(previousProjection);
  transforms.BindRetroViewToWorld(previousView);
  context.BindExplicitState(previousState);
}

void CGuiFrameSceneNode::RenderCmdFaceReflection(const CScene& scene, CGraphicsDeviceContext& context,
                                                 const CSceneRenderContext& renderContext,
                                                 const NCustomRender::CFaceReflectionRenderCommand& command) const {
  const CRenderModel* model = GetRenderModel();
  if (model == nullptr) {
    return;
  }
  // The light that falls on a face in front of the camera.
  const CVector3f face = scene.GetDrawCamera()->GetCameraToWorld() * CVector3f(0.f, 0.f, 1.f);
  CVector3f sum = CVector3f::skZeroVector;
  float brightness = 0.f;
  const CSceneLightCache& cache = scene.GetLightCache();
  const CFrustumPlanes& frustum = scene.GetDrawCamera()->GetFrustum();
  for (const rstl::rc_ptr< CLightSceneNode >& node : cache.GetLightingSet().GetDynamicLights()) {
    const CLight& light = node->GetLight();
    if (node->HasFlag3() && frustum.BoxInFrustumPlanes(light.GetInfluenceBounds())) {
      const float attenuation = light.GetAttnAtPoint(face);
      const CColor4f& color = light.GetColors().mColor;
      sum += CVector3f(attenuation * color.GetRed(), attenuation * color.GetGreen(), attenuation * color.GetBlue());
      brightness += attenuation;
    }
  }
  const CColor4f reflection = CColor4f::FromVector3f(sum, brightness);
  if (reflection.GetAlpha() > 0.f) {
    CGraphicsState state;
    state.SetDepthMode(SDepthModeState(kDM_Test));
    state.SetBlendMode(SBlendModeState(kBM_Additive));
    context.BindState(state);
    context.TransformCache().BindModelToWorld(command.mTransform);
    const CScopedCullMode cullMode(context, kCM_None);
    const TColorData color(skUnknownMaterialId, TMaterialFlags(), EMaterialDataId(0x20),
                           CColor4f(reflection.GetRed(), reflection.GetGreen(), reflection.GetBlue(),
                                    reflection.GetAlpha() * 0.5f));
    CMaterialInstance instance;
    instance.Append(renderContext.mMaterialInstance);
    instance.Append(&color);
    SMaterialDrawInfo info(renderContext.mTechnique, renderContext.mPass, nullptr, 0, 0);
    model->SetupMaterialAndRenderMesh(context, model->GetMeshes()[uint(command.mMesh)], instance,
                                      renderContext.mFallbackMaterialInstance, renderContext.mFallbackTechnique,
                                      info);
  }
}

void CGuiFrameSceneNode::RenderDepthSortedCustom(const CScene& scene, CGraphicsDeviceContext& context,
                                                 CSceneRenderContext& renderContext,
                                                 const IRenderSceneNodeCustomData* data) const {
  if (data == nullptr || !mIsSetup) {
    return;
  }
  if (data->GetId() == NCustomRender::kGFC_VisorOverlay) {
    RenderVisorOverlay(scene, context, renderContext,
                       static_cast< const NCustomRender::CVisorOverlayRenderCommand& >(*data));
  }
}

void CGuiFrameSceneNode::RenderVisorOverlay(const CScene& scene, CGraphicsDeviceContext& context,
                                            const CSceneRenderContext& renderContext,
                                            const NCustomRender::CVisorOverlayRenderCommand& command) const {
  const CRenderModel* model = GetRenderModel();
  if (model == nullptr) {
    return;
  }
  const TCachedToken< CGraphicsTextureToken > token(command.mTexture);
  const TTextureData texture(skUnknownMaterialId, TMaterialFlags(), EMaterialDataId(6), token,
                             STextureUsageInfo(0, ETextureFilter(1), ETextureWrap(1), ETextureWrap(1),
                                               ETextureWrap(1), ETextureBorder(-1)));
  const TColorData color(skUnknownMaterialId, TMaterialFlags(), EMaterialDataId(0x20), command.mColor);
  CGraphicsState state;
  state.SetDepthMode(SDepthModeState(kDM_Test));
  state.SetBlendMode(SBlendModeState(kBM_Alpha));
  context.BindState(state);
  const CModelFlagsMPT flags =
      CModelFlagsMPT::Normal().WithOtherFlags(CModelFlagsMPT::TFlags(1 << kMF_DepthRangeNearest));
  rstl::optional_object< CScopedDepthRangeResetter > depthRange;
  NCustomRender::construct_depth_range_from_flags(context, depthRange, flags);
  context.TransformCache().BindModelToWorld(command.mTransform);
  const CScopedCullMode cullMode(context, kCM_None);
  CMaterialInstance instance;
  instance.Append(renderContext.mMaterialInstance);
  instance.Append(&texture);
  instance.Append(&color);
  SMaterialDrawInfo info(renderContext.mTechnique, renderContext.mPass, nullptr, 0, 0);
  model->SetupMaterialAndRenderMesh(context, model->GetMeshes()[uint(command.mMesh)], instance,
                                    renderContext.mFallbackMaterialInstance, renderContext.mFallbackTechnique, info);
}

float CGuiFrameSceneNode::GetDepthBias() const { return mDepthBias.x0_.valid() ? *mDepthBias.x0_ : 0.f; }

const CAABox& CGuiFrameSceneNode::GetBounds() const { return mBounds; }

const CRenderModel* CGuiFrameSceneNode::GetRenderModel() const { return mIsSetup ? mModel->GetLast() : nullptr; }

const CTransform4f& CGuiFrameSceneNode::GetTransform() const { return mTransform; }
