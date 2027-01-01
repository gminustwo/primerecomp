#include "Kyoto/Graphics/NReflectionProbeUtil.hpp"

#include "Kyoto/Graphics/CBakedLightingManager.hpp"
#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Graphics/CGraphicsState.hpp"
#include "Kyoto/Graphics/CGraphicsStorageBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CGraphicsUtil.hpp"
#include "Kyoto/Graphics/CGraphicsUtilCache.hpp"
#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp"
#include "Kyoto/Graphics/CReflectionProbeManager.hpp"
#include "Kyoto/Graphics/CRender2D.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/NBakedLighting.hpp"
#include "Kyoto/Graphics/NLightProbe.hpp"
#include "Kyoto/Graphics/NRenderDebugDefaults.hpp"
#include "Kyoto/Graphics/NRenderTargets.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/Graphics/SProjectionState.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/NMaterialReflectionProbe.hpp"
#include "Kyoto/Materials/NMaterialSimpleTexture.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "Kyoto/Math/CVector4i.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/single_ptr.hpp"

namespace NReflectionProbeUtil {
namespace {

typedef rstl::ncrc_ptr< CGraphicsTextureToken > TTexture;
typedef rstl::ncrc_ptr< CGraphicsFrameBufferToken > TFrameBuffer;

const int kFaces = 6;
const NSceneRenderContext::EFlag kF_NoReflectionProbes = NSceneRenderContext::EFlag(11);
constexpr CColor4f skWhite(1.f, 1.f, 1.f, 1.f);

// The names are guesses.
const ETextureFilter kTF_Linear = ETextureFilter(1);
const ETextureFormat kFormat_Hdr = ETextureFormat(15); // the only one that is normalized

} // namespace

bool is_capturing() { return NRenderDebugDefaults::skInReflectionProbeCapture; }

void resolve(SReflectionProbeOverride& override, CReflectionProbeManager& manager, CGraphicsDeviceContext& context,
             CSceneRenderContext& renderContext, const CVector3f& position) {
  CReflectionProbeManager::SResolveResult probe;
  if (!renderContext.mBins.GetFlags().Has(kF_NoReflectionProbes) &&
      NRenderDebugDefaults::skAllowReflectionProbes) {
    probe = manager.ResolveReflectionProbe(
        context, position,
        CReflectionProbeManager::EReflectionProbeBlendMode(NRenderDebugDefaults::skAllowReflectionProbeBlend));
  } else {
    probe = CReflectionProbeManager::SResolveResult(&manager.DefaultProbeTexture(), 0.f, 1.f, 1.f);
  }

  if (probe.mCubeMap != nullptr) {
    override.mCubeMap.emplace(rstl::auto_ptr< CMaterialData >(probe.mCubeMap, false));
    SReflectionProbeDataPOD params;
    params.x0_ = float(probe.mCubeMap->GetTexture()->GetMipLevelRange().mCount - 1);
    params.x4_ = probe.mIntensityMin;
    params.x8_ = probe.mIntensityMax;
    params.xc_ = probe.mIntensity;
    override.mParams.emplace(skUnknownMaterialId, TMaterialFlags(), kMDI_REFP,
                             CGraphicsUtilCache::Get()->GetReflectionBrdfTexture(), params);
  }
  const CMaterialInstanceData* const data[2] = {override.mCubeMap.valid() ? &*override.mCubeMap : nullptr,
                                                override.mParams.valid() ? &*override.mParams : nullptr};
  override.mOverride.emplace(renderContext,
                             std::initializer_list< const CMaterialInstanceData* >{data[0], data[1]},
                             NRenderUtil::CScopedContextOverride::kOM_Before);
}

TTexture build_reflection_probe_cube_texture(CScene& scene, CGraphicsDeviceContext& context,
                                             rstl::enum_bit_field< EClearTarget, uchar, kCT_Count > clearTargets,
                                             const CVector3f& position, float near, float far, uint size,
                                             ETextureFormat format, uint sampleCount, TRenderScene render) {
  const TTexture picture =
      CGraphicsUtil::BuildCubeTextureForRenderTarget(size, size, format, kTF_Linear, kTW_Wrap);
  if (picture.get() == nullptr) {
    return TTexture();
  }

  // The six directions, sharp.
  {
    const TTexture depth = CGraphicsUtil::BuildTextureForRenderTarget(
        size, size, NRenderTargets::get_content_frame_buffer()->GetDepthAttachment()->GetFormat(), kTF_Linear,
        kTW_Wrap, SBuildTextureSamplerParams::skDefaultBorder);
    if (depth.get() == nullptr) {
      return TTexture();
    }
    CCameraSceneNode& drawCamera = *scene.DrawCamera();
    CCameraSceneNode& cullCamera = *scene.CullCamera();
    const CTransform4f drawTransform = drawCamera.GetCameraToWorld();
    const CTransform4f cullTransform = cullCamera.GetCameraToWorld();
    const SProjectionState drawProjection = drawCamera.GetProjectionState();
    const SProjectionState cullProjection = cullCamera.GetProjectionState();
    const SProjectionState projection = CGraphicsMath::BuildProjectionStateForCube(near, far);
    for (uchar face = 0; face != kFaces; ++face) {
      const TTexture color =
          CGraphicsServerDevice::BuildTextureViewFromCubeFace(*picture, ETextureSelection(face));
      if (color.get() == nullptr) {
        return TTexture();
      }
      const TFrameBuffer frameBuffer = CGraphicsUtil::BuildFrameBufferFromTextures({color, depth});
      if (frameBuffer.get() == nullptr) {
        return TTexture();
      }
      const CTransform4f camera = CGraphicsMath::BuildCameraTransformForCubeFace(position, ETextureSelection(face));
      drawCamera.SetCameraToWorldAndProjectionState(camera, projection);
      cullCamera.SetCameraToWorldAndProjectionState(camera, projection);
      render(scene, context, frameBuffer, frameBuffer, clearTargets);
      CGraphicsServerDevice::NVN_FlushQueueCommandBufferAndStall();
    }
    context.InsertBarrier(kBT_WaitFor1);
    drawCamera.SetCameraToWorldAndProjectionState(drawTransform, drawProjection);
    cullCamera.SetCameraToWorldAndProjectionState(cullTransform, cullProjection);
  }

  // The largest size is the same picture, upside down.
  const uchar mipCount = CGraphicsMath::CalcMipCount(size);
  TTexture result;
  result = CGraphicsUtil::BuildTexture(SBuildTextureParams(
      kTT_Cube, format, EMultiSample(0), size, size, kFaces, mipCount, 3, 1,
      SBuildTextureSamplerParams::Simple(kTF_Linear, kTW_Wrap, SBuildTextureSamplerParams::skDefaultBorder)));
  if (result.get() == nullptr) {
    return TTexture();
  }
  const CVector4f flip(1.f, 0.f, -1.f, 1.f);
  CRender2D::BindState(context, EBlendMode(0));
  CRender2D::SetupTransforms(context.TransformCache());
  CGraphicsState state;
  state.SetClearColor(CColor4f(0.f, 0.f, 0.f, 1.f));
  state.SetBlendMode(SBlendModeState(EBlendEquation(0), EBlendFactor(1), EBlendFactor(0), EBlendEquation(0),
                                     EBlendFactor(0), EBlendFactor(1), skWhite));
  context.BindState(state);
  for (uchar face = 0; face != kFaces; ++face) {
    const TTexture source = CGraphicsServerDevice::BuildTextureViewFromCubeFace(*picture, ETextureSelection(face));
    const rstl::single_ptr< CMaterialInstanceData > material =
        NMaterialSimpleTexture::build_transform_texture_sample_mod_color_instance(source, flip, skWhite);
    if (material.get() == nullptr) {
      return TTexture();
    }
    const TTexture view = CGraphicsServerDevice::BuildTextureViewFromCubeFace(*result, ETextureSelection(face));
    const TFrameBuffer target = CGraphicsUtil::BuildFrameBufferFromTexture(view);
    if (target.get() == nullptr) {
      return TTexture();
    }
    context.BindFrameBuffer(*target);
    context.ClearTarget(CClearTargets(1 << kCT_Color));
    CGraphicsUtilCache::Get()->DrawUniformQuad_PositionTexCoordOnly(context, *material);
    context.UnBindFrameBuffer();
  }
  context.InsertBarrier(kBT_WaitFor1);

  // Each smaller one is made of all the larger ones, blurred as a rougher surface shows them.
  const float solidAngle = NMaterialReflectionProbe::calc_solid_angle_per_texel(result->GetWidth(), result->GetHeight());
  const rstl::single_ptr< CMaterialInstanceData > material = NMaterialReflectionProbe::build_convolution_ggx_instance(
      NMaterialReflectionProbe::build_convolution_sample_params(sampleCount < 64 ? sampleCount : 64),
      CVector4f::skZeroVector, CMatrix4f::skIdentity, TTexture());
  if (material.get() == nullptr) {
    return TTexture();
  }
  CRender2D::BindState(context, EBlendMode(0));
  CRender2D::SetupTransforms(context.TransformCache());
  for (uchar mip = 1; mip < mipCount; ++mip) {
    const TTexture larger = CGraphicsServerDevice::BuildTextureView(
        *result, result->GetType(), STextureViewDepthRange(0, result->GetDepthRange().mCount),
        STextureViewMipLevelRange(0, mip));
    const CVector4f params =
        NMaterialReflectionProbe::build_convolution_ggx_params(float(mip) / float(mipCount - 1), solidAngle);
    material->BindColorData(NMaterialReflectionProbe::get_params_data_id(), CColor4f::FromVector4f(params));
    material->BindTextureData(NMaterialReflectionProbe::get_source_texture_0_data_id(), larger);
    for (uchar face = 0; face != kFaces; ++face) {
      const TTexture view =
          CGraphicsServerDevice::BuildTextureViewFromCubeFace(*result, ETextureSelection(face), mip);
      if (view.get() == nullptr) {
        return TTexture();
      }
      const TFrameBuffer target = CGraphicsUtil::BuildFrameBufferFromTexture(view);
      if (target.get() == nullptr) {
        return TTexture();
      }
      const CTransform4f camera =
          CGraphicsMath::BuildCameraTransformForCubeFace(CVector3f::skZeroVector, ETextureSelection(face));
      material->BindMatrix4Data(NMaterialReflectionProbe::get_convolution_view_matrix_data_id(), CMatrix4f(camera));
      CRender2D::DrawFullTarget_Untransformed(context, *target, *material);
    }
    context.InsertBarrier(kBT_WaitFor1);
  }
  return result;
}

TTexture build_reflection_probe_equirectangular_texture(CGraphicsDeviceContext& context, const TTexture& cubeMap) {
  return build_reflection_probe_equirectangular_texture(context, cubeMap, cubeMap->GetMipLevelRange());
}

TTexture build_reflection_probe_equirectangular_texture(CGraphicsDeviceContext& context, const TTexture& cubeMap,
                                                        const STextureViewMipLevelRange& mipLevels) {
  const TTexture result = CGraphicsUtil::BuildTextureMipForRenderTarget(
      cubeMap->GetWidth() * 4, cubeMap->GetHeight() * 2, mipLevels.mCount,
      NTextureFormat::get_uncompressed_format(cubeMap->GetFormat()));
  if (result.get() == nullptr) {
    return TTexture();
  }
  const rstl::single_ptr< CMaterialInstanceData > material =
      NMaterialReflectionProbe::build_cube_map_to_equirectangular_instance(CVector4f::skZeroVector, cubeMap);
  const uchar end = uchar(mipLevels.mFirst + mipLevels.mCount);
  for (uchar mip = mipLevels.mFirst; mip < end; ++mip) {
    const TTexture view = CGraphicsServerDevice::BuildTextureViewFromMipLevel(*result, mip);
    if (view.get() == nullptr) {
      return TTexture();
    }
    const TFrameBuffer target = CGraphicsUtil::BuildFrameBufferFromTexture(view);
    if (target.get() == nullptr) {
      return TTexture();
    }
    material->BindColorData(NMaterialReflectionProbe::get_params_data_id(),
                            CColor4f::FromVector4f(NMaterialReflectionProbe::build_cube_map_to_equirectangular_params(
                                float(mip), -1.f, 1.f)));
    CRender2D::DrawFullTarget_Untransformed(context, *target, *material);
  }
  context.InsertBarrier(kBT_WaitFor1);
  return result;
}

TTexture build_reflection_probe_equirectangular_texture(CGraphicsDeviceContext& context, const TTexture& cubeMap,
                                                        uchar mipLevel) {
  return build_reflection_probe_equirectangular_texture(context, cubeMap, STextureViewMipLevelRange(mipLevel, 1));
}

bool build_normalized_reflection_probe(CGraphicsDeviceContext& context, const TTexture& cubeMap,
                                       const CBakedLightingManager* lighting, uchar, const CVector3f& position,
                                       TTexture& normalized, float& intensity) {
  if (cubeMap->GetFormat() != kFormat_Hdr) {
    return false;
  }

  float light = 1.f;
  if (lighting != nullptr && lighting->GetBakedLightingProbeTexture() != nullptr) {
    NLightProbe::SProbeNonlinearGPU dark;
    dark.mAmbient = CVector4f(CVector3f::skZeroVector.GetX(), CVector3f::skZeroVector.GetY(),
                              CVector3f::skZeroVector.GetZ(), 0.f);
    dark.mRange = dark.mAmbient;
    dark.mRed = CVector4f::skZeroVector;
    dark.mGreen = CVector4f::skZeroVector;
    dark.mBlue = CVector4f::skZeroVector;
    rstl::ncrc_ptr< CGraphicsStorageBufferToken > buffer;
    {
      rstl::auto_ptr< uchar > data(reinterpret_cast< uchar* >(&dark), false);
      buffer = CGraphicsUtil::BuildShaderStorageBuffer(
          SBuildStorageBufferParams(1, sizeof(dark), CStorageBufferFlags(1), data, sizeof(dark)));
    }
    if (buffer.get() != nullptr) {
      const CVector4f place(position.GetX(), position.GetY(), position.GetZ(), 1.f);
      NBakedLighting::write_probe_storage_buffer_from_probe_texture(
          context, buffer, rstl::memory_array< const CVector4f >(&place, 1), *lighting->GetBakedLightingProbeTexture());
      CGraphicsServerDevice::NVN_FlushQueueCommandBufferAndStall();
      float brightest = 1.f;
      {
        const CScopedGraphicsStorageBufferLocker locker(context, *buffer, CGraphicsStorageBufferToken::kLT_Read);
        if (const void* const probe = locker.GetData()) {
          const CVector3f ambient =
              NLightProbe::get_ambient_from_probe(*static_cast< const NLightProbe::SProbeNonlinearGPU* >(probe));
          const float yz = ambient.GetZ() < ambient.GetY() ? ambient.GetY() : ambient.GetZ();
          brightest = yz < ambient.GetX() ? ambient.GetX() : yz;
        }
      }
      light = __builtin_fabsf(brightest) < 0.00001f ? 1.f : brightest;
    }
  }

  const TTexture result = CGraphicsUtil::BuildCubeTextureMipForRenderTarget(
      cubeMap->GetWidth(), cubeMap->GetHeight(), cubeMap->GetMipLevelRange().mCount, cubeMap->GetFormat(), kTF_Linear,
      kTW_Wrap);
  if (result.get() == nullptr) {
    return false;
  }
  CRender2D::BindState(context, EBlendMode(0));
  CRender2D::SetupTransforms(context.TransformCache());
  const float scale = 1.f / light;
  const CColor4f color(scale, scale, scale, 1.f);
  for (uchar mip = 0; mip < result->GetMipLevelRange().mCount; ++mip) {
    for (uchar face = 0; face != kFaces; ++face) {
      const TTexture source =
          CGraphicsServerDevice::BuildTextureViewFromCubeFace(*cubeMap, ETextureSelection(face), mip);
      if (source.get() == nullptr) {
        return false;
      }
      const TTexture view = CGraphicsServerDevice::BuildTextureViewFromCubeFace(*result, ETextureSelection(face), mip);
      if (source.get() == nullptr) { // the game doesn't look at the new one
        return false;
      }
      const rstl::single_ptr< CMaterialInstanceData > material =
          NMaterialSimpleTexture::build_texture_sample_mod_color_untransformed_instance(source, color);
      if (material.get() == nullptr) {
        return false;
      }
      const TFrameBuffer target = CGraphicsUtil::BuildFrameBufferFromTexture(view);
      if (target.get() == nullptr) {
        return false;
      }
      CRender2D::DrawFullTarget_Untransformed(context, *target, *material);
    }
  }
  context.InsertBarrier(kBT_WaitFor1);
  normalized = result;
  intensity = light;
  return true;
}

} // namespace NReflectionProbeUtil
