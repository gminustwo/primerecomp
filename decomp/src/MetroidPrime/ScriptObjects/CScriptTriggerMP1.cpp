#include "MetroidPrime/ScriptObjects/CScriptTriggerMP1.hpp"

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CGameCameraMP1.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Weapons/CWeaponMP1.hpp"

void* CScriptTriggerMP1::TypesMatch(int type) const {
  if (type == kTI_CScriptTriggerMP1) {
    return const_cast< CScriptTriggerMP1* >(this);
  }
  return CActorMP1::TypesMatch(type);
}

CScriptTriggerMP1::CScriptTriggerMP1(const CEntityInfoMP1& info, const CVector3f& pos,
                                     const CAABox& bounds, const CDamageInfoMP1& damage,
                                     const CVector3f& forceField, uint triggerFlags,
                                     bool deactivateOnEntered, bool deactivateOnExited,
                                     bool pushWalkingPlayer, bool setVelocity)
: CActorMP1(info, CTransform4f::Translate(pos), CModelDataMP1(), CMaterialListMP1(kMT_Trigger),
            CActorParametersMP1(), kInvalidUniqueId)
, mDamageInfo(damage)
, mForceField(forceField)
, mForceMagnitude(forceField.Magnitude())
, mTriggerFlags(triggerFlags)
, mBounds(bounds)
, x26c_0_(false)
, mCameraInside(false)
, mDeactivateOnEntered(deactivateOnEntered)
, mDeactivateOnExited(deactivateOnExited)
, mPlayerInside(false)
, mPlayerDamaged(false)
, mPushWalkingPlayer(pushWalkingPlayer)
, mSetVelocity(setVelocity) {
  SetCallTouch(false);
  SetRenderActive(false);
}

CScriptTriggerMP1::~CScriptTriggerMP1() {
  for (auto it = mInhabitants.begin(); it != mInhabitants.end();) {
    it = mInhabitants.erase(it);
  }
  if ((mTriggerFlags & (kTFL_DetectMorphedPlayer | kTFL_DetectUnmorphedPlayer)) != 0) {
    mTriggerFlags &= ~(kTFL_DetectMorphedPlayer | kTFL_DetectUnmorphedPlayer);
    mTriggerFlags |= kTFL_DetectPlayer;
  }
}

void CScriptTriggerMP1::Touch(CActorMP1& other, CStateManager& mgr) {
  if (!GetActive() || other.GetMaterialList().HasMaterial(kMT_Trigger)) {
    return;
  }
  if (FindObject(other.GetUniqueId()) != nullptr) {
    return;
  }

  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  uint testFlags = kTFL_None;
  CPlayerMP1* const player = TCastToPtr< CPlayerMP1 >(other);
  if (player != nullptr) {
    if (mForceMagnitude > 0.f && (mTriggerFlags & kTFL_DetectPlayer) != 0) {
      if (logic.GetLastTriggerId() != kInvalidUniqueId) {
        return;
      }
      logic.SetLastTriggerId(GetUniqueId());
    }
    testFlags |= kTFL_DetectPlayer;
    if (player->GetMorphballTransitionState() == CPlayerMP1::kMS_Unmorphed) {
      testFlags |= kTFL_DetectUnmorphedPlayer;
    }
    if (player->GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed) {
      testFlags |= kTFL_DetectMorphedPlayer;
    }
    if (logic.GetPlayer()->IsMorphBallTransitioning()) {
      testFlags |= kTFL_DetectMorphingPlayer;
    }
  }
  if (TCastToPtr< CPatternedMP1 >(other) != nullptr) {
    testFlags |= kTFL_DetectAI;
  }
  if (TCastToPtr< CGameProjectileMP1 >(other) != nullptr) {
    testFlags |= kTFL_DetectProjectiles1 | kTFL_DetectProjectiles2 | kTFL_DetectProjectiles3 |
                 kTFL_DetectProjectiles4 | kTFL_DetectProjectiles5 | kTFL_DetectProjectiles6 |
                 kTFL_DetectProjectiles7;
  } else if (const CWeaponMP1* weapon = TCastToPtr< CWeaponMP1 >(other)) {
    if (weapon->HasAttrib(CWeaponMP1::kPA_Bombs)) {
      testFlags |= kTFL_DetectBombs;
    } else if (weapon->HasAttrib(CWeaponMP1::kPA_PowerBombs)) {
      testFlags |= kTFL_DetectPowerBombs;
    }
  }

  if ((testFlags & mTriggerFlags) == 0) {
    InhabitantRejected(other, mgr);
    return;
  }

  mInhabitants.push_back(CObjectTracker(other.GetUniqueId()));
  InhabitantAdded(other, mgr);
  if (player != nullptr && (testFlags & kTFL_DetectPlayer) != 0) {
    SetPlayerInside(mgr, true);
  }
  SendScriptMsgs(kSS_Entered, mgr, kSM_None);

  if (mDeactivateOnEntered) {
    logic.SendScriptMsg(GetUniqueId(), logic.GetEditorIdForUniqueId(GetUniqueId()), kSM_Deactivate,
                        kSS_Entered);
    if (other.HealthInfo(mgr) != nullptr && mDamageInfo.GetDamage() > 0.f) {
      logic.ApplyDamage(mgr, GetUniqueId(), other.GetUniqueId(), GetUniqueId(), mDamageInfo,
                        NStateManagerLogicDefaults::default_damage_filter(),
                        NStateManagerLogicDefaults::default_knockback_dir(),
                        rstl::optional_object< CVector3f >(), true);
    }
  }

  if ((mTriggerFlags & kTFL_KillOnEnter) != 0) {
    if (const CHealthInfoMP1* health = other.HealthInfo(mgr)) {
      static const CWeaponModeMP1 skKillMode(kWT_Power, false, false, true);
      const CDamageInfoMP1 damage(skKillMode, 10.f * health->GetHP(), 0.f, 0.f,
                                  CObjectId::Invalid(), 1.f, CDataEnumValue::Invalid(), false);
      logic.ApplyDamage(mgr, GetUniqueId(), other.GetUniqueId(), GetUniqueId(), damage,
                        NStateManagerLogicDefaults::default_damage_filter(),
                        NStateManagerLogicDefaults::default_knockback_dir(),
                        rstl::optional_object< CVector3f >(), true);
    }
  }
}

CScriptTriggerMP1::CObjectTracker* CScriptTriggerMP1::FindObject(TUniqueId id) {
  for (auto it = mInhabitants.begin(); it != mInhabitants.end(); ++it) {
    if (it->GetObjectId() == id) {
      return &*it;
    }
  }
  return nullptr;
}

void CScriptTriggerMP1::SetPlayerInside(CStateManager& mgr, bool inside) {
  if (mPlayerInside == inside) {
    return;
  }
  mPlayerInside = inside;
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CPlayerMP1* player = logic.GetPlayer();
  if (mPlayerDamaged) {
    player->PopSustainedDamage(mgr);
    mPlayerDamaged = false;
  }
  if (inside) {
    if (!(mDamageInfo.GetDamage() <= 0.f)) {
      const CDamageInfoMP1 none(CWeaponModeMP1(kWT_Power), 0.f, 0.f, 0.f, CObjectId::Invalid(), 1.f,
                                CDataEnumValue::Invalid(), true);
      const CDamageVulnerabilityMP1* vulnerability = player->GetDamageVulnerability(
          kInvalidUniqueId, CVector3f::skZeroVector, CVector3f::skUpVector, none);
      bool hurts = vulnerability->WeaponHurts(mDamageInfo.GetWeaponMode(),
                                              CDamageVulnerabilityMP1::kRD_No);
      if (mDamageInfo.GetWeaponMode().GetType() == kWT_Phazon &&
          logic.GetPlayerState()->HasPowerUp(CPlayerStateMP1::kIT_PhazonSuit)) {
        hurts = false;
      }
      if (hurts) {
        player->PushSustainedDamage(mgr);
        mPlayerDamaged = true;
      }
    }
  } else if (logic.GetLastTriggerId() == GetUniqueId()) {
    logic.SetLastTriggerId(kInvalidUniqueId);
  }
}

CAABox CScriptTriggerMP1::GetTriggerBoundsWR() const {
  return CAABox(GetTranslation() + mBounds.GetMinPoint(), GetTranslation() + mBounds.GetMaxPoint());
}

rstl::optional_object< CAABox > CScriptTriggerMP1::GetTouchBounds() const {
  if (GetActive()) {
    return GetTriggerBoundsWR();
  }
  return rstl::optional_object< CAABox >();
}

void CScriptTriggerMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender,
                                        CStateManager& mgr) {
  if (GetActive()) {
    if (msg == kSM_Deactivate) {
      for (auto it = mInhabitants.begin(); it != mInhabitants.end();) {
        it = mInhabitants.erase(it);
      }
      mCameraInside = false;
      SetPlayerInside(mgr, false);
    } else if (msg == kSM_Deleted) {
      SetPlayerInside(mgr, false);
    }
  }
  CActorMP1::AcceptScriptMsg(msg, sender, mgr);
}

void CScriptTriggerMP1::Think(float dt, CStateManager& mgr) {
  if (GetActive()) {
    UpdateInhabitants(mgr, dt);
  }
}

void CScriptTriggerMP1::UpdateInhabitants(CStateManager& mgr, float dt) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  bool sendInside = false;
  bool sendExited = false;
  rstl::optional_object< CDamageInfoMP1 > timedDamage;
  for (auto it = mInhabitants.begin(); it != mInhabitants.end();) {
    auto next = it;
    ++next;
    CActorMP1* actor = TCastToPtr< CActorMP1 >(logic.ObjectById(it->GetObjectId()));
    const TUniqueId id = it->GetObjectId();
    if (actor == nullptr) {
      mInhabitants.erase(it);
      if (id == logic.GetPlayer()->GetUniqueId()) {
        SetPlayerInside(mgr, false);
      }
      it = next;
      continue;
    }

    bool detected = true;
    if (id == logic.GetPlayer()->GetUniqueId() && (mTriggerFlags & kTFL_DetectPlayer) == 0) {
      switch (logic.GetPlayer()->GetMorphballTransitionState()) {
      case CPlayerMP1::kMS_Unmorphed:
        detected = (mTriggerFlags & kTFL_DetectMorphedPlayer) == 0;
        break;
      case CPlayerMP1::kMS_Morphed:
        detected = (mTriggerFlags & kTFL_DetectUnmorphedPlayer) == 0;
        break;
      case CPlayerMP1::kMS_Morphing:
      case CPlayerMP1::kMS_Unmorphing:
        detected = (mTriggerFlags & kTFL_DetectMorphingPlayer) != 0;
        break;
      }
    }
    if (!detected) {
      mInhabitants.erase(it);
      SetPlayerInside(mgr, false);
      InhabitantExited(*actor, mgr);
      sendExited = true;
      it = next;
      continue;
    }

    const rstl::optional_object< CAABox > bounds = GetTouchBounds();
    const rstl::optional_object< CAABox > actorBounds = actor->GetTouchBounds();
    if (bounds.valid() && actorBounds.valid() && bounds->DoBoundsOverlap(*actorBounds)) {
      InhabitantIdle(*actor, mgr);
      if (actor->HealthInfo(mgr) != nullptr && mDamageInfo.GetDamage() > 0.f) {
        if (!timedDamage.valid()) {
          timedDamage = mDamageInfo.MakeScaledForTime(dt);
        }
        logic.ApplyDamage(mgr, GetUniqueId(), actor->GetUniqueId(), GetUniqueId(), *timedDamage,
                          NStateManagerLogicDefaults::default_damage_filter(),
                          NStateManagerLogicDefaults::default_knockback_dir(),
                          rstl::optional_object< CVector3f >(), false);
      }
      if (mForceMagnitude > 0.f) {
        const CPlayerMP1* player =
            mPushWalkingPlayer ? nullptr : TCastToPtr< CPlayerMP1 >(actor);
        if (player == nullptr ||
            player->GetMorphballTransitionState() != CPlayerMP1::kMS_Unmorphed ||
            player->GetPlayerMovementState() != NPlayer::kMS_OnGround) {
          if (CPhysicsActorMP1* physicsActor = TCastToPtr< CPhysicsActorMP1 >(actor)) {
            if (mSetVelocity) {
              physicsActor->Stop(mgr);
              physicsActor->SetVelocityWR(mgr, mForceField);
            } else {
              float factor = 1.f;
              if ((mTriggerFlags & kTFL_UseBooleanIntersection) != 0) {
                factor = bounds->GetBooleanIntersection(*actorBounds).GetVolume() /
                         actorBounds->GetVolume();
              }
              const CVector3f force = factor * mForceField;
              if ((mTriggerFlags & kTFL_UseCollisionImpulses) != 0) {
                // The force was made for 60 frames a second.
                physicsActor->ApplyImpulseWR(mgr, dt * 60.f * force, CAxisAngle::ZeroRotation());
                physicsActor->UseCollisionImpulses(mgr);
              } else {
                physicsActor->ApplyForceWR(mgr, force, CAxisAngle::ZeroRotation());
              }
            }
          }
        }
      }
      sendInside = true;
    } else {
      const TUniqueId exited = it->GetObjectId();
      mInhabitants.erase(it);
      if (exited == logic.GetPlayer()->GetUniqueId()) {
        SetPlayerInside(mgr, false);
      }
      InhabitantExited(*actor, mgr);
      sendExited = true;
    }
    it = next;
  }

  if (sendInside) {
    SendScriptMsgs(kSS_Inside, mgr, kSM_None);
  }
  if (sendExited) {
    SendScriptMsgs(kSS_Exited, mgr, kSM_None);
    if (mDeactivateOnExited) {
      logic.SendScriptMsg(GetUniqueId(), logic.GetEditorIdForUniqueId(GetUniqueId()),
                          kSM_Deactivate, kSS_Exited);
    }
  }
}

void CScriptTriggerMP1::TestCameraPosition(CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }
  if ((mTriggerFlags & kTFL_DetectCamera) != 0 || x26c_0_) {
    CGameCameraMP1& camera = GameLogicMP1(mgr).GetCameraManager()->CurrentCamera(mgr);
    const CVector3f position = camera.GetTranslation();
    const bool inside = GetTriggerBoundsWR().PointInside(position);
    if (mCameraInside) {
      if (inside) {
        if ((mTriggerFlags & kTFL_DetectCamera) != 0) {
          InhabitantIdle(camera, mgr);
          SendScriptMsgs(kSS_Inside, mgr, kSM_None);
        }
      } else {
        mCameraInside = false;
        if ((mTriggerFlags & kTFL_DetectCamera) != 0) {
          InhabitantExited(camera, mgr);
          SendScriptMsgs(kSS_Exited, mgr, kSM_None);
          if (mDeactivateOnExited) {
            CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
            logic.SendScriptMsg(GetUniqueId(), logic.GetEditorIdForUniqueId(GetUniqueId()),
                                kSM_Deactivate, kSS_Exited);
          }
        }
      }
    } else if (inside) {
      mCameraInside = true;
      if ((mTriggerFlags & kTFL_DetectCamera) != 0) {
        InhabitantAdded(camera, mgr);
        SendScriptMsgs(kSS_Entered, mgr, kSM_None);
      }
    }
  }
  TestCameraPositionImpl(mgr);
}

CScriptTriggerMP1::TInhabitants& CScriptTriggerMP1::GetInhabitants() { return mInhabitants; }

const CScriptTriggerMP1::TInhabitants& CScriptTriggerMP1::GetInhabitants() const {
  return mInhabitants;
}

void CScriptTriggerMP1::InhabitantAdded(CActorMP1& actor, CStateManager& mgr) {}

void CScriptTriggerMP1::InhabitantIdle(CActorMP1& actor, CStateManager& mgr) {}

void CScriptTriggerMP1::InhabitantExited(CActorMP1& actor, CStateManager& mgr) {}

void CScriptTriggerMP1::InhabitantRejected(CActorMP1& actor, CStateManager& mgr) {}

void CScriptTriggerMP1::TestCameraPositionImpl(CStateManager& mgr) {}
