#include "MetroidPrime/ScriptObjects/CDamageEffectMP1.hpp"

#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CVisorEffectManagerMP1.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/ScriptObjects/CHUDBillboardEffectMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptTriggerMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"

static const CColor4f skWhite(1.f, 1.f, 1.f, 1.f);

CDamageEffectMP1::CDamageEffectMP1(CStateManager& mgr, const TToken< CGenDescription >& effect,
                                   const CMayaSpline& spline, CGameArea& area, const CEntityInfoMP1& info,
                                   TUniqueId owner, const CTransform4f& xf, const CDamageInfoMP1& damage,
                                   const CAABox& box, float timeScale, const CVector3f& scale, bool visorSteam,
                                   float visorAlpha, CObjectId visorEffect, float visorFadeIn, float visorFadeOut,
                                   bool inCombat, bool inThermal, bool inXRay)
: CActorMP1(info, xf, CModelDataMP1(), CMaterialListMP1(kMT_Projectile), CActorParametersMP1(), kInvalidUniqueId)
, mExternalData(mgr)
, mGen(NParticleUtilsMP1::elementgen_build(area.GetSceneProxy(), TLockedToken< CGenDescription >(effect),
                                           NParticleUtilsMP1::build_params(mgr, area, &info, mExternalData.mData)))
, mSpline(spline)
, mCreator(owner)
, mDamage(damage)
, mFrameDamage(damage)
, mTouchBounds(box)
, mTimeScale(timeScale)
, mInCombat(inCombat)
, mInThermal(inThermal)
, mInXRay(inXRay)
, mInAllVisors(inCombat && inThermal && inXRay)
, x2e4_4_(false)
, mVisorSteam(visorSteam)
, mVisorAlpha(visorAlpha)
, mVisorEffect(visorEffect)
, mVisorFadeIn(visorFadeIn)
, mVisorFadeOut(visorFadeOut)
, mTime(0.f)
, mSplineTime(0.f) {
  NParticleUtilsMP1::elementgen_set_global_scale(*mGen, scale);
  NParticleUtilsMP1::elementgen_set_translation(*mGen, xf.GetTranslation());
}

CDamageEffectMP1::~CDamageEffectMP1() {}

void CDamageEffectMP1::Touch(CActorMP1& other, CStateManager& mgr) {
  if (other.GetUniqueId() == mCreator) {
    return;
  }
  if (TCastToPtr< CScriptTriggerMP1 >(other) != nullptr &&
      other.GetOwnerGOC()->EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(0xc1fac87d)) !=
          kInvalidUniqueId) {
    return;
  }
  GameLogicMP1(mgr).ApplyDamage(mgr, GetUniqueId(), other.GetUniqueId(), GetUniqueId(), mFrameDamage,
                                NStateManagerLogicDefaults::default_damage_filter(),
                                NStateManagerLogicDefaults::default_knockback_dir(),
                                rstl::optional_object< CVector3f >(), true);
}

rstl::optional_object< CAABox > CDamageEffectMP1::GetTouchBounds() const {
  if (GetActive()) {
    return mTouchBounds;
  }
  return rstl::optional_object< CAABox >();
}

void CDamageEffectMP1::AddToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  bool draw = true;
  if (!mInAllVisors) {
    switch (logic.GetPlayerState()->GetActiveVisor(mgr)) {
    case CPlayerStateMP1::kPV_Combat:
    case CPlayerStateMP1::kPV_Scan:
      draw = mInCombat;
      break;
    case CPlayerStateMP1::kPV_XRay:
      draw = mInXRay;
      break;
    case CPlayerStateMP1::kPV_Thermal:
      draw = mInThermal;
      break;
    }
  }
  if (GetPreventRenderRequests() <= 0 && draw) {
    logic.AddParticleGen(*mGen, 0.f);
  }
  CActorMP1::AddToRenderer(planes, mgr);
}

void CDamageEffectMP1::Think(float dt, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const float strength = mSpline.EvaluateAt(mSplineTime, nullptr);
  if (GetActive()) {
    mGen->Update(mTimeScale * dt, NParticle::TUpdateFlags(1));
    mFrameDamage = mDamage.MakeScaledForTime((strength > 0.5f ? strength : 0.f) * dt);
    mSplineTime += dt;
  }
  bool remove = mGen->IsSystemDeletable();
  if (mVisorSteam) {
    const bool inside = logic.GetPlayer()->GetTouchBounds()->DoBoundsOverlap(*GetTouchBounds());
    const bool strong = strength > 0.5f;
    if (!mVisorEffectDesc.valid() && mDamage.GetX14() != CObjectId::Invalid()) {
      const CObjectId effect = mDamage.GetX14();
      const TLockedToken< CGenDescription > desc =
          NParticleUtilsMP1::build_gen_description(effect, GetOwnerGOC()->EntityGOC()->GetAreaAssetId());
      mVisorEffectDesc.emplace(desc);
    }
    if (mVisorEffectDesc.valid()) {
      CPlayerMP1::SVisorSteamShip1Parameters parameters;
      parameters.x20_ = 0.25f;
      parameters.x24_ = strength * mVisorAlpha * mDamage.GetX24();
      parameters.x28_ = mVisorFadeIn;
      parameters.x2c_ = mVisorFadeOut;
      if (inside && strong && !remove) {
        if (logic.GetVisorEffectManager()->HasActiveManagedEffect(CVisorEffectManagerMP1::kME_SteamShip)) {
          logic.GetPlayer()->VisorSteamShip1().SetTarget(parameters);
        } else {
          const TUniqueId effect = CHUDBillboardEffectMP1::CreateHUDBillboardEffect(
              mgr, mVisorEffectDesc, rstl::optional_object< TToken< CElectricDescription > >(),
              rstl::optional_object< TToken< CParticleElectric2Description > >(), skWhite,
              CHUDBillboardEffectMP1::kST_Unknown0);
          CHUDBillboardEffectMP1* const billboard =
              TCastToPtr< CHUDBillboardEffectMP1 >(logic.ObjectById(effect));
          logic.GetPlayer()->VisorSteamShip1().Initialize(effect, parameters, billboard);
          logic.GetVisorEffectManager()->SetManagedEffect(CVisorEffectManagerMP1::kME_SteamShip, effect, mgr);
        }
        logic.GetPlayer()->VisorSteamShip1().SetActive(true);
      }
    }
  }
  mTime += dt;
  if (mTime > 45.f) {
    remove = true;
  }
  if (remove) {
    logic.DeleteObjectRequest(GetUniqueId());
  }
}

void CDamageEffectMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  CActorMP1::AcceptScriptMsg(msg, sender, mgr);
  switch (msg) {
  case kSM_Registered:
    mExternalData.SetupProxy(mgr, *GetOwnerGOC());
    mGen->SetParticleEmission(true, CParticleGen::kR_Yes);
    SetActive(true);
    break;
  default:
    break;
  }
}
