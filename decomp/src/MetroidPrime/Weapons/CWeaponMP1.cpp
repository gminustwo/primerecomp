#include "MetroidPrime/Weapons/CWeaponMP1.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CFluidPlaneManagerMP1.hpp"
#include "MetroidPrime/CFluidPlaneMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaterMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"

void* CWeaponMP1::TypesMatch(int type) const {
  if (type == kTI_CWeaponMP1) {
    return const_cast< CWeaponMP1* >(this);
  }
  return CActorMP1::TypesMatch(type);
}

CWeaponMP1::CWeaponMP1(const CStateManager& mgr, const CEntityInfoMP1& info, TUniqueId owner,
                       EWeaponType type, const rstl::string&, const CTransform4f& xf,
                       const CMaterialFilterMP1& filter, const CMaterialListMP1& material,
                       const CDamageInfoMP1& damage, int attribs, const CModelDataMP1& model)
: CActorMP1(info, xf, model, material, CActorParametersMP1().HotInThermal(true), kInvalidUniqueId)
, mParticleData(mgr)
, mProjectileAttribs(attribs)
, mOwnerId(owner)
, mWeaponType(type)
, mFilter(filter)
, mCollisionFilter(filter)
, mOrigDamageInfo(damage)
, mCurDamageInfo(damage)
, mCurTime(0.f)
, mDamageFalloffSpeed(0.f)
, mDamageDuration(0.f)
, mInterferenceDuration(0.f) {}

CWeaponMP1::~CWeaponMP1() {}

void CWeaponMP1::SetWeakenTime(float time) {
  if (time > 0.f) {
    mDamageFalloffSpeed = 1.f / time;
  }
}

void CWeaponMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  CActorMP1::AcceptScriptMsg(msg, sender, mgr);
  if (msg == kSM_Registered) {
    mParticleData.SetupProxy(mgr, *GetOwnerGOC());
  }
}

void CWeaponMP1::Think(float dt, CStateManager& mgr) {
  mCurTime += dt;
  if (HasAttrib(kPA_DamageFalloff)) {
    const float scale = CMath::FastMax(0.f, 1.f - mCurTime * mDamageFalloffSpeed);
    const float damage = mOrigDamageInfo.GetDamage() * scale;
    const float radius = mOrigDamageInfo.GetRadius() * scale;
    const float knockBack = scale * mOrigDamageInfo.GetKnockBackPower();
    mCurDamageInfo = CDamageInfoMP1(mOrigDamageInfo.GetWeaponMode(), damage, radius, knockBack,
                                    CObjectId::Invalid(), 1.f, CDataEnumValue::Invalid(), false);
  } else {
    mCurDamageInfo = mOrigDamageInfo;
  }
  CEntityMP1::Think(dt, mgr);
}

static const float skWaterRippleSizes[CWeaponMP1::kWR_Max] = {0.05f, 0.2f, 0.1f,  0.05f,
                                                              0.2f,  0.1f, 0.25f, 0.5f};

void CWeaponMP1::FluidFXThink(EFluidState state, CScriptWaterMP1& water, CStateManager& mgr) {
  const int attribs = mProjectileAttribs;
  if (state == kFS_InFluid && (attribs & kPA_ComboShot) == 0) {
    return;
  }
  bool doRipple = true;
  float mag = 0.f;
  switch (mWeaponType) {
  case kWT_Power:
    mag = skWaterRippleSizes[kWR_Power];
    break;
  case kWT_Ice:
    mag = skWaterRippleSizes[kWR_Ice];
    break;
  case kWT_Wave:
    mag = skWaterRippleSizes[kWR_Wave];
    break;
  case kWT_Plasma:
    mag = skWaterRippleSizes[kWR_Plasma];
    break;
  case kWT_Missile:
    mag = skWaterRippleSizes[kWR_Missile];
    break;
  case kWT_Phazon:
    mag = skWaterRippleSizes[kWR_Phazon];
    break;
  default:
    doRipple = false;
    break;
  }
  if ((attribs & kPA_ComboShot) != 0 && state != kFS_InFluid) {
    mag += skWaterRippleSizes[kWR_ComboShot];
  }
  if ((attribs & kPA_Charged) != 0) {
    mag += skWaterRippleSizes[kWR_Charged];
  }
  if (!doRipple) {
    return;
  }

  const CVector3f origin = GetTranslation();
  const CVector3f velocity = GetVelocity();
  CVector3f pos(origin.GetX(), water.GetTriggerBoundsWR().GetMaxPoint().GetY(), origin.GetZ());
  if (!(__builtin_fabsf(velocity.GetY()) < 0.01f)) {
    // Where its way goes through the surface, if it does so soon and the camera can see it.
    const float reach = state != kFS_EnteredFluid ? 10.f : mWeaponType == kWT_Wave ? 1.f : 2.f;
    const CVector3f way = velocity * reach;
    const CVector3f start = origin - way;
    const CVector3f end = origin + way;
    const CPlane surface(CUnitVector3f(CVector3f::skUpVector.GetX(), CVector3f::skUpVector.GetY(),
                                       CVector3f::skUpVector.GetZ()),
                         water.GetTriggerBoundsWR().GetMaxPoint().GetY());
    if (surface.GetHeight(start) * surface.GetHeight(end) > 0.f) {
      return;
    }
    pos = surface.ClipLineSegmentVector(start, end);
    const CTransform4f& camera = mgr.DisplayManager()->GetCurrentCameraTransform(mgr);
    bool visible = !(CVector3f::Dot(pos - camera.GetColumn(3), camera.GetColumn(2)) <= 0.f);
    if ((attribs & kPA_ComboShot) != 0 && visible) {
      visible = water.IsPointInsideCoverage(pos);
    }
    if (!visible) {
      return;
    }
  }
  mag = CMath::NeonMin(mag, 1.f);
  const bool sound = state == kFS_EnteredFluid || state == kFS_LeftFluid;
  CFluidPlaneManagerMP1* manager = GameLogicMP1(mgr).GetFluidPlaneManager();
  water.FluidPlane().CreateRipple(GetUniqueId(), pos, mag, water, mgr);
  manager->CreateSplash(GetUniqueId(), mgr, water, pos, mag, sound, true);
}

float CWeaponMP1::GetWeaponWaterRippleSize(EWaterRippleSize size) const {
  const int index = size < kWR_Max - 1 ? size : kWR_Max - 1;
  return skWaterRippleSizes[index < 0 ? 0 : index];
}

void CWeaponMP1::Render(const CStateManager& mgr) const { CActorMP1::Render(mgr); }

EWeaponCollisionResponseTypes
CWeaponMP1::GetCollisionResponseType(CStateManager&, const CVector3f&, const CVector3f&,
                                     const CWeaponModeMP1&, int) const {
  return kWCR_Projectile;
}
