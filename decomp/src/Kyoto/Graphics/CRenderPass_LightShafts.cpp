#include "Kyoto/Graphics/CRenderPass_LightShafts.hpp"

#include "Kyoto/Graphics/CCameraSceneNode.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Graphics/CGraphicsState.hpp"
#include "Kyoto/Graphics/CGraphicsUtil.hpp"
#include "Kyoto/Graphics/CGraphicsUtilCache.hpp"
#include "Kyoto/Graphics/CLightShaftsContextSceneNode.hpp"
#include "Kyoto/Graphics/CRender2D.hpp"
#include "Kyoto/Graphics/NRenderDebugDefaults.hpp"
#include "Kyoto/Graphics/SScissorTestState.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Materials/MaterialModes.hpp"
#include "Kyoto/Materials/NMaterialLightShafts.hpp"
#include "Kyoto/Materials/NMaterialSimpleTexture.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2i.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"

typedef rstl::ncrc_ptr< CGraphicsTextureToken > TTexture;
typedef rstl::ncrc_ptr< CGraphicsFrameBufferToken > TFrameBuffer;

static const CColor4f skBlack(0.0f, 0.0f, 0.0f, 1.0f);
static const CColor4f skWhite(1.0f, 1.0f, 1.0f, 1.0f);

static rstl::single_ptr< CMaterialInstanceData > BuildBlurMaterial(NMaterialLightShafts::EMode mode) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, mode)
      .AddColor(NMaterialLightShafts::get_sample_param_data_id(), CColor4f(0.0f, 0.0f, 0.0f, 0.0f))
      .AddTextureRaw(NMaterialLightShafts::get_texture_data_id(), TTexture());
  return builder.Finalize(NMaterialLightShafts::get_function_desc().mTypeId, TMaterialFlags());
}

static inline rstl::single_ptr< CMaterialInstanceData > BuildExpandMaterial() {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, NMaterialLightShafts::kM_LightRayExpand)
      .AddColor(NMaterialLightShafts::get_sample_param_data_id(), skWhite)
      .AddTextureRaw(NMaterialLightShafts::get_texture_data_id(), TTexture());
  return builder.Finalize(NMaterialLightShafts::get_function_desc().mTypeId, TMaterialFlags());
}

static inline rstl::single_ptr< CMaterialInstanceData > BuildCompositeMaterial() {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, NMaterialLightShafts::kM_CompositeBasic)
      .AddTextureRaw(NMaterialLightShafts::get_texture_data_id(), TTexture())
      .AddColor(NMaterialLightShafts::get_color_modulate_data_id(), CColor4f(0.0f, 0.0f, 0.0f, 0.0f));
  return builder.Finalize(NMaterialLightShafts::get_function_desc().mTypeId, TMaterialFlags());
}

CRenderPass_LightShafts::CRenderPass_LightShafts()
: mBlurReduce2x(BuildBlurMaterial(NMaterialLightShafts::kM_BlurReduce2x))
, mBlurReduce4x(BuildBlurMaterial(NMaterialLightShafts::kM_BlurReduce4x)), mLightRayExpand(BuildExpandMaterial())
, mComposite(BuildCompositeMaterial()) {}

CRenderPass_LightShafts::~CRenderPass_LightShafts() {}

static inline void DrawLightMask(CGraphicsDeviceContext& context, const CLightShaftsContextSceneNode& node) {
  rstl::single_ptr< CMaterialInstanceData > disc;
  const CMaterialInstanceData* material = node.GetLightMaskMaterialData();
  if (material == nullptr) {
    disc = NMaterialSimpleTexture::build_texture_sample_instance(CGraphicsUtilCache::Get()->GetDiscTexture());
    material = disc.get();
  }
  CGraphicsState state;
  state.SetDepthMode(SDepthModeState(kDM_Test));
  state.SetBlendMode(SBlendModeState(EBlendMode(0)));
  state.SetScissorTest(SScissorTestState::Disabled());
  state.SetCullMode(ECullMode(0));
  context.BindState(state);
  CGraphicsUtilCache::Get()->DrawUniformQuad_PositionTexCoordOnly(context, *material);
}

static inline void Reduce(CGraphicsDeviceContext& context, CMaterialInstanceData& material,
                          CGraphicsFrameBufferToken& source, CGraphicsFrameBufferToken& target) {
  const float texelX = 1.0f / float(source.GetViewport().GetWidth());
  const float texelY = 1.0f / float(source.GetViewport().GetHeight());
  material.BindVec4Data(NMaterialLightShafts::get_sample_param_data_id(), CVector4f(texelX, texelY, 0.0f, 0.0f));
  material.BindTextureData(NMaterialLightShafts::get_texture_data_id(), source.GetColorAttachment(0));
  CRender2D::BindState(context, EBlendMode(0));
  CRender2D::DrawFullTarget_Untransformed(context, target, material);
  context.InsertBarrier(kBT_WaitFor1);
  material.BindTextureData(NMaterialLightShafts::get_texture_data_id(), TTexture());
}

bool CRenderPass_LightShafts::Render(CGraphicsDeviceContext& context, const CCameraSceneNode& camera,
                                     const TFrameBuffer& target,
                                     const rstl::memory_array< const CLightShaftsContextSceneNode* >& nodes) {
  if (nodes.size() == 0) {
    return true;
  }
  const TTexture depth = target->GetDepthAttachment();
  if (depth.get() == nullptr) {
    return false;
  }
  SFrameContext frame;
  for (const CLightShaftsContextSceneNode* node : nodes) {
    if (!InitFrameContext(frame, depth, 2)) {
      return false;
    }
    const CLightShaftsContextSceneNodeCreateData& params = node->GetParams();
    const CTransform4f cameraToWorld = camera.GetCameraToWorld();
    const CVector3f position = params.IsFollowingCamera()
                                   ? cameraToWorld.GetTranslation() + cameraToWorld.GetColumn(2) * params.GetDistance()
                                   : params.GetPosition();
    const CVector3f scale(params.GetSize().GetX(), params.GetSize().GetY(), 1.0f);
    const CTransform4f modelToWorld =
        CTransform4f::LookAt(position, cameraToWorld.GetTranslation(), CVector3f::skUpVector, 1.9073486e-06f) *
        CTransform4f::Scale(scale);

    CGraphicsFrameBufferToken& mask = *frame.mMask;
    context.BindFrameBuffer(mask);
    {
      CGraphicsState state;
      state.SetClearColor(skBlack);
      context.BindState(state);
    }
    context.ClearTarget(CClearTargets(uchar(1 << kCT_Color)));
    context.TransformCache().BindProjectionState(camera.GetProjectionState());
    context.TransformCache().BindRetroViewToWorld(cameraToWorld);
    context.TransformCache().BindModelToWorld(modelToWorld);
    DrawLightMask(context, *node);
    context.UnBindFrameBuffer();
    context.InsertBarrier(kBT_WaitFor1);
    Reduce(context, *mBlurReduce4x, mask, *frame.mRays[0]);

    const CVector2i center =
        CGraphicsMath::ProjectToViewportSpace(frame.mMask->GetViewport(), context.TransformCache().GetViewToClip(),
                                              context.TransformCache().GetWorldToView(), position);
    const uint width = depth->GetWidth();
    const uint height = depth->GetHeight();
    const int passCount = params.GetPassCount();
    CRender2D::BindState(context, EBlendMode(0));
    uint current = 0;
    for (int i = 0; i != passCount; ++i) {
      const uint next = current ^ 1;
      context.BindFrameBuffer(*frame.mRays[next]);
      mLightRayExpand->BindVec4Data(NMaterialLightShafts::get_sample_param_data_id(),
                                    CVector4f(float(center.GetX()) * FastReciprocalF(float(width)),
                                              float(center.GetY()) * FastReciprocalF(float(height)), params.GetX28(),
                                              params.GetX2c()));
      mLightRayExpand->BindTextureData(NMaterialLightShafts::get_texture_data_id(),
                                       frame.mRays[current]->GetColorAttachment(0));
      CGraphicsUtilCache::Get()->DrawUniformQuad_PositionTexCoordOnly_Untransformed(context, *mLightRayExpand);
      mLightRayExpand->BindTextureData(NMaterialLightShafts::get_texture_data_id(), TTexture());
      context.UnBindFrameBuffer();
      context.InsertBarrier(kBT_WaitFor1);
      current = next;
    }

    context.BindFrameBuffer(*target);
    const CColor4f color = params.GetColor();
    mComposite->BindTextureData(NMaterialLightShafts::get_texture_data_id(),
                                frame.mRays[current]->GetColorAttachment(0));
    mComposite->BindColorData(NMaterialLightShafts::get_color_modulate_data_id(), color);
    CRender2D::BindState(context, EBlendMode(NRenderDebugDefaults::skEnableScreenSpaceLightShaftsDebug ? 0 : 1));
    CGraphicsUtilCache::Get()->DrawUniformQuad_PositionTexCoordOnly_Untransformed(context, *mComposite);
    mComposite->BindTextureData(NMaterialLightShafts::get_texture_data_id(), TTexture());
    context.UnBindFrameBuffer();
  }
  return true;
}

bool CRenderPass_LightShafts::InitFrameContext(SFrameContext& frame, const TTexture& depth, int reduction) {
  if (frame.mMask.get() != nullptr) {
    return true;
  }
  uint width = depth->GetWidth();
  uint height = depth->GetHeight();
  if (reduction == 1) {
    width /= 2;
    height /= 2;
  } else if (reduction == 2) {
    width /= 4;
    height /= 4;
  }
  const TTexture rays0 =
      CGraphicsUtil::BuildTextureForRenderTarget(width, height, ETextureFormat(0), ETextureFilter(1), ETextureWrap(0),
                                                 SBuildTextureSamplerParams::skDefaultBorder);
  const TTexture rays1 =
      CGraphicsUtil::BuildTextureForRenderTarget(width, height, ETextureFormat(0), ETextureFilter(1), ETextureWrap(0),
                                                 SBuildTextureSamplerParams::skDefaultBorder);
  TTexture mask;
  if (reduction != 0) {
    mask = CGraphicsUtil::BuildTextureForRenderTarget(depth->GetWidth(), depth->GetHeight(), ETextureFormat(0),
                                                      ETextureFilter(1), ETextureWrap(0),
                                                      SBuildTextureSamplerParams::skDefaultBorder);
  } else {
    mask = rays0;
  }
  frame.mMask = CGraphicsUtil::BuildFrameBufferFromTextures({mask, depth});
  frame.mRays[0] = CGraphicsUtil::BuildFrameBufferFromTextures({rays0});
  frame.mRays[1] = CGraphicsUtil::BuildFrameBufferFromTextures({rays1});
  return frame.mMask.get() != nullptr && frame.mRays[0].get() != nullptr && frame.mRays[1].get() != nullptr;
}
