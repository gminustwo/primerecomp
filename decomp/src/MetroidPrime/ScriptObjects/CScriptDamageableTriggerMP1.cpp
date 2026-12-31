#include "MetroidPrime/ScriptObjects/CScriptDamageableTriggerMP1.hpp"

#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Components/CDamageableTriggerMP1GOC.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NGameAreaMP1.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptObjects/CScriptActorMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"

CScriptDamageableTriggerMP1::CScriptDamageableTriggerMP1(
    const CEntityInfoMP1& info, const CVector3f& position, const CVector3f& extent,
    const CHealthInfoMP1& hInfo, const CDamageVulnerabilityMP1& dVuln, uint faceFlag,
    CScriptDamageableTriggerMP1::ECanOrbit canOrbit, const CVisorParametersMP1& vParams,
    bool b)
: CActorMP1(info, CTransform4f::Translate(position), CModelDataMP1(),
            canOrbit == kCO_Orbit
                ? CMaterialListMP1(kMT_Orbit, kMT_Trigger, kMT_Immovable, kMT_NonSolidDamageable,
                                   kMT_ExcludeFromLineOfSightTest)
                : CMaterialListMP1(kMT_Trigger, kMT_Immovable, kMT_NonSolidDamageable,
                                   kMT_ExcludeFromLineOfSightTest),
            CActorParametersMP1().VisorParameters(vParams), kInvalidUniqueId)
, mBounds(CVector3f(-(extent.GetX() * 0.5f), -(extent.GetY() * 0.5f), -(extent.GetZ() * 0.5f)),
          CVector3f(extent.GetX() * 0.5f, extent.GetY() * 0.5f, extent.GetZ() * 0.5f))
, mOrigHInfo(hInfo)
, mHInfo(hInfo)
, mDVuln(dVuln)
, mFaceFlag(faceFlag)
, mAlpha(1.f)
, mFaceDir(CTransform4f::skIdentity)
, mFaceDirInv(CTransform4f::skIdentity)
, mFaceTranslate(0.f, 0.f, 0.f)
, mAlphaTimer(0.f)
, mNotOccluded(false)
, mAlphaOut(false)
, mOutOfFrustum(false)
, mInvulnerable(false)
, mCanOrbit(canOrbit == kCO_Orbit)
, x3c4_5_(b) {
  if (mFaceFlag & 1) {
    mFaceTranslate = CVector3f(0.f, 0.f, mBounds.GetMaxPoint().GetZ());
    mFaceDir = CTransform4f::RotateX(CRelAngle::FromDegrees(-90.f));
  } else if (mFaceFlag & 2) {
    mFaceTranslate = CVector3f(0.f, 0.f, mBounds.GetMinPoint().GetZ());
    mFaceDir = CTransform4f::RotateX(CRelAngle::FromDegrees(90.f));
  } else if (mFaceFlag & 4) {
    mFaceTranslate = CVector3f(mBounds.GetMaxPoint().GetX(), 0.f, 0.f);
    mFaceDir = CTransform4f::RotateZ(CRelAngle::FromDegrees(-90.f));
  } else if (mFaceFlag & 8) {
    mFaceTranslate = CVector3f(mBounds.GetMinPoint().GetX(), 0.f, 0.f);
    mFaceDir = CTransform4f::RotateZ(CRelAngle::FromDegrees(90.f));
  } else if (mFaceFlag & 0x10) {
    mFaceTranslate = CVector3f(0.f, mBounds.GetMaxPoint().GetY(), 0.f);
    mFaceDir = CTransform4f::skIdentity;
  } else if (mFaceFlag & 0x20) {
    mFaceTranslate = CVector3f(0.f, mBounds.GetMinPoint().GetY(), 0.f);
    mFaceDir = CTransform4f::RotateY(CRelAngle::FromDegrees(180.f));
  }
  mFaceDirInv = mFaceDir.GetQuickInverse();
}

rstl::optional_object< CAABox > CScriptDamageableTriggerMP1::GetTouchBounds() const {
  if (GetActive() && mNotOccluded) {
    return CAABox(mBounds.GetMinPoint() + GetTranslation(),
                  mBounds.GetMaxPoint() + GetTranslation());
  }
  return rstl::optional_object< CAABox >();
}

void CScriptDamageableTriggerMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender,
                                                  CStateManager& mgr) {
  switch (msg) {
  case kSM_Deactivate:
    if (GetActive() && mAlphaOut) {
      return;
    }
  case kSM_Activate:
    if (!GetActive() || mAlphaOut) {
      mAlphaTimer = 0.f;
      mHInfo = mOrigHInfo;
      mAlphaOut = false;
      if (mCanOrbit) {
        AddMaterial(kMT_Orbit, mgr);
      }
      SetLinkedObjectAlpha(0.f, mgr);
      mAlpha = 0.f;
    }
    break;
  case kSM_Damage:
    if (mInvulnerable) {
      mHInfo = mOrigHInfo;
    }
    break;
  case kSM_Increment:
    mInvulnerable = true;
    break;
  case kSM_Decrement:
    mInvulnerable = false;
    break;
  default:
    break;
  }
  CActorMP1::AcceptScriptMsg(msg, sender, mgr);
}

float CScriptDamageableTriggerMP1::GetPuddleAlphaScale() const {
  if (mAlphaTimer <= 0.75f) {
    if (mAlphaOut) {
      return 1.f - mAlphaTimer / 0.75f;
    }
    return mAlphaTimer / 0.75f;
  }
  if (mAlphaOut) {
    return 0.f;
  }
  return 1.f;
}

void CScriptDamageableTriggerMP1::SetLinkedObjectAlpha(float alpha, CStateManager& mgr) {
  for (SConnectionList::const_iterator it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
    if (IsMP1Connection(mgr, *it, kSS_MaxReached, kSM_Activate, true)) {
      if (CScriptActorMP1* actor = TCastToPtr< CScriptActorMP1 >(
              GameLogicMP1(mgr).ObjectById(GameLogicMP1(mgr).GetIdForScript(it->GetTarget())))) {
        if (alpha > 0.f && !actor->GetActive()) {
          actor->SetActive(true);
        }
        actor->SetModelFlags(actor->GetModelFlags().WithAlphaBlended(alpha));
      }
    }
  }
}

void CScriptDamageableTriggerMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }
  const rstl::ncrc_ptr< CAreaGameLogicMP1 > area = GameLogicMP1(mgr).AreaGameLogic(GetAreaId());
  mNotOccluded = area->GetOcclusionState() == NGameAreaMP1::kOS_Visible;

  if (mAlphaOut) {
    if (mAlphaTimer >= 0.75f) {
      SetActive(false);
      for (SConnectionList::const_iterator it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
        if (IsMP1Connection(mgr, *it, kSS_MaxReached, kSM_Activate, true)) {
          if (CScriptActorMP1* actor = TCastToPtr< CScriptActorMP1 >(
                  GameLogicMP1(mgr).ObjectById(GameLogicMP1(mgr).GetIdForScript(it->GetTarget())))) {
            actor->SetActive(false);
          }
        }
      }
      SetLinkedObjectAlpha(0.f, mgr);
      mAlphaOut = false;
      return;
    }
  } else if (mHInfo.GetHP() <= 0.f && GetActive()) {
    SendScriptMsgs(kSS_Dead, mgr, kSM_None);
    RemoveMaterial(kMT_Orbit, mgr);
    mAlphaOut = true;
    mAlphaTimer = 0.f;
  }

  if (mAlphaTimer <= 0.75f) {
    mAlphaTimer += dt;
  }
  const float alpha = GetPuddleAlphaScale();
  mAlpha = 0.2f * alpha;
  SetLinkedObjectAlpha(alpha, mgr);
}

CHealthInfoMP1* CScriptDamageableTriggerMP1::HealthInfo(CStateManager& mgr) { return &mHInfo; }

const CDamageVulnerabilityMP1* CScriptDamageableTriggerMP1::GetDamageVulnerability() const {
  return &mDVuln;
}

void CScriptDamageableTriggerMP1::PreRender(CStateManager& mgr, const CFrustumPlanes& frustum) {
  const CAABox bounds = mBounds;
  mOutOfFrustum = !frustum.BoxInFrustumPlanes(bounds.GetTransformedAABox(GetTransform()));
  if (mOutOfFrustum) {
    return;
  }
  mFrustum = frustum;
  CActorMP1::PreRender(mgr, frustum);
}

void CScriptDamageableTriggerMP1::AddToRenderer(const CFrustumPlanes& p1,
                                                const CStateManager& mgr) const {
  if (mOutOfFrustum) {
    return;
  }
  EnsureRendered(mgr, GetTranslation() - mFaceTranslate, GetSortingBounds(mgr));
}

void CScriptDamageableTriggerMP1::Render(const CStateManager& mgr) const { CActorMP1::Render(mgr); }

EWeaponCollisionResponseTypes
CScriptDamageableTriggerMP1::GetCollisionResponseType(CStateManager& mgr, const CVector3f& p2,
                                                      const CVector3f& p3,
                                                      const CWeaponModeMP1& weapon, int p5) const {
  return mDVuln.WeaponHurts(weapon, CDamageVulnerabilityMP1::kRD_No) 
             ? (x3c4_5_ ? EWeaponCollisionResponseTypes(13) : kWCR_OtherProjectile)
             : kWCR_Unknown16;
}

void CScriptDamageableTriggerMP1::NotifyDamageEvent(CStateManager& mgr, const TUniqueId& a, const TUniqueId& b,
                                                    const CDamageInfoMP1& info, float damage, bool c,
                                                    const CVector3f& d, const CVector3f& e) {
  if (c) {
    static_cast< CDamageableTriggerMP1GOC* >(GetOwnerGOC())->NotifyDamageEvent(mgr, a, d);
  }
}
