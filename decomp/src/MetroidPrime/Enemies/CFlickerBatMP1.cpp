#include "MetroidPrime/Enemies/CFlickerBatMP1.hpp"

#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateInfoMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CSimpleShadowMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CGameCameraMP1.hpp"
#include "MetroidPrime/Enemies/CKnockBackMgrMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NCollisionMP1.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/optional_object.hpp"

static const CIncludeExcludeCollisionFilterMP1
    skSeeThroughFilter(CMaterialFilterMP1::MakeExclude(CMaterialListMP1(kMT_SeeThrough)));

CFlickerBatMP1::CFlickerBatMP1(CPatternedMP1::EFlavorType flavor, const CEntityInfoMP1& info,
                               const CTransform4f& xf, const CModelDataMP1& mData,
                               const CPatternedInfoMP1& pInfo, CPatternedMP1::EColliderType colType,
                               bool startsVisible, const CActorParametersMP1& actParms,
                               bool enableLineOfSight)
: CPatternedMP1(kPA_FlickerBat, flavor, info, xf, mData, pInfo, kMT_Flyer, colType,
                CBodyStateInfoMP1::kBT_Pitchable, actParms, CKnockBackMgrMP1::kCS_Small)
, x7f0_(0.f)
, x7f4_(0.f)
, x7f8_(0.f)
, mState(startsVisible ? kFBS_Visible : kFBS_Hidden)
, mFadeRemTime(1.f)
, mFadeDuration(0.f)
, mWasInXray(false)
, mHeardShot(false)
, mInLOS(false)
, mEnableLOSCheck(enableLineOfSight) {
  mXDamageThreshold = 0.f;
  mNoXrayModel = false;
}

CFlickerBatMP1::~CFlickerBatMP1() {}

void* CFlickerBatMP1::TypesMatch(int type) const {
  if (type == kTI_CFlickerBatMP1) {
    return const_cast< CFlickerBatMP1* >(this);
  }
  return CPatternedMP1::TypesMatch(type);
}

void CFlickerBatMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CPatternedMP1::AcceptScriptMsg(msg, uid, mgr);
  switch (msg) {
  case kSM_Registered: {
    RemoveMaterial(kMT_Solid, mgr);
    AddMaterial(kMT_NonSolidDamageable, mgr);
    CMaterialFilterMP1 filter = GetMaterialFilter();
    filter.ExcludeList().Add(kMT_NoStaticCollision);
    SetMaterialFilter(mgr, filter);
    logic.ActiveFlickerBats().push_back(GetUniqueId());
    BodyCtrl()->Activate(mgr);
    BodyCtrl()->BodyStateInfo().SetMaximumPitch(CMath::Deg2Rad(60.f));
    SetupPlayerCollision(mgr, IsVisible());
    break;
  }
  case kSM_Deleted:
    for (rstl::list< TUniqueId >::iterator it = logic.ActiveFlickerBats().begin();
         it != logic.ActiveFlickerBats().end();) {
      if (*it == GetUniqueId()) {
        it = logic.ActiveFlickerBats().erase(it);
      } else {
        ++it;
      }
    }
    break;
  default:
    break;
  }
}

void CFlickerBatMP1::DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node,
                                     EUserEventType type, float dt) {
  switch (type) {
  case kUE_FadeIn:
    if (GetFlickerBatState() == kFBS_Hidden || GetFlickerBatState() == kFBS_FadeOut) {
      ToggleVisible(mgr);
    }
    break;
  case kUE_FadeOut:
    if (GetFlickerBatState() == kFBS_Visible || GetFlickerBatState() == kFBS_FadeIn) {
      ToggleVisible(mgr);
    }
    break;
  default:
    CPatternedMP1::DoUserAnimEvent(mgr, node, type, dt);
    break;
  }
}

void CFlickerBatMP1::ToggleVisible(CStateManager& mgr) {
  if (GetFlickerBatState() == kFBS_Visible || GetFlickerBatState() == kFBS_FadeIn) {
    SetFlickerBatState(kFBS_FadeOut, mgr);
  } else {
    SetFlickerBatState(kFBS_FadeIn, mgr);
  }

  mFadeRemTime = 1.f;
  mFadeDuration = 1.f / mFadeRemTime;
}

void CFlickerBatMP1::SetFlickerBatState(CFlickerBatMP1::EFlickerBatState state,
                                        CStateManager& mgr) {
  if (state == mState) {
    return;
  }
  FlickerBatStateChanged(state, mgr);
  mState = state;
}

CFlickerBatMP1::EFlickerBatState CFlickerBatMP1::GetFlickerBatState() const { return mState; }

void CFlickerBatMP1::FlickerBatStateChanged(CFlickerBatMP1::EFlickerBatState state,
                                            CStateManager& mgr) {
  switch (state) {
  case kFBS_Visible:
    if (GameLogicMP1(mgr).GetPlayerState()->GetCurrentVisor() != CPlayerStateMP1::kPV_XRay) {
      SetDrawShadow(true);
    }

    AddMaterial(kMT_Target, mgr);
    break;
  case kFBS_Hidden:
    SetDrawShadow(false);
    SetMuted(true);
    RemoveMaterial(kMT_Target, mgr);
    break;
  case kFBS_FadeIn:
    if (GameLogicMP1(mgr).GetPlayerState()->GetCurrentVisor() != CPlayerStateMP1::kPV_XRay) {
      SetDrawShadow(true);
      SetMuted(false);
    }

    CheckFadeEffect(mgr);
    SetupPlayerCollision(mgr, true);
    break;
  case kFBS_FadeOut:
    if (GameLogicMP1(mgr).GetPlayerState()->GetCurrentVisor() != CPlayerStateMP1::kPV_XRay) {
      SetDrawShadow(true);
    }
    CheckFadeEffect(mgr);
    SetupPlayerCollision(mgr, false);
    break;
  }
}

void CFlickerBatMP1::CheckFadeEffect(CStateManager& mgr) {
  if (!mEnableLOSCheck) {
    mInLOS = false;
    return;
  }

  const CVector3f camPos =
      GameLogicMP1(mgr).GetCameraManager()->GetCurrentCamera(mgr).GetTranslation();
  CVector3f diff = GetBoundingBox().GetCenterPoint() - camPos;
  const float mag = diff.Magnitude();
  const float invMag = 1.f / mag;
  diff = invMag * diff;
  mInLOS = NCollisionMP1::RayStaticLineOfSightTest(mgr, camPos, diff, mag, skSeeThroughFilter);
}

void CFlickerBatMP1::Death(CStateManager& mgr, const CVector3f& direction,
                           EScriptObjectState state) {
  SetFlickerBatState(kFBS_Visible, mgr);
  SetMuted(false);
  CPatternedMP1::Death(mgr, direction, state);
}

void CFlickerBatMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }

  mDrawParticles =
      GameLogicMP1(mgr).GetPlayerState()->GetActiveVisor(mgr) != CPlayerStateMP1::kPV_XRay;

  if (GetFlickerBatState() == kFBS_FadeIn || GetFlickerBatState() == kFBS_FadeOut) {
    mFadeRemTime -= dt;

    if (mFadeRemTime <= 0.f) {
      if (GetFlickerBatState() == kFBS_FadeIn) {
        SetFlickerBatState(kFBS_Visible, mgr);
      } else {
        SetFlickerBatState(kFBS_Hidden, mgr);
      }
    }
  }
  const bool inXRay =
      GameLogicMP1(mgr).GetPlayerState()->GetCurrentVisor() == CPlayerStateMP1::kPV_XRay;
  const bool scanning =
      GameLogicMP1(mgr).GetPlayerState()->GetCurrentVisor() == CPlayerStateMP1::kPV_Scan;

  if (inXRay != mWasInXray) {
    if (inXRay) {
      if (GetFlickerBatState() == kFBS_Hidden) {
        AddMaterial(kMT_Target, kMT_Orbit, mgr);
        SetMuted(false);
      }

      SetDrawShadow(false);
    } else if (GetFlickerBatState() == kFBS_Hidden) {
      RemoveMaterial(kMT_Target, kMT_Orbit, mgr);
      SetMuted(true);
    } else {
      SetDrawShadow(true);
    }
    mWasInXray = inXRay;
  }

  float alpha = 0.f;
  if (mWasInXray || GetFlickerBatState() == kFBS_Visible) {
    alpha = 1.f;
  } else if (GetFlickerBatState() == kFBS_FadeIn || GetFlickerBatState() == kFBS_FadeOut) {
    alpha = mFadeRemTime * mFadeDuration;
    if (GetFlickerBatState() == kFBS_FadeIn) {
      alpha = 1.f - alpha;
    }
  }

  mColor.SetAlpha(alpha);

  SetTargetable((alpha > 0.25f && scanning) || inXRay);

  CPatternedMP1::Think(dt, mgr);
}

void CFlickerBatMP1::Touch(CActorMP1& act, CStateManager& mgr) {
  CPlayerMP1* player = TCastToPtr< CPlayerMP1 >(act);

  if (player && mCurDamageRemTime <= 0.f) {
    GameLogicMP1(mgr).ApplyDamage(mgr, GetUniqueId(), player->GetUniqueId(), GetUniqueId(),
                                  GetContactDamage(),
                                  NStateManagerLogicDefaults::default_damage_filter(),
                                  NStateManagerLogicDefaults::default_knockback_dir(),
                                  rstl::optional_object< CVector3f >(), true);
    mCurDamageRemTime = mDamageWaitTime;
  }

  CPatternedMP1::Touch(act, mgr);
}

bool CFlickerBatMP1::CanBeShot(const CStateManager& mgr, int p2) {
  return GetFlickerBatState() == kFBS_Visible || GetFlickerBatState() == kFBS_FadeIn ||
         GameLogicMP1(mgr).GetPlayerState()->GetCurrentVisor() == CPlayerStateMP1::kPV_XRay;
}

void CFlickerBatMP1::NotifyNeighbors(CStateManager& mgr) {
  CVector3f translation = GetTranslation();
  rstl::list< TUniqueId >& flickBats = GameLogicMP1(mgr).ActiveFlickerBats();
  for (rstl::list< TUniqueId >::iterator iter = flickBats.begin(); iter != flickBats.end();) {
    CFlickerBatMP1* flick = TCastToPtr< CFlickerBatMP1 >(GameLogicMP1(mgr).ObjectById(*iter));
    if (flick == nullptr) {
      iter = flickBats.erase(iter);
    } else {
      if ((translation - flick->GetTranslation()).MagSquared() < 100.f) {
        flick->SetHeardShot(true);
      }
      ++iter;
    }
  }
}

void CFlickerBatMP1::SetHeardShot(bool heardShot) { mHeardShot = heardShot; }

bool CFlickerBatMP1::HearShot(CStateManager& mgr, float p2) {
  if (mHeardShot) {
    mHeardShot = false;
    return true;
  }

  return false;
}

void CFlickerBatMP1::Taunt(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    NotifyNeighbors(mgr);
    SetWasHit(false);
    break;
  case kStateMsg_Update:
    break;
  case kStateMsg_Deactivate:
    break;
  }
}

void CFlickerBatMP1::Shuffle(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate: {
    CRandom16& random = Area()->Random();
    const CVector3f destPos =
        GetTranslation() + CVector3f(100.f * random.Float() - 50.f, 100.f * random.Float() - 50.f,
                                     100.f * random.Float() - 50.f);
    SetDestPos(destPos);
    break;
  }
  case kStateMsg_Update:
    ApproachDest(mgr);
    break;
  case kStateMsg_Deactivate:
    break;
  }
}

void CFlickerBatMP1::Patrol(CStateManager& mgr, EStateMsg msg, float arg) {
  CPatternedMP1::Patrol(mgr, msg, arg);
  BodyCtrl()->CommandMgr().DeliverTargetVector((mDestPos - GetTranslation()).AsNormalized());
}

void CFlickerBatMP1::Render(const CStateManager& mgr) const {
  if (!mWasInXray && mInLOS && (mState == kFBS_FadeIn || mState == kFBS_FadeOut)) {
    float strength = 0.f;
    switch (mState) {
    case kFBS_FadeIn:
      strength = 4.f * (mFadeRemTime - .75f);
      break;
    case kFBS_FadeOut:
      strength = 4.f * mFadeRemTime;
      break;
    }
    if (strength > 0.f && strength < 1.f) {
      strength = CMath::FastSinR(strength * CMath::skPi) * 0.3f;
      GameLogicMP1(mgr).DrawSpaceWarp(mgr, GetTranslation(), strength, false);
    }
  }

  CPatternedMP1::Render(mgr);
}

bool CFlickerBatMP1::InPosition(CStateManager& mgr, float p2) {
  const CVector3f aimPos = GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f);
  const CVector3f diff = aimPos - GetTranslation();
  return CVector3f::Dot(GetTransform().GetColumn(2), diff) > 0.f;
}

void CFlickerBatMP1::Attack(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    break;
  case kStateMsg_Update: {
    const CVector3f aimPos = GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f);
    const CVector3f translation = GetTranslation();
    const CVector3f dir = (aimPos - translation);
    BodyCtrl()->CommandMgr().DeliverCmd(
        CBCLocomotionCmdMP1(dir.AsNormalized(), CVector3f::skZeroVector, 1.f));
  } break;
  case kStateMsg_Deactivate:
    break;
  }
}
