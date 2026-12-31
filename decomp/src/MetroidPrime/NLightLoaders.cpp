#include "MetroidPrime/NLightLoaders.hpp"

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Graphics/CModelSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/LightSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/NShadowMap.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/Math/CAbsAngle.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnimationController.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDirectionalShadowMapData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLightAngleAttenuation.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLightColors.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLightDistanceAttenuation.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLightFlags.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLightGobo.hpp"
#include "MetroidPrime/ScriptLoader/SLdrModelLightingData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPointShadowMapData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRender.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSpotShadowMapData.hpp"

namespace NLightLoaders {
float build_effective_inner_radius(const CVector3f& scale, float radius);
float build_effective_outer_radius(const CVector3f& scale, float radius);
bool is_area_light(int type);
bool is_square_variant_light(int type);
} // namespace NLightLoaders

// Some of the script objects' numbers are only known as four bytes.
static inline float AsFloat(const uint& bits) { return reinterpret_cast< const float& >(bits); }

static inline float at_least_zero(float value) { return CMath::NeonMax(value, 0.f); }

float NLightLoaders::build_effective_inner_radius(const CVector3f& scale, float radius) {
  return at_least_zero(scale.GetX()) * radius;
}

float NLightLoaders::build_effective_outer_radius(const CVector3f& scale, float radius) {
  return at_least_zero(scale.GetY()) * radius;
}

SLightDistanceAttenuation NLightLoaders::build_light_distance_attenuation(const CVector3f& scale,
                                                                          ELightDistanceAttn type, float start,
                                                                          float end) {
  return SLightDistanceAttenuation::FromValues(type, at_least_zero(scale.GetX()) * start,
                                               at_least_zero(scale.GetY()) * end);
}

SLightAngleAttenuation NLightLoaders::build_light_angle_attenuation(float inner, float outer) {
  return SLightAngleAttenuation::FromValues(CAbsAngle::FromDegrees(inner * 0.5f), CAbsAngle::FromDegrees(outer * 0.5f));
}

SLightIntensity NLightLoaders::build_light_intensity(float intensity) { return SLightIntensity(intensity); }

CLight NLightLoaders::build_light(const CGameObjectComponent&, int type, const CVector3f& scale,
                                  const SLdrLightColors& colors, float intensity,
                                  const SLdrLightDistanceAttenuation& distance,
                                  const SLdrLightAngleAttenuation& angle) {
  switch (type) {
  case 0:
    return CLight::CreateAmbientLight(colors.x0_, build_light_intensity(intensity));
  case 1:
    return CLight::CreateDirectionalLight(SLightColors(colors.x0_), build_light_intensity(intensity),
                                          CVector3f::skForwardVector);
  case 2:
    return CLight::CreatePointLight(
        SLightColors(colors.x0_), CVector3f::skZeroVector, build_light_intensity(intensity),
        build_light_distance_attenuation(scale, ELightDistanceAttn(distance.mLightDistanceAttenuationType),
                                         distance.x4_, distance.x8_));
  case 3:
    return CLight::CreateSpotLight(
        SLightColors(colors.x0_), CVector3f::skZeroVector, CVector3f::skForwardVector,
        build_light_intensity(intensity),
        build_light_distance_attenuation(scale, ELightDistanceAttn(distance.mLightDistanceAttenuationType),
                                         distance.x4_, distance.x8_),
        build_light_angle_attenuation(angle.x0_, angle.x4_));
  default:
    return CLight::CreateInvalidLight();
  }
}

bool NLightLoaders::is_area_light(int type) { return type == 4; }

bool NLightLoaders::is_square_variant_light(int type) { return type == 5 || type == 6; }

bool NLightLoaders::is_runtime_light(int type) { return uint(type) < 4; }

CModelLightingData NLightLoaders::build_model_lighting_data(const SLdrModelLightingData& data) {
  CModelLightingData::TFlags flags;
  flags.Set(EModelLightingFlag(0), data.x17_);
  flags.Set(EModelLightingFlag(1), data.x14_);
  flags.Set(EModelLightingFlag(2), data.x15_);
  return CModelLightingData(flags);
}

void NLightLoaders::build_gobo_map_data(rstl::optional_object< SLightGoboCreateData >& to,
                                        const SLdrLightGobo& from) {
  if (from.x0_ == gkInvalidAssetId) {
    return;
  }
  if (from.x70_) {
    const SLdrLightGoboRadialAnim& data = from.mLightGoboRadialAnim;
    const SLightGoboRadialAnimData anim(data.x20_, AsFloat(data.x24_), data.x28_, data.x2c_,
                                        CColor4f::Scale(data.x0_, data.x30_), data.x34_, data.x38_, CColor4f::Scale(data.x10_, data.x3c_));
    to = SLightGoboCreateData(from.x0_, anim);
    return;
  }
  const SLdrLightGoboAnim& data = from.mLightGoboAnim;
  const SLightGoboAnimData anim(data.x18_, data.x1c_, AsFloat(data.x10_), AsFloat(data.x14_), AsFloat(data.x0_),
                                AsFloat(data.x8_), AsFloat(data.x4_), AsFloat(data.xc_));
  if (anim != SLightGoboAnimData::Default()) {
    to = SLightGoboCreateData(from.x0_, anim);
  } else {
    to = SLightGoboCreateData(from.x0_);
  }
}

static inline SDepthBiasState build_depth_bias(const SLdrShadowMapDepthBias& from) {
  return SDepthBiasState(from.x0_, from.x4_, AsFloat(from.x8_));
}

void NLightLoaders::build_point_shadow_map_data(rstl::optional_object< SPointShadowMapData >& to, const CLight& light,
                                                const SLdrLightFlags& flags, const SLdrPointShadowMapData& from) {
  if (light.GetType() != kLT_Point || !flags.x0_) {
    return;
  }
  const NShadowMap::ETextureResolution resolution =
      from.x1d_ ? NShadowMap::calc_texture_resolution(
                      from.mShadowTextureResolutionAuto.x0_, light.GetInfluenceRadius(),
                      CAbsAngle::FromRadians(1.5707964f),
                      NShadowMap::ETextureResolution(from.mShadowTextureResolutionAuto.x4_),
                      NShadowMap::ETextureResolution(from.mShadowTextureResolutionAuto.x5_))
                : NShadowMap::ETextureResolution(from.mShadowTextureResolution);
  to = SPointShadowMapData(resolution, from.x18_, ECullMode(from.mShadowMapCullMode),
                           build_depth_bias(from.mShadowMapDepthBias), EConservativeRasterEnabled(0));
}

void NLightLoaders::build_spot_shadow_map_data(rstl::optional_object< SSpotShadowMapData >& to, const CLight& light,
                                               const SLdrLightFlags& flags, const SLdrSpotShadowMapData& from) {
  if (light.GetType() != kLT_Spot || !flags.x0_) {
    return;
  }
  const NShadowMap::ETextureResolution resolution =
      from.x1d_ ? NShadowMap::calc_texture_resolution(
                      from.mShadowTextureResolutionAuto.x0_, light.GetInfluenceRadius(),
                      light.GetAngleAttn().mOuter,
                      NShadowMap::ETextureResolution(from.mShadowTextureResolutionAuto.x4_),
                      NShadowMap::ETextureResolution(from.mShadowTextureResolutionAuto.x5_))
                : NShadowMap::ETextureResolution(from.mShadowTextureResolution);
  to = SSpotShadowMapData(resolution, from.x18_, ECullMode(from.mShadowMapCullMode),
                          build_depth_bias(from.mShadowMapDepthBias), EConservativeRasterEnabled(0));
}

void NLightLoaders::build_directional_shadow_map_data(rstl::optional_object< SDirectionalShadowMapData >& to,
                                                      const CLight& light, const SLdrLightFlags& flags,
                                                      const SLdrDirectionalShadowMapData& from) {
  if (light.GetType() != kLT_Directional || !flags.x0_) {
    return;
  }
  const SDepthBiasState depthBias = build_depth_bias(from.mShadowMapDepthBias);
  const NShadowMap::ETextureResolution resolution = NShadowMap::ETextureResolution(from.mShadowTextureResolution);
  const ECullMode cullMode = ECullMode(from.mShadowMapCullMode);
  if (from.x3d_) {
    to = SDirectionalShadowMapData(resolution, cullMode, depthBias, from.x38_,
                                   NShadowMap::ECascadeCount(from.mShadowMapCascadeCount),
                                   SDirectionalShadowMapData::Default().x18_, rstl::memory_array< const float >(),
                                   EConservativeRasterEnabled(0));
  } else {
    to = SDirectionalShadowMapData(resolution, cullMode, depthBias, 0.f, NShadowMap::ECascadeCount(-1), 0.f,
                                   rstl::memory_array< const float >(from.x0_.data(), from.x0_.size()),
                                   EConservativeRasterEnabled(0));
  }
}

const SLdrModelLightingData* NLightLoaders::GetLightingDataForEntity(const CStateManager& mgr,
                                                                     const CEntityGOC& entity) {
  const TUniqueId renderId = entity.GetFirstComponentByComponentType(EGOComponentType(0xdf31ec16));
  if (renderId != kInvalidUniqueId) {
    if (const CGameObjectComponent* render = mgr.GetObjectManager().GetComponentById(renderId)) {
      return &static_cast< const SLdrRender& >(render->GetProperties()).mModelLightingData;
    }
  }
  const TUniqueId controllerId = entity.GetFirstComponentByComponentType(EGOComponentType(0xbca078f7));
  if (controllerId != kInvalidUniqueId) {
    if (const CGameObjectComponent* controller = mgr.GetObjectManager().GetComponentById(controllerId)) {
      return &static_cast< const SLdrAnimationController& >(controller->GetProperties()).mModelLightingData;
    }
  }
  return nullptr;
}
