#include "MetroidPrime/ScriptObjects/CScriptEMPulseMP1.hpp"

#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/Player/CStaticInterferenceMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"

CScriptEMPulseMP1::CScriptEMPulseMP1(const CStateManager& mgr, const CEntityInfoMP1& info,
                                     const CTransform4f& xf, float initialRadius, float finalRadius,
                                     float duration, float interferenceDur, float interferenceDurCenter,
                                     float interferenceMag, float interferenceMagCenter,
                                     const CObjectId& particle)
: CActorMP1(info, xf, CModelDataMP1(), CMaterialListMP1(kMT_Projectile),
            CActorParametersMP1().HotInThermal(true), kInvalidUniqueId)
, mExternalData(mgr)
, mDuration(duration)
, mFinalRadius(finalRadius)
, mCurrentRadius(initialRadius)
, mInitialRadius(initialRadius)
, mInterferenceDur(interferenceDur)
, mInterferenceDurCenter(interferenceDurCenter)
, mInterferenceMag(interferenceMag)
, mInterferenceMagCenter(interferenceMagCenter)
, mParticleDesc(gpResourceStore->GetObj(
      CObjectTag('GENP', particle, GetOwnerGOC()->EntityGOC()->GetAreaAssetId(), nullptr))) {}

CScriptEMPulseMP1::~CScriptEMPulseMP1() {}

void CScriptEMPulseMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  CActorMP1::AcceptScriptMsg(msg, sender, mgr);

  switch (msg) {
  case kSM_Activate: {
    mExternalData.SetupProxy(mgr, *GetOwnerGOC());
    CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    CGameArea* area = GetOwnerGOC()->EntityGOC()->GetArea();
    mParticle = rstl::single_ptr< CElementGen >(NParticleUtilsMP1::elementgen_build(
        area->GetSceneProxy(), mParticleDesc,
        NParticleUtilsMP1::build_params(mgr, *area, this, mExternalData.mData)));
    NParticleUtilsMP1::elementgen_set_orientation(*mParticle, GetTransform().GetRotation());
    NParticleUtilsMP1::elementgen_set_global_translation(*mParticle, GetTranslation());
    mParticle->SetParticleEmission(true, CParticleGen::kR_Yes);
    logic.PlayerState()->StaticInterference().AddSource(GetUniqueId(), mInterferenceMag, mInterferenceDur);
    break;
  }
  default:
    break;
  }
}

void CScriptEMPulseMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }
  const float step = (mFinalRadius - mInitialRadius) / mDuration;
  mCurrentRadius += step * dt;
  if (mCurrentRadius >= mFinalRadius) {
    GameLogicMP1(mgr).DeleteObjectRequest(GetUniqueId());
  }
  mParticle->Update(dt, NParticle::TUpdateFlags(1));
}

CAABox CScriptEMPulseMP1::CalculateBoundingBox() const {
  const float radius = mCurrentRadius;
  const CVector3f pos = GetTranslation();
  return CAABox(pos - CVector3f(radius, radius, radius), pos + CVector3f(radius, radius, radius));
}

rstl::optional_object< CAABox > CScriptEMPulseMP1::GetTouchBounds() const { return CalculateBoundingBox(); }

void CScriptEMPulseMP1::CalculateRenderBounds() { SetRenderBounds(CalculateBoundingBox()); }

void CScriptEMPulseMP1::Touch(CActorMP1& other, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (CPlayerMP1* player = TCastToPtr< CPlayerMP1 >(other)) {
    const float distance = (GetTranslation() - player->GetTranslation()).Magnitude();
    if (distance < mFinalRadius) {
      const float closeness = 1.f - distance / mFinalRadius;
      const float duration = mInterferenceDur + closeness * (mInterferenceDurCenter - mInterferenceDur);
      const float magnitude = mInterferenceMag + closeness * (mInterferenceMagCenter - mInterferenceMag);
      if (duration > player->GetStaticTimer()) {
        player->SetHudDisable(duration, 0.5f, 2.5f, CPlayerMP1::EHudDisableType(0));
        player->TryToBreakOrbit(logic.GetPlayer()->GetOrbitTargetId(), CPlayerMP1::kOB_ActivateOrbitSource, mgr);
      }
      logic.PlayerState()->StaticInterference().AddSource(GetUniqueId(), magnitude, duration);
    }
  }
}

void CScriptEMPulseMP1::AddToRenderer(const CFrustumPlanes& frustum, const CStateManager& mgr) const {
  CActorMP1::AddToRenderer(frustum, mgr);
  if (GetActive()) {
    GameLogicMP1(mgr).AddParticleGen(*mParticle, 0.f);
  }
}
