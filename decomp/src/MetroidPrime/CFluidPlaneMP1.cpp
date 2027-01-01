#include "MetroidPrime/CFluidPlaneMP1.hpp"

#include "Kyoto/Math/CPlane.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/FastSqrt.hpp"
#include "MetroidPrime/CFluidPlaneManagerMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaterMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakGameMP1.hpp"
#include "rstl/algorithm.hpp"

CFluidPlaneMP1::CFluidPlaneMP1(EFluidType type, float alpha, float rippleIntensity)
: mAlpha(alpha), mType(type), mRippleIntensity(rippleIntensity) {}

CFluidPlaneMP1::~CFluidPlaneMP1() {}

float CFluidPlaneMP1::NormalizeRippleScale(float scale) {
  float multiplier;
  switch (mType) {
  case kFT_NormalWater:
    multiplier = gpTweakGame->GetRippleIntensityNormal();
    break;
  case kFT_PoisonWater:
    multiplier = gpTweakGame->GetRippleIntensityPoison();
    break;
  case kFT_Lava:
    multiplier = gpTweakGame->GetRippleIntensityLava();
    break;
  case kFT_PhazonFluid:
  case kFT_Four:
    multiplier = 0.8f;
    break;
  default:
    multiplier = 1.f;
    break;
  }
  scale = scale * multiplier * (1.f - mRippleIntensity + 1.f - 0.5f);
  return rstl::min_val(rstl::max_val(0.f, scale), 1.f);
}

float CFluidPlaneMP1::GetRippleScaleFromKineticEnergy(float mass, float speed) {
  const float root = FastSqrtF(mass * 0.5f * speed * speed);
  return root >= 160.f ? 1.f : root * (1.f / 160.f);
}

void CFluidPlaneMP1::CreateRipple(TUniqueId id, const CVector3f& center, float mass,
                                  const CScriptWaterMP1& water, CStateManager& mgr) {
  if (!water.IsPointInsideCoverage(center)) {
    return;
  }
  const float scale = NormalizeRippleScale(mass);
  water.AddCollider(mgr, center, scale);
  GameLogicMP1(mgr).GetFluidPlaneManager()->RippleManager().AddRipple(
      CRippleMP1(id, center, scale));
}

void CFluidPlaneMP1::CreateRipple(TUniqueId id, const CVector3f& center, float mass,
                                  const CVector3f& velocity, const CScriptWaterMP1& water,
                                  CStateManager& mgr, const CPlane& plane) {
  if (!water.IsPointInsideCoverage(center)) {
    return;
  }
  const float scale = NormalizeRippleScale(
      GetRippleScaleFromKineticEnergy(mass, CVector3f::Dot(plane.GetNormal(), velocity)));
  water.AddCollider(mgr, center, scale);
  GameLogicMP1(mgr).GetFluidPlaneManager()->RippleManager().AddRipple(
      CRippleMP1(id, center, scale));
}

void CFluidPlaneMP1::CreateRipple(const CRippleMP1& ripple, const CScriptWaterMP1& water,
                                  CStateManager& mgr) {
  if (!water.IsPointInsideCoverage(ripple.GetCenter())) {
    return;
  }
  water.AddCollider(mgr, ripple.GetCenter(), ripple.GetAmplitude() * 2.5f);
  GameLogicMP1(mgr).GetFluidPlaneManager()->RippleManager().AddRipple(ripple);
}

void CFluidPlaneMP1::Update() {}

void CFluidPlaneMP1::Render(const CStateManager& mgr, const CAABox& bounds, const CTransform4f& xf,
                            const CTransform4f& areaXf, float alpha, bool noNormals,
                            const CFrustumPlanes& planes,
                            const rstl::optional_object< CRippleManagerMP1 >& ripples,
                            TUniqueId water, const char* gridFlags, int gridDimX, int gridDimY,
                            const CVector3f& areaCenter) const {}
