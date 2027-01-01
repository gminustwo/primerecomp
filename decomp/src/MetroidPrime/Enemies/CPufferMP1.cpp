#include "MetroidPrime/Enemies/CPufferMP1.hpp"

#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMayaSpline.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateInfoMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Components/CDamageEffectMP1GOC.hpp"
#include "MetroidPrime/Enemies/CKnockBackMgrMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/optional_object.hpp"

static const char* skGasJetLocators[] = {
    "GasJet01", "GasJet02", "GasJet03", "GasJet04", "GasJet05", "GasJet06", "GasJet07",
    "GasJet08", "GasJet09", "GasJet10", "GasJet11", "GasJet12", "GasJet13", "GasJet14",
};

static const char* skGasLocators[] = {
    "Gas_01_LCTR", "Gas_02_LCTR", "Gas_03_LCTR", "Gas_04_LCTR", "Gas_05_LCTR",
    "Gas_06_LCTR", "Gas_07_LCTR", "Gas_08_LCTR", "Gas_09_LCTR", "Gas_10_LCTR",
    "Gas_11_LCTR", "Gas_12_LCTR", "Gas_13_LCTR", "Gas_14_LCTR",
};

void* CPufferMP1::TypesMatch(int type) const {
  if (type == kTI_CPufferMP1) {
    return const_cast< CPufferMP1* >(this);
  }
  return CPatternedMP1::TypesMatch(type);
}

CPufferMP1::CPufferMP1(const CEntityInfoMP1& info, const CTransform4f& xf,
                       const CModelDataMP1& model, const CActorParametersMP1& params,
                       const CPatternedInfoMP1& pinfo, float hoverSpeed, CObjectId cloudEffect,
                       const CMayaSpline& cloudSpline, const CDamageInfoMP1& cloudDamage,
                       CObjectId cloudSteam, float f, bool b1, bool b2, bool b3,
                       const CDamageInfoMP1& explosionDamage, CObjectId sound)
: CPatternedMP1(kPA_Puffer, kFT_Zero, info, xf, model, pinfo, kMT_Flyer, kCT_One,
                CBodyStateInfoMP1::kBT_Floater, params, CKnockBackMgrMP1::kCS_Small)
, mFace(xf.GetColumn(2))
, mCloudEffect(NParticleUtilsMP1::build_gen_description(
      cloudEffect, GetOwnerGOC()->EntityGOC()->GetAreaAssetId()))
, mCloudSpline(cloudSpline)
, mCloudDamage(cloudDamage)
, x878_0_(b1)
, x878_1_(b3)
, x878_2_(b2)
, mSound(sound)
, mExplosionDamage(explosionDamage)
, x8bc_(f)
, mCloudSteam(cloudSteam)
, mMove(CVector3f::skZeroVector)
, mLastDest(kInvalidUniqueId)
, mEnabledParticles(0) {
  SetDrawShadow(false);
  KnockBackCtrl().SetPhysicsKnockBackType(CKnockBackMgrMP1::kPKB_One);
  mCloudEffect.Lock();
  BodyCtrl()->SetRestrictedFlyerMoveSpeed(hoverSpeed);
}

CPufferMP1::~CPufferMP1() {}

void CPufferMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  CPatternedMP1::AcceptScriptMsg(msg, sender, mgr);
  switch (msg) {
  case kSM_InitializedInArea:
    BodyCtrl()->Activate(mgr);
    SetMaterialFilter(
        mgr, CMaterialFilterMP1::MakeIncludeExclude(CMaterialListMP1(kMT_Player),
                                                    CMaterialListMP1(kMT_NoStaticCollision)));
    break;
  case kSM_Action:
    if (GetActive()) {
      SetPendingDeath(true);
    }
    break;
  default:
    break;
  }
}

void CPufferMP1::Touch(CActorMP1& other, CStateManager& mgr) {
  CPatternedMP1::Touch(other, mgr);
  if (IsAlive() && GameLogicMP1(mgr).GetPlayer()->GetUniqueId() == other.GetUniqueId()) {
    SetPendingDeath(true);
  }
}

rstl::optional_object< CAABox > CPufferMP1::GetTouchBounds() const {
  CAABox box = GetBoundingBox();
  box.AccumulateBounds(box.GetMinPoint() - CVector3f::skOneVector * 0.5f);
  box.AccumulateBounds(CVector3f::skOneVector * 0.5f + box.GetMaxPoint());
  return box;
}

void CPufferMP1::Death(CStateManager& mgr, const CVector3f& direction, EScriptObjectState state) {
  const bool wasAlive = IsAlive();
  CPatternedMP1::Death(mgr, direction, state);
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  logic.ApplyDamageToWorld(mgr, GetUniqueId(), *this, GetTranslation(), mExplosionDamage,
                           NStateManagerLogicDefaults::default_damage_filter());
  const CAABox box =
      CAABox(CVector3f(-1.f, -1.f, -1.f), CVector3f(1.f, 1.f, 1.f))
          .GetTransformedAABox(GetTransform() * CTransform4f::Scale(mCloudDamage.GetRadius()));
  const TUniqueId cloud = CDamageEffectMP1GOC::CreateDamageEffectGameObject(
      mgr, mCloudEffect, mCloudSpline, GetUniqueId(), GetOwnerGOC()->EntityGOC()->GetAreaId(),
      GetTransform(), mCloudDamage, box, 1.f, CVector3f(1.f, 1.f, 1.f), true, x8bc_, mCloudSteam,
      1.f, 1.f, x878_0_, x878_2_, x878_1_);
  if (!wasAlive) {
    if (CActorMP1* actor = TCastToPtr< CActorMP1 >(logic.ObjectById(cloud))) {
      actor->AddPreventRenderRequest();
    }
  }
}

void CPufferMP1::Think(float dt, CStateManager& mgr) {
  CPatternedMP1::Think(dt, mgr);
  UpdateJets(mgr);
  const CVector3f move = BodyCtrl()->GetCommandMgr().GetMoveVector();
  if (mLastDest != GetDestObj()) {
    mLastDest = GetDestObj();
    NMP1AudioUtils::CSfxManager::AddEmitter(mSound, *GetOwnerGOC(), GetAudioEmitterTransform(),
                                            CVector3f::skZeroVector, true, false, 0x7f, 0);
  }
  BodyCtrl()->CommandMgr().ClearLocomotionCmds();
  if (move.IsNormalizable()) {
    const float t = dt / 0.5f;
    mMove = (mMove * (1.f - t) + move * t).AsNormalized();
    BodyCtrl()->CommandMgr().DeliverCmd(CBCLocomotionCmdMP1(mMove, mFace, 1.f));
  }
}

void CPufferMP1::UpdateJets(CStateManager& mgr) {
  const CVector3f move = GetBodyCtrl()->GetCommandMgr().GetMoveVector();
  if (mGasLocators.empty()) {
    for (int i = 0; i < 14; ++i) {
      mGasLocators.push_back(
          GetScaledLocatorTransform(rstl::string_l(skGasLocators[i])).GetColumn(2));
    }
  }
  if (move.IsNormalizable()) {
    const CVector3f away = -move.AsNormalized();
    for (int i = 0; i < 14; ++i) {
      const CVector3f jet = GetTransform().Rotate(mGasLocators[i]);
      const float limit = CMath::FastCosR(0.7853982f);
      const bool enable = CVector3f::Dot(away, jet) > limit;
      if (IsParticleEnabled(i) != enable) {
        AnimationData()->SetEffectState(rstl::string_l(skGasJetLocators[i]), enable, mgr);
      }
      SetParticleEnabled(i, enable);
    }
  } else {
    for (int i = 0; i < 14; ++i) {
      if (IsParticleEnabled(i)) {
        AnimationData()->SetEffectState(rstl::string_l(skGasJetLocators[i]), false, mgr);
      }
    }
    mEnabledParticles = 0;
  }
}
