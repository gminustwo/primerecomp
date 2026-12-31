#include "MetroidPrime/Components/CContextInteractionGOC.hpp"

#include "Kyoto/Animation/CAnimTypes.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/FastSqrt.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/Components/CActorCollisionGOC.hpp"
#include "MetroidPrime/Components/CCreatureBaseGOC.hpp"
#include "MetroidPrime/Components/CTouchableTriggerGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/FSM/CFSMObject.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachine.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorTriggerWithIntegerData.hpp"
#include "MetroidPrime/GameObjectSmallLists.hpp"
#include "MetroidPrime/IGameObjectSmallList.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCRC32ActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCRC32EventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContextInteraction.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContextInteractionAnimation.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIntActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/STypedefInterfaceProperties.hpp"
#include "float.h"
#include "libm.h"
#include "rstl/algorithm.hpp"

static const NScriptMsg::EScriptAction skSA_StartInteraction = {0xc2f54cfd};
static const NScriptMsg::EScriptAction skSA_FinishInteraction_Success = {0x508f9606};
static const NScriptMsg::EScriptAction skSA_FinishInteraction_Fail = {0x3034596c};
static const NScriptMsg::EScriptAction skSA_FinishInteraction_Cancel = {0x02793a43};
static const NScriptMsg::EScriptAction skSA_NotifyPlayerEntered = {0xfe479486};
static const NScriptMsg::EScriptAction skSA_NotifyPlayerExited = {0xa4880aae};
static const NScriptMsg::EScriptAction skSA_NotifyPlayerEnteredLocked = {0xc664b85d};
static const NScriptMsg::EScriptAction skSA_NotifyPlayerExitedLocked = {0x3c66b879};
static const NScriptMsg::EScriptAction skSA_NotifyInteractionAttemptSucceeded = {0x6ce753ee};
static const NScriptMsg::EScriptAction skSA_NotifyInteractionAttemptFailed = {0xc11c4e89};

// The names of the events and links are guesses.
static const NScriptMsg::EScriptEvent skInteractionStarted = {0x962f96dd};
static const NScriptMsg::EScriptEvent skInteractionSucceeded = {0x4d96a6df};
static const NScriptMsg::EScriptEvent skInteractionCanceled = {0x93ab77ee};
static const NScriptMsg::EScriptEvent skInteractionFailed = {0x62fb8067};
static const NScriptMsg::EScriptEvent skPlayerEntered = {0xce129354};
static const NScriptMsg::EScriptEvent skPlayerExited = {0xa94dae0a};
static const NScriptMsg::EScriptEvent skPlayerEnteredLocked = {0x896a0ddc};
static const NScriptMsg::EScriptEvent skPlayerExitedLocked = {0x7bafc3d3};
static const NScriptMsg::EScriptEvent skLocked = {0x4ec8bed7};
static const NScriptMsg::EScriptEvent skUnlocked = {0xa65d35a8};
static const NScriptMsg::EScriptEvent skAttemptSucceeded = {0x82271a87};
static const NScriptMsg::EScriptEvent skAttemptFailed = {0xf75a5231};
static const NScriptMsg::EScriptEvent skContextInteractionEvent = {0x4b387383};
static const NScriptMsg::EScriptLink skTrigger = {0x480b45e0};
static const NScriptMsg::EScriptLink skTarget = {0x3077aa4d};

// Of the state machine's triggers, the ones that wait for an action sent to this component.
static const CStringCRC32 skReceivedInteractionAction = CStringCRC32(0x59f83e2fu);

static void CollectInteractionActions(const CFiniteStateMachine* machine, rstl::vector< int >& actions) {
  if (machine == nullptr) {
    return;
  }
  for (const CFSMSubFlowObject& subFlow : machine->GetSubFlows()) {
    CollectInteractionActions(subFlow.GetSubFlow(), actions);
  }
  for (const CFSMTriggerObject& trigger : machine->GetTriggers()) {
    if (!(trigger.GetNameCRC() == skReceivedInteractionAction)) {
      continue;
    }
    if (const SLdrFSMEditorTriggerWithIntegerData* const data =
            SLdrFSMEditorTriggerWithIntegerData::GetProperties(trigger.GetProperties())) {
      const int action = data->mValue;
      if (rstl::find(actions.begin(), actions.end(), action) == actions.end()) {
        MakeRoomForOne(actions);
        actions.push_back(action);
      }
    }
  }
}

COMPONENT_CASTS_SOURCE(CContextInteractionGOC, 0x59cfbbd7)

COMPONENT_TYPE_SOURCE(CContextInteractionGOC, 0x59cfbbd7)

COMPONENT_INTERFACE_SOURCE(CContextInteractionGOC, 0x59cfbbd7)

void CContextInteractionGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x2793a43:
    OnAction_FinishInteraction_Cancel(mgr, msg);
    break;
  case 0x3034596c:
    OnAction_FinishInteraction_Fail(mgr, msg);
    break;
  case 0x3c66b879:
    OnAction_NotifyPlayerExitedLocked(mgr, msg);
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 0x508f9606:
    OnAction_FinishInteraction_Success(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x6ce753ee:
    OnAction_NotifyInteractionAttemptSucceeded(mgr, msg);
    break;
  case 0x74a832f0:
    OnAction_Reset(mgr, msg);
    break;
  case 0x7f7c024a:
    OnAction_ContextInteractionAction(mgr, msg, PayloadOf< SLdrCRC32ActionPayload >(msg));
    break;
  case 0x8f7ff5c0:
    OnAction_Lock(mgr, msg);
    break;
  case 0xa4880aae:
    OnAction_NotifyPlayerExited(mgr, msg);
    break;
  case 0xb59a55a4:
    OnAction_GenericContextInteractionAction(mgr, msg, PayloadOf< SLdrIntActionPayload >(msg));
    break;
  case 0xb7d6330a:
    OnAction_Unlock(mgr, msg);
    break;
  case 0xc11c4e89:
    OnAction_NotifyInteractionAttemptFailed(mgr, msg);
    break;
  case 0xc2f54cfd:
    OnAction_StartInteraction(mgr, msg);
    break;
  case 0xc664b85d:
    OnAction_NotifyPlayerEnteredLocked(mgr, msg);
    break;
  case 0xfe479486:
    OnAction_NotifyPlayerEntered(mgr, msg);
    break;
  }
}

void CContextInteractionGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->AfterThink().Connect(mAfterThinkSlot);
}

void CContextInteractionGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mInteractorAddedSlot.reset();
  mInteractorRemovedSlot.reset();
  mAfterThinkSlot.Disconnect();
}

void CContextInteractionGOC::OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg) {
  mInteracting = false;
  mInteractionGridPhase = 0.f;
  mResult = kIR_None;
  mLastGenericActions.clear();
  x114_ = 0;
  mLocked = Properties< SLdrContextInteraction >().x12a_;
  mGenericActions.clear();
  SetupIdealTransformAndTriggerBounds(mgr);
  ClearReceivedActions();
}

void CContextInteractionGOC::OnAction_StartInteraction(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mResult = kIR_None;
    QueueScriptMsgs(skInteractionStarted, mgr);
  }
}

void CContextInteractionGOC::OnAction_FinishInteraction_Success(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mInteracting = false;
    mResult = kIR_Success;
    QueueScriptMsgs(skInteractionSucceeded, mgr);
  }
}

void CContextInteractionGOC::OnAction_FinishInteraction_Fail(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mInteracting = false;
    mResult = kIR_Fail;
    QueueScriptMsgs(skInteractionFailed, mgr);
  }
}

void CContextInteractionGOC::OnAction_FinishInteraction_Cancel(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mInteracting = false;
    mResult = kIR_Cancel;
    QueueScriptMsgs(skInteractionCanceled, mgr);
  }
}

void CContextInteractionGOC::OnAction_NotifyPlayerEntered(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    QueueScriptMsgs(skPlayerEntered, mgr);
  }
}

void CContextInteractionGOC::OnAction_NotifyPlayerExited(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    QueueScriptMsgs(skPlayerExited, mgr);
  }
}

void CContextInteractionGOC::OnAction_NotifyPlayerEnteredLocked(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    QueueScriptMsgs(skPlayerEnteredLocked, mgr);
  }
}

void CContextInteractionGOC::OnAction_NotifyPlayerExitedLocked(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    QueueScriptMsgs(skPlayerExitedLocked, mgr);
  }
}

void CContextInteractionGOC::OnAction_NotifyInteractionAttemptSucceeded(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    QueueScriptMsgs(skAttemptSucceeded, mgr);
  }
}

void CContextInteractionGOC::OnAction_NotifyInteractionAttemptFailed(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    QueueScriptMsgs(skAttemptFailed, mgr);
  }
}

void CContextInteractionGOC::OnAction_Lock(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && !mLocked) {
    mLocked = true;
    QueueScriptMsgs(skLocked, mgr);
  }
}

void CContextInteractionGOC::OnAction_Unlock(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && mLocked) {
    mLocked = false;
    QueueScriptMsgs(skUnlocked, mgr);
  }
}

void CContextInteractionGOC::OnAction_GenericContextInteractionAction(CStateManager& mgr, const CScriptMsg& msg,
                                                                      const SLdrIntActionPayload& payload) {
  if (IsReallyActive()) {
    mGenericActions.push_back(int(payload.x8_));
  }
}

void CContextInteractionGOC::OnAction_ContextInteractionAction(CStateManager& mgr, const CScriptMsg& msg,
                                                               const SLdrCRC32ActionPayload& payload) {
  if (IsReallyActive()) {
    const auto it = rstl::find(mActionIds.begin(), mActionIds.end(), int(payload.x8_.GetValue()));
    if (it != mActionIds.end()) {
      mActions.set(it - mActionIds.begin(), true);
    }
  }
}

NScriptMsg::EScriptAction CContextInteractionGOC::GetInteractionAttemptSucceededAction() {
  return skSA_NotifyInteractionAttemptSucceeded;
}

NScriptMsg::EScriptAction CContextInteractionGOC::GetInteractionAttemptFailedAction() {
  return skSA_NotifyInteractionAttemptFailed;
}

NScriptMsg::EScriptAction CContextInteractionGOC::GetInteractionStartAction() {
  return skSA_StartInteraction;
}

NScriptMsg::EScriptAction CContextInteractionGOC::GetInteractionFinishInteractionSuccess() {
  return skSA_FinishInteraction_Success;
}

NScriptMsg::EScriptAction CContextInteractionGOC::GetInteractionFinishInteractionFail() {
  return skSA_FinishInteraction_Fail;
}

NScriptMsg::EScriptAction CContextInteractionGOC::GetInteractionFinishInteractionCancel() {
  return skSA_FinishInteraction_Cancel;
}

NScriptMsg::EScriptAction CContextInteractionGOC::GetPlayerEnteredAction() {
  return skSA_NotifyPlayerEntered;
}

NScriptMsg::EScriptAction CContextInteractionGOC::GetPlayerExitedAction() {
  return skSA_NotifyPlayerExited;
}

NScriptMsg::EScriptAction CContextInteractionGOC::GetPlayerEnteredLockedAction() {
  return skSA_NotifyPlayerEnteredLocked;
}

NScriptMsg::EScriptAction CContextInteractionGOC::GetPlayerExitedLockedAction() {
  return skSA_NotifyPlayerExitedLocked;
}

CContextInteractionGOC::CContextInteractionGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mAfterThinkSlot(this, &CContextInteractionGOC::AfterThink)
, mTriggerId(kInvalidUniqueId)
, mInteractionGridPhase(0.f)
, mResult(kIR_None)
, mMountState(0)
, mInteracting(false)
, mLocked(Properties< SLdrContextInteraction >().x12a_)
, x114_(0)
, mPlayerInside(kPI_No)
, mYaw(0.f)
, mTargetTransform(CTransform4f::skIdentity) {}

void CContextInteractionGOC::AfterThink(CStateManager& mgr, float dt) {
  mLastGenericActions = mGenericActions;
  mGenericActions.clear();
  mLastActions = mActions;
  mActions.clear();
  mActions.resize(mActionIds.size(), false);
}

CContextInteractionGOC::~CContextInteractionGOC() {}

void CContextInteractionGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  mTriggerId = FindLinkedObject(mgr.GetObjectManager(), skTrigger);
  if (CTouchableTriggerGOC* const trigger =
          CTouchableTriggerGOC::CastToPtr(mgr.ObjectManager().ComponentById(mTriggerId))) {
    mInteractorAddedSlot = trigger->AddObjectAddedCallback({this, &CContextInteractionGOC::InteractorAdded});
    mInteractorRemovedSlot = trigger->AddObjectRemovedCallback({this, &CContextInteractionGOC::InteractorRemoved});
  }
  if (Properties< SLdrContextInteraction >().xf8_ != CObjectId::Invalid()) {
    mPlayerExternalSubFlow.assign(gpResourceStore->GetObj(
        CObjectTag('FSMC', Properties< SLdrContextInteraction >().xf8_, CObjectId::Invalid(), nullptr)));
    mPlayerExternalSubFlow->Lock();
    TToken< CFiniteStateMachine > machine(*mPlayerExternalSubFlow);
    CollectInteractionActions(machine.GetT(), mActionIds);
  }
  ClearReceivedActions();
}

void CContextInteractionGOC::InteractorAdded(CStateManager& mgr, const TUniqueId& id, CTouchableTriggerGOC& trigger) {}

void CContextInteractionGOC::InteractorRemoved(CStateManager& mgr, const TUniqueId& id, CTouchableTriggerGOC& trigger) {
  NotifyPlayerOutside(mgr);
}

void CContextInteractionGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (const CEntityGOC* const target = CEntityGOC::CastToPtr(
          mgr.ObjectManager().ComponentById(FindLinkedObject(mgr.GetObjectManager(), skTarget)))) {
    mTargetTransform = target->Placement().mTransform;
  }
  SetupFromScriptData(mgr);
}

void CContextInteractionGOC::SetupFromScriptData(CStateManager& mgr) {
  if (IsReallyActive()) {
    SetupIdealTransformAndTriggerBounds(mgr);
  }
  mLocked = Properties< SLdrContextInteraction >().x12a_;
}

void CContextInteractionGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetupIdealTransformAndTriggerBounds(mgr);
  }
}

void CContextInteractionGOC::SetupIdealTransformAndTriggerBounds(CStateManager& mgr) {
  SetupIdealTransform(mgr);
  SetupTriggerBounds(mgr);
}

const rstl::optional_object< CToken >& CContextInteractionGOC::GetPlayerExternalSubFlowToken() const {
  return mPlayerExternalSubFlow;
}

float CContextInteractionGOC::GetInteractionFacingThresholdCosine() const {
  return AsReal(Properties< SLdrContextInteraction >().x120_);
}

CVector3f CContextInteractionGOC::GetIdealFacingDirection() const {
  return mIdealTransform.valid() ? mIdealTransform->GetColumn(2) : CVector3f::skForwardVector;
}

CVector3f CContextInteractionGOC::GetIdealPosition() const {
  return mIdealTransform.valid() ? mIdealTransform->GetTranslation() : CVector3f::skZeroVector;
}

CTransform4f CContextInteractionGOC::GetIdealTransform() const {
  return mIdealTransform.valid() ? *mIdealTransform : CTransform4f::skIdentity;
}

CContextInteractionGOC::EInteractionResult CContextInteractionGOC::GetInteractionResult() const {
  return mResult;
}

int CContextInteractionGOC::GetInteractionMountState() const {
  return mMountState;
}

bool CContextInteractionGOC::GetGenericActionReceived(int action) const {
  return rstl::find(mLastGenericActions.begin(), mLastGenericActions.end(), action) != mLastGenericActions.end();
}

bool CContextInteractionGOC::GetReceivedContextInteractionAction(uint action) const {
  const auto it = rstl::find(mActionIds.begin(), mActionIds.end(), int(action));
  return it != mActionIds.end() && mLastActions[it - mActionIds.begin()];
}

bool CContextInteractionGOC::GetStartWithoutButtonPress() const {
  return Properties< SLdrContextInteraction >().x12d_;
}

void CContextInteractionGOC::SetupPlayerForInteraction(CStateManager& mgr) {
  if (!mIdealTransform.valid()) {
    return;
  }
  SetupIdealTransformAndTriggerBounds(mgr);
  if (!mInteracting) {
    mInteracting = true;
    QueueScriptMsgs(skAttemptSucceeded, mgr);
    NEntityUtils::PlaySoundByObjectId(*EntityGOC(), Properties< SLdrContextInteraction >().x108_, 1.f, 0.f);
    if (Properties< SLdrContextInteraction >().x12b_) {
      YawInteractionTowardsPlayer(mgr);
    }
    mResult = kIR_None;
  }
  if (mgr.GameData()->Player() != nullptr) {
    mMountState = 6;
  }
}

void CContextInteractionGOC::YawInteractionTowardsPlayer(CStateManager& mgr) {
  const CEntityGOC* const player = mgr.GameData()->Player();
  if (player == nullptr) {
    return;
  }
  const TUniqueId id = FindLinkedObject_if(mgr.GetObjectManager(), skTarget, NGOCUtils::CIsActiveGOCPredicate());
  CEntityGOC* const target = CEntityGOC::CastToPtr(mgr.ObjectManager().ComponentById(id));
  if (target == nullptr) {
    return;
  }
  CVector3f direction = player->Placement().mTranslation - target->Placement().mTranslation;
  const CVector3f up = mTargetTransform.GetColumn(1);
  direction = direction - up * CVector3f::Dot(direction, up);
  if (!direction.IsNormalizable()) {
    return;
  }
  const float squared = direction.MagSquared();
  direction = direction * (squared > FLT_EPSILON ? FastInvSqrtF(squared) : 0.f);
  const float turns =
      float(acos(double(CVector3f::Dot(direction, mTargetTransform.GetColumn(2))))) * (0.5f / 3.1415927f);
  const float angle = CVector3f::Dot(mTargetTransform.GetColumn(0), direction) >= 0.f ? turns * 360.f : turns * -360.f;
  mYaw =
      CMath::Clamp(-Properties< SLdrContextInteraction >().x124_, angle, Properties< SLdrContextInteraction >().x124_);
  TurnTarget(mgr, *target);
}

void CContextInteractionGOC::ForceMount(CStateManager& mgr) {}

void CContextInteractionGOC::DismountPerch(CStateManager& mgr) {}

void CContextInteractionGOC::BeginMountingIfReady(CStateManager& mgr) {}

void CContextInteractionGOC::BeginDismountingIfReady(CStateManager& mgr) {
  if (mMountState != 6) {
    mMountState = 5;
  }
}

bool CContextInteractionGOC::CanYawInteraction(CStateManager& mgr, float angle) const {
  const SLdrContextInteraction& data = Properties< SLdrContextInteraction >();
  if (!data.x12c_) {
    return true;
  }
  return angle > 0.f ? mYaw < data.x124_ : mYaw > -data.x124_;
}

bool CContextInteractionGOC::HasYawInteraction() const {
  const SLdrContextInteraction& data = Properties< SLdrContextInteraction >();
  return !data.x12c_ || data.x124_ > 0.f;
}

void CContextInteractionGOC::YawInteraction(CStateManager& mgr, float angle) {
  const TUniqueId id = FindLinkedObject_if(mgr.GetObjectManager(), skTarget, NGOCUtils::CIsActiveGOCPredicate());
  CEntityGOC* const target = CEntityGOC::CastToPtr(mgr.ObjectManager().ComponentById(id));
  if (target == nullptr) {
    return;
  }
  mYaw += angle;
  const SLdrContextInteraction& data = Properties< SLdrContextInteraction >();
  if (data.x12c_) {
    mYaw = CMath::Clamp(-data.x124_, mYaw, data.x124_);
  }
  TurnTarget(mgr, *target);
}

CPhysicsObject* CContextInteractionGOC::PhysicsObject(CStateManager& mgr) {
  return const_cast< CPhysicsObject* >(GetPhysicsObject(mgr));
}

const CPhysicsObject* CContextInteractionGOC::GetPhysicsObject(const CStateManager& mgr) const {
  const CStateManagerObject& objects = mgr.GetObjectManager();
  const TUniqueId id = FindLinkedObject_if(objects, skTarget, NGOCUtils::CIsActiveGOCPredicate());
  if (const CEntityGOC* const target = CEntityGOC::CastToConstPtr(objects.GetComponentById(id))) {
    if (const CActorCollisionGOC* const collision = CActorCollisionGOC::CastToConstPtr(objects.GetComponentById(
            target->GetFirstComponentByInterfaceType(objects, EComponentInterfaceType(0x0fbbdacd))))) {
      if (const CPhysicsObject* const object = collision->CActorCollisionGOC::GetPhysicsObject(mgr)) {
        return object;
      }
    }
  }
  return nullptr;
}

void CContextInteractionGOC::NotifyPlayerInside(CStateManager& mgr) {
  if (mPlayerInside != kPI_Yes) {
    QueueScriptMsgs(skPlayerEntered, mgr);
    mPlayerInside = kPI_Yes;
  }
}

void CContextInteractionGOC::NotifyPlayerInsideLocked(CStateManager& mgr) {
  if (mPlayerInside != kPI_YesLocked) {
    QueueScriptMsgs(skPlayerEnteredLocked, mgr);
    mPlayerInside = kPI_YesLocked;
  }
}

void CContextInteractionGOC::NotifyPlayerOutside(CStateManager& mgr) {
  if (mPlayerInside != kPI_No) {
    QueueScriptMsgs(mPlayerInside == kPI_Yes ? skPlayerExited : skPlayerExitedLocked, mgr);
    mPlayerInside = kPI_No;
  }
}

void CContextInteractionGOC::NotifyGenericContextInteractionEvent(CStateManager& mgr, int event) {
  static const NScriptMsg::EScriptEvent skGenericEvents[] = {
      {0x4151a937}, {0x864dce53}, {0x74d82ce4}, {0xa1e19cf4}, {0x00813690},
      {0xd5d1b6e4}, {0x7ed52264}, {0xceaf503d}, {0x7cbd9a83}, {0x89d76b64},
  };
  if (uint(event) < 10 && IsReallyActive()) {
    QueueScriptMsgs(skGenericEvents[event], mgr);
  }
}

void CContextInteractionGOC::QueueContextInteractionEvent(CStateManager& mgr, uint event) {
  if (!IsReallyActive()) {
    return;
  }
  const NScriptMsg::SOriginator originator = OriginatorOf(*this);
  const SConnectionRange connections = GetConnectionRange(skContextInteractionEvent, ETypedefInterfaceType(-0xb582f2a));
  SConnectionRange::const_iterator connection = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  for (; connection != end; ++connection) {
    if (static_cast< const SLdrCRC32EventCriteria& >(*connection->mCriteria).x8_.GetValue() == event) {
      QueueScriptMessagesForConnection(mgr, *connection, rstl::rc_ptr< const SLdrActionPayload >(), originator);
    }
  }
}

bool CContextInteractionGOC::CheckInteractorRequirements(const CStateManager& mgr, const CTransform4f& xf) const {
  if (mInteracting) {
    return false;
  }
  return !(CVector3f::Dot(xf.GetColumn(2), GetIdealFacingDirection()) < GetInteractionFacingThresholdCosine());
}

bool CContextInteractionGOC::CheckLocked(CStateManager& mgr) const {
  if (mLocked) {
    return true;
  }
  const float distance = Properties< SLdrContextInteraction >().x11c_;
  for (const rstl::ncrc_ptr< IGameObjectSmallList >& list :
       mgr.GetObjectManager().GetGameObjectSmallList(NGameObjectList::kSL_Creatures)) {
    if (list.get() == nullptr) {
      continue;
    }
    const CCreatureBaseGOC* next;
    for (const CCreatureBaseGOC* it = static_cast< const TCreatureBaseList* >(list.get())->GetObjects().first();
         it != nullptr; it = next) {
      next = it->mLinkCreature.mNext;
      const CVector3f offset = it->EntityGOC()->Placement().mTransform.GetTranslation() - GetIdealPosition();
      if (offset.MagSquared() < distance * distance) {
        return true;
      }
    }
  }
  return false;
}

void CContextInteractionGOC::SetupIdealTransform(CStateManager& mgr) {
  const SLdrContextInteraction& data = Properties< SLdrContextInteraction >();
  mIdealTransform.clear();
  if (data.x129_) {
    mIdealTransform = EntityGOC()->Placement().mTransform;
    return;
  }
  const TUniqueId id = FindLinkedObject_if(mgr.GetObjectManager(), skTarget, NGOCUtils::CIsActiveGOCPredicate());
  const CEntityGOC* const target = CEntityGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(id));
  if (target == nullptr) {
    return;
  }
  if (Properties< SLdrContextInteraction >().x128_) {
    mIdealTransform = target->Placement().mTransform;
    return;
  }
  CChar* const character = NEntityUtils::CharacterFromEntity(mgr, *target);
  if (character == nullptr) {
    return;
  }
  const int node = character->GetNodeId(Properties< SLdrContextInteraction >().x8_, NAnim::EAttrSpace(3));
  if (node != -1) {
    character->BuildPose();
    mIdealTransform = character->GetTransform(node).AsOrthonormalized();
  }
}

void CContextInteractionGOC::SetupTriggerBounds(CStateManager& mgr) {
  if (!(AsReal(Properties< SLdrContextInteraction >().x118_) > 0.f)) {
    return;
  }
  if (CTouchableTriggerGOC* const trigger =
          CTouchableTriggerGOC::CastToPtr(mgr.ObjectManager().ComponentById(mTriggerId))) {
    const CVector3f middle = (EntityGOC()->Placement().mTransform.GetInverse() * GetIdealTransform()).GetTranslation();
    const float size = AsReal(Properties< SLdrContextInteraction >().x118_);
    const CVector3f extent(size, size, size);
    trigger->CTouchableTriggerGOC::SetBoundingBox(CAABox(middle - extent, middle + extent));
  }
}

int CContextInteractionGOC::GetInteractionType() const {
  return Properties< SLdrContextInteraction >().mContextInteractionAnimationData.mContextInteractionType;
}

const SLdrContextInteractionAnimation& CContextInteractionGOC::GetAnim_Simple_Loop_MoveToInteractionPoint() const {
  return Properties< SLdrContextInteraction >()
      .mContextInteractionAnimationData.mContextInteractionAnimationData_Simple.x0_;
}

const SLdrContextInteractionAnimation& CContextInteractionGOC::GetAnim_Simple_OneShot_Interaction() const {
  return Properties< SLdrContextInteraction >()
      .mContextInteractionAnimationData.mContextInteractionAnimationData_Simple.x18_;
}

const SLdrContextInteractionAnimation& CContextInteractionGOC::GetAnim_LoopGrid_Loop_MoveToInteraction() const {
  return Properties< SLdrContextInteraction >()
      .mContextInteractionAnimationData.mContextInteractionAnimationData_LoopGrid.x0_;
}

const SLdrContextInteractionAnimation& CContextInteractionGOC::GetAnim_LoopGrid_OneShot_Into() const {
  return Properties< SLdrContextInteraction >()
      .mContextInteractionAnimationData.mContextInteractionAnimationData_LoopGrid.x18_;
}

const SLdrContextInteractionAnimation& CContextInteractionGOC::GetAnim_LoopGrid_Loop_Interaction() const {
  return Properties< SLdrContextInteraction >()
      .mContextInteractionAnimationData.mContextInteractionAnimationData_LoopGrid.x30_;
}

const SLdrContextInteractionAnimation& CContextInteractionGOC::GetAnim_LoopGrid_OneShot_Out_Succeed() const {
  return Properties< SLdrContextInteraction >()
      .mContextInteractionAnimationData.mContextInteractionAnimationData_LoopGrid.x48_;
}

const SLdrContextInteractionAnimation& CContextInteractionGOC::GetAnim_LoopGrid_OneShot_Out_Fail() const {
  return Properties< SLdrContextInteraction >()
      .mContextInteractionAnimationData.mContextInteractionAnimationData_LoopGrid.x60_;
}

const SLdrContextInteractionAnimation& CContextInteractionGOC::GetAnim_LoopGrid_OneShot_Out_Cancel() const {
  return Properties< SLdrContextInteraction >()
      .mContextInteractionAnimationData.mContextInteractionAnimationData_LoopGrid.x78_;
}

float CContextInteractionGOC::GetInteractionGridPhase() const {
  return mInteractionGridPhase;
}

void CContextInteractionGOC::SetInteractionGridPhase(float phase) {
  mInteractionGridPhase = phase;
}

inline void CContextInteractionGOC::TurnTarget(CStateManager& mgr, CEntityGOC& target) {
  CTransform4f xf = mTargetTransform;
  xf.SetTranslation(target.Placement().mTranslation);
  xf.RotateLocalY(CRelAngle::FromDegrees(mYaw));
  target.SetTransform(xf);
  SetupIdealTransformAndTriggerBounds(mgr);
}

inline void CContextInteractionGOC::ClearReceivedActions() {
  mActions.clear();
  mLastActions.clear();
  mActions.resize(mActionIds.size(), false);
  mLastActions.resize(mActionIds.size(), false);
}

COMPONENT_CONSTRUCT(CContextInteractionGOC)
COMPONENT_SIZE(CContextInteractionGOC)
