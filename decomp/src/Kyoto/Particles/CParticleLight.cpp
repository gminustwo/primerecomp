#define MPR_GUID_TEXT
#include "Kyoto/Particles/CParticleLight.hpp"

#include "Kyoto/CGuid.hpp"
#include "Kyoto/Graphics/CLight.hpp"
#include "Kyoto/Graphics/CLightSceneNodeProxy.hpp"
#include "Kyoto/Graphics/LightSceneNodeCreateData.hpp"
#include "Kyoto/Math/CAbsAngle.hpp"
#include "Kyoto/Math/CColor4f16.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleLightDescription.hpp"

typedef NEvaluator::CVarContext CVarContext;

// The game inlines all of these; the names are guesses.
static inline SLightColors EvaluateColors(const CParticleLightDescription& desc, const CVarContext& ctx, int time) {
  CColor4f16 color(CColor4f16::White());
  desc.mColor->GetValue(ctx, time, color);
  return SLightColors(CColor4f(color.GetRed(), color.GetGreen(), color.GetBlue(), color.GetAlpha()));
}

static inline SLightIntensity EvaluateIntensity(const CParticleLightDescription& desc, const CVarContext& ctx, int time) {
  float intensity = 3.1415927f;
  desc.mIntensity->GetValue(ctx, time, intensity);
  if (desc.mApplyInverseExposure) {
    intensity *= CParticleGen::GetInverseExposure(kEU_Static);
  }
  return SLightIntensity(intensity);
}

struct SParticleLightDistance {
  inline SParticleLightDistance(const CParticleLightDescription& desc, const CVarContext& ctx, int time)
  : mType(desc.mAttenuation), mRadius(0.25f), mFalloffStart(1.f) {
    desc.mRadius->GetValue(ctx, time, mRadius);
    desc.mFalloffStart->GetValue(ctx, time, mFalloffStart);
  }
  inline SLightDistanceAttenuation Get(float scale) const {
    return SLightDistanceAttenuation::FromValues(ELightDistanceAttn(mType), mRadius * scale, mFalloffStart * scale);
  }

  int mType;
  float mRadius;
  float mFalloffStart;
};

struct SParticleLightAngles {
  inline SParticleLightAngles() : mInner(0.f), mOuter(45.f) {}
  inline void Evaluate(const CParticleLightDescription& desc, const CVarContext& ctx, int time) {
    desc.mInnerAngle->GetValue(ctx, time, mInner);
    desc.mOuterAngle->GetValue(ctx, time, mOuter);
  }
  inline SLightAngleAttenuation Get() const {
    const CAbsAngle inner = CAbsAngle::FromDegrees(mInner * 0.5f);
    const CAbsAngle outer = CAbsAngle::FromDegrees(mOuter * 0.5f);
    return SLightAngleAttenuation::FromValues(inner, outer);
  }

  float mInner;
  float mOuter;
};

static inline CLight MakeLight(ELightType type, const SLightColors& colors, const SLightIntensity& intensity,
                               const SLightDistanceAttenuation& distance, const SParticleLightAngles& angles) {
  switch (type) {
  case kLT_Ambient:
    return CLight::CreateAmbientLight(colors.mColor, intensity);
  case kLT_Point:
    return CLight::CreatePointLight(colors, CVector3f::skZeroVector, intensity, distance);
  case kLT_Directional:
    return CLight::CreateDirectionalLight(colors, intensity, CVector3f::skForwardVector);
  case kLT_Spot:
    return CLight::CreateSpotLight(colors, CVector3f::skZeroVector, CVector3f::skForwardVector, intensity, distance,
                                   angles.Get());
  default:
    return CLight::CreateInvalidLight();
  }
}

rstl::single_ptr< CParticleLight > CParticleLight::Create(const NEvaluator::CVarContext& ctx,
                                                          const CElementGen& system,
                                                          const rstl::ncrc_ptr< CSceneProxy >& scene) {
  const CParticleLightDescription& desc = *system.GetGenDescription()->mLight;
  rstl::single_ptr< CParticleLight > result(NEW CParticleLight(desc));
  const CTransform4f xf = system.BuildCombinedSystemEmitterTransform();
  CColor4f16 color(CColor4f16::White());
  desc.mColor->GetValue(ctx, 0, color);
  const SLightIntensity intensity = EvaluateIntensity(desc, ctx, 0);
  const SParticleLightDistance distance(desc, ctx, 0);
  SParticleLightAngles angles;
  if (desc.mType == kLT_Spot) {
    angles.Evaluate(desc, ctx, 0);
  }
  const ELightType type = desc.mType;
  const SLightColors colors(CColor4f(color.GetRed(), color.GetGreen(), color.GetBlue(), color.GetAlpha()));
  CLight light = MakeLight(type, colors, intensity, distance.Get(1.f), angles);
  float fraction = 0.f;
  if (desc.mFraction.get() != nullptr) {
    desc.mFraction->GetValue(ctx, 0, fraction);
  }
  light.Set74(fraction);
  const bool active = system.GetSystemLightsEnabled();
  result->mNode.reset(CLightSceneNodeProxy::Build(
      scene,
      CLightSceneNodeCreateData(system.GetDescription().GetObjectTag().GetId().AsString().data(),
                                TLightSceneNodeFlags(8), 0, CObjectId::Invalid()),
      light, xf, active));
  return result;
}

CParticleLight::CParticleLight(const CParticleLightDescription& description) : mDescription(&description) {}

CParticleLight::~CParticleLight() {}

void CParticleLight::Update(NEvaluator::CVarContext& ctx, const CElementGen& system) {
  const int time = ctx.mTimes[NEvaluator::kVCT_System].mTime;
  if (mDescription->mType == kLT_Point) {
    const CParticleDescription& desc = **system.GetDescription();
    mNode->SetTranslation(system.GetVar< CVector3f >(desc.mSystemTranslationVar) +
                          system.GetVar< CQuaternion >(desc.mSystemRotationVar)
                              .Transform(CVector3f::ByElementMultiply(
                                  system.GetVar< CVector3f >(desc.mSystemScaleVar),
                                  system.GetVar< CVector3f >(desc.mEmitterTranslationVar))));
  } else {
    mNode->SetTransform(system.BuildCombinedSystemEmitterTransform());
  }
  mNode->SetLightColors(EvaluateColors(*mDescription, ctx, time));
  mNode->SetLightIntensity(EvaluateIntensity(*mDescription, ctx, time));
  mNode->SetDistanceAttn(SParticleLightDistance(*mDescription, ctx, time).Get(1.f));
  if (mDescription->mType == kLT_Spot) {
    SParticleLightAngles angles;
    angles.Evaluate(*mDescription, ctx, time);
    mNode->SetAngleAttn(angles.Get());
  }
}

CAABoxOptional CParticleLight::GetInfluenceBounds() const {
  CAABoxOptional result;
  const CLight& light = mNode->GetLight();
  if (light.GetType() != kLT_Ambient && light.GetType() != kLT_Directional &&
      light.GetDistanceAttn().mType != kLDA_None) {
    result.Set(light.GetInfluenceBounds());
  }
  return result;
}

void CParticleLight::SetActive(bool active) { mNode->SetActive(active); }
