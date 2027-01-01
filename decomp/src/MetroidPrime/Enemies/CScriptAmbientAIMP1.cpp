#include "MetroidPrime/Enemies/CScriptAmbientAIMP1.hpp"

#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Animation/CharacterCommon.hpp"
#include "Kyoto/CRandom16.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/GameObjectSmallListsMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptObjects/CScriptEffectMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/TMP1ObjectIterator.hpp"

#include <float.h>

CScriptAmbientAIMP1::CScriptAmbientAIMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& model,
                                         const CAABox& box, const CMaterialListMP1& materials, float mass,
                                         const CHealthInfoMP1& health, const CDamageVulnerabilityMP1& vulnerability,
                                         const CActorParametersMP1& actor, float alertRange, float impactRange,
                                         int alertAnim, int impactAnim)
: CPhysicsActorMP1(info, xf, model, materials, box, SMoverData(mass), actor, 0.3f, 0.1f)
, mInitialHealth(health)
, mHealth(health)
, mVulnerability(vulnerability)
, mAnimState(kAS_Ready)
, mAlertRange(alertRange)
, mImpactRange(impactRange)
, mCurrentAnim(HasModelData() ? GetModelData()->GetAnimationData()->GetCurrentAnimation() : -1)
, mAlertAnim(alertAnim)
, mImpactAnim(impactAnim)
, mDead(false)
, mAnimating(false) {
  if (HasAnimation()) {
    AnimationData()->SetIsAnimating(true);
  }
}

void* CScriptAmbientAIMP1::TypesMatch(int type) const {
  if (type == kTI_CScriptAmbientAIMP1) {
    return const_cast< CScriptAmbientAIMP1* >(this);
  }
  return CPhysicsActorMP1::TypesMatch(type);
}

CHealthInfoMP1* CScriptAmbientAIMP1::HealthInfo(CStateManager& mgr) { return &mHealth; }

const CDamageVulnerabilityMP1* CScriptAmbientAIMP1::GetDamageVulnerability() const { return &mVulnerability; }

void CScriptAmbientAIMP1::Touch(CActorMP1& other, CStateManager& mgr) {}

rstl::optional_object< CAABox > CScriptAmbientAIMP1::GetTouchBounds() const {
  if (GetActive()) {
    return GetBoundingBox();
  }
  return rstl::optional_object< CAABox >();
}

void CScriptAmbientAIMP1::RandomizePlayback(CStateManager& mgr) {
  if (HasModelData()) {
    CAnimDataMP1* const anim = ModelData()->AnimationData();
    anim->MultiplyPlaybackRate(Area()->Random().Float() * 0.4f + 0.8f);
  }
}

void CScriptAmbientAIMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }
  if (HasAnimation()) {
    const bool timeRemaining = GetAnimationData()->IsAnimTimeRemaining(dt - FLT_EPSILON);
    const bool looping = HasModelData() ? GetModelData()->GetIsLoop() : false;
    if (timeRemaining || looping) {
      mAnimating = true;
      const CAdvancementDeltas deltas = UpdateAnimation(dt, mgr, true);
      MoveToOR(mgr, deltas.mPosDelta, dt);
      RotateToOR(mgr, deltas.mRotDelta, dt);
    }
    if (!timeRemaining && mAnimating && !looping) {
      SendScriptMsgs(kSS_MaxReached, mgr, kSM_None);
      mAnimating = false;
    }
  }

  const CPlayerMP1* const player = GameLogicMP1(mgr).GetPlayer();
  const CVector3f alertPos = player->GetTranslation();
  const bool inAlertRange = (alertPos - GetTranslation()).Magnitude() < mAlertRange;
  const CVector3f impactPos = player->GetTranslation();
  const bool inImpactRange = (impactPos - GetTranslation()).Magnitude() < mImpactRange;
  switch (mAnimState) {
  case kAS_Ready:
    if (inAlertRange) {
      mAnimState = kAS_Alert;
      if (HasModelData()) {
        AnimationData()->SetAnimation(CAnimPlaybackParmsMP1(mAlertAnim, CAnimPlaybackParmsMP1::kL_Yes, false));
        RandomizePlayback(mgr);
      }
    }
    break;
  case kAS_Alert:
    if (!inAlertRange) {
      mAnimState = kAS_Ready;
      if (HasModelData()) {
        AnimationData()->SetAnimation(CAnimPlaybackParmsMP1(mCurrentAnim, CAnimPlaybackParmsMP1::kL_Yes, false));
        RandomizePlayback(mgr);
      }
    } else if (inImpactRange) {
      SendDeadScriptMsgs(mgr);
      StopLoopedSounds();
      SetActive(false);
    }
    break;
  case kAS_Impact:
    if (!mAnimating) {
      mAnimState = kAS_Ready;
      if (HasModelData()) {
        AnimationData()->SetAnimation(CAnimPlaybackParmsMP1(mCurrentAnim, CAnimPlaybackParmsMP1::kL_Yes, false));
        RandomizePlayback(mgr);
      }
    }
    break;
  }

  if (!mDead && HealthInfo(mgr)->GetHP() <= 0.f) {
    mDead = true;
    SendDeadScriptMsgs(mgr);
    StopLoopedSounds();
    SetActive(false);
  }
}

void CScriptAmbientAIMP1::SendDeadScriptMsgs(CStateManager& mgr) {
  if (CanActivateDeathEffects(mgr)) {
    SendScriptMsgs(kSS_Dead, mgr, kSM_None);
    return;
  }
  // Everything but the effects
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const NScriptMsg::EScriptEvent event = TranslateScriptStateToEvent(kSS_Dead, true);
  for (const SConnection& connection : GetConnectionList()) {
    if (connection.mEvent == event &&
        TCastToConstPtr< CScriptEffectMP1 >(logic.GetObjectById(logic.GetIdForScript(connection.GetTarget()))) ==
            nullptr) {
      GetOwnerGOC()->TranslateAndSendScriptMessagesForConnection(connection, mgr, kSM_None);
    }
  }
}

void CScriptAmbientAIMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  switch (msg) {
  case kSM_Reset:
    if (!GetActive()) {
      SetActive(true);
    }
    mAnimState = kAS_Ready;
    if (HasModelData()) {
      AnimationData()->SetAnimation(CAnimPlaybackParmsMP1(mCurrentAnim, CAnimPlaybackParmsMP1::kL_Yes, false));
      RandomizePlayback(mgr);
    }
    mDead = false;
    mHealth = mInitialHealth;
    break;
  case kSM_InitializedInArea: {
    const rstl::pair< float, int > alert = AnimationData()->FindBestPASAnimation(
        CPASAnimParmData(pas::kAS_Taunt, CPASAnimParm::FromEnum(1)), -1);
    if (alert.second != -1) {
      mAlertAnim = alert.second;
    }
    const rstl::pair< float, int > impact = AnimationData()->FindBestPASAnimation(
        CPASAnimParmData(pas::kAS_Death, CPASAnimParm::FromEnum(0)), -1);
    if (impact.second != -1) {
      mImpactAnim = impact.second;
    }
    RandomizePlayback(mgr);
    break;
  }
  case kSM_Damage:
    if (GetActive()) {
      mAnimState = kAS_Impact;
      if (HasModelData()) {
        AnimationData()->SetAnimation(CAnimPlaybackParmsMP1(mImpactAnim, CAnimPlaybackParmsMP1::kL_No, false));
        RandomizePlayback(mgr);
      }
    }
    break;
  default:
    break;
  }
  CPhysicsActorMP1::AcceptScriptMsg(msg, sender, mgr);
}

// Not when more than three others in the area still show theirs.
bool CScriptAmbientAIMP1::CanActivateDeathEffects(const CStateManager& mgr) const {
  int count = 0;
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  for (TMP1ObjectIterator< TPhysicsActorMP1List > it(logic.GetGameObjectSmallList(kGOL_PhysicsActor));
       IMP1EntityBaseGOC* const object = it.Next();) {
    const CScriptAmbientAIMP1* const other = TCastToConstPtr< CScriptAmbientAIMP1 >(object->GetEntityMP1());
    if (other == nullptr || other == this || !other->mDead || other->GetAreaId() != GetAreaId()) {
      continue;
    }
    const auto& connections = other->GetConnectionList();
    for (auto connection = connections.begin(); connection != connections.end(); ++connection) {
      if (!(connection->mEvent == TranslateScriptStateToEvent(kSS_Dead, true))) {
        continue;
      }
      const CScriptEffectMP1* const effect = TCastToConstPtr< CScriptEffectMP1 >(
          logic.GetObjectById(logic.GetIdForScript(connection->GetTarget())));
      if (effect != nullptr && effect->GetActive() && !effect->IsSystemDeletable()) {
        ++count;
        break;
      }
    }
    if (count > 3) {
      return false;
    }
  }
  return true;
}
