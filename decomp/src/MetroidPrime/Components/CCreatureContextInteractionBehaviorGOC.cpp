#include "MetroidPrime/Components/CCreatureContextInteractionBehaviorGOC.hpp"

#include "Kyoto/Animation/CAnimTypes.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "MetroidPrime/CAnimationController.hpp"
#include "MetroidPrime/CAnimationControllerProxy.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CCreatureContextInteractionGOC.hpp"
#include "MetroidPrime/Components/CCreatureMovementGOC.hpp"
#include "MetroidPrime/Components/CCreatureNavigateBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreatureTurnBehaviorGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CPathFindGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithDataEnumValue.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithReal32Data.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorTriggerWithDataEnumValue.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorTriggerWithReal32Data.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/PathFinding/CPFArea.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearch.hpp"
#include "rstl/reserve_more.hpp"

static const NScriptMsg::EScriptAction skSA_DeactivateGameObject = {'ICTV'};

static const float skPauseBetweenSearches = 1.f / 60.f; // the name is a guess

COMPONENT_CASTS_SOURCE(CCreatureContextInteractionBehaviorGOC, 0x81718106)

COMPONENT_TYPE_SOURCE(CCreatureContextInteractionBehaviorGOC, 0x81718106)

void CCreatureContextInteractionBehaviorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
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
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x97678a98:
    OnAction_RequestEndContextInteraction(mgr, msg);
    break;
  }
}

void CCreatureContextInteractionBehaviorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(IsReallyActive());
}

void CCreatureContextInteractionBehaviorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

void CCreatureContextInteractionBehaviorGOC::OnAction_RequestEndContextInteraction(CStateManager& mgr,
                                                                                   const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mEndRequested = true;
  }
}

CCreatureContextInteractionBehaviorGOC::CCreatureContextInteractionBehaviorGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mThinkSlot(this, &CCreatureContextInteractionBehaviorGOC::Think)
, mAnimationControllerId(kInvalidUniqueId)
, mMovementId(kInvalidUniqueId)
, mNavigateBehaviorId(kInvalidUniqueId)
, mTurnBehaviorId(kInvalidUniqueId)
, mPathFindId(kInvalidUniqueId)
, x94_(CDataEnumValue::Invalid())
, mSyncNode(0)
, mInteraction(kInvalidUniqueId)
, mInteractionIndex(-1)
, mInterruptedIndex(-1)
, mTimeSinceInteraction(3.4028235e38f)
, mRequestedPart(CDataEnumValue::Invalid())
, mPart(CDataEnumValue::Invalid())
, mInteracting(false)
, mInterpolating(false)
, mEndRequested(false) {
  mFound.reserve(10);
}

void CCreatureContextInteractionBehaviorGOC::Think(CStateManager& mgr, float dt) {
  InterpolateToSyncPoint(mgr, dt);
  mTimeSinceInteraction += dt;
}

CCreatureContextInteractionBehaviorGOC::~CCreatureContextInteractionBehaviorGOC() {}

void CCreatureContextInteractionBehaviorGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  if (!SetupRequiredComponents(mgr)) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
    return;
  }
  if (!Properties< SLdrCreatureContextInteractionBehavior >().x8_.empty()) {
    mSyncNode = Animation(mgr).GetChar().GetNodeId(Properties< SLdrCreatureContextInteractionBehavior >().x8_,
                                                   NAnim::EAttrSpace(3));
  }
}

bool CCreatureContextInteractionBehaviorGOC::SetupRequiredComponents(const CStateManager& mgr) {
  mAnimationControllerId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_AnimationController));
  mMovementId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureMovement));
  mNavigateBehaviorId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureNavigateBehavior));
  mTurnBehaviorId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureTurnBehavior));
  mPathFindId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_PathFind));
  return mAnimationControllerId != kInvalidUniqueId && mMovementId != kInvalidUniqueId &&
         mNavigateBehaviorId != kInvalidUniqueId && mTurnBehaviorId != kInvalidUniqueId &&
         mPathFindId != kInvalidUniqueId;
}

const CAnimationControllerProxy*
CCreatureContextInteractionBehaviorGOC::GetAnimationControllerProxy(const CStateManager& mgr) const {
  return CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAnimationControllerId))
      ->GetProxy();
}

void CCreatureContextInteractionBehaviorGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, *EntityGOC(), kGOC_ResetObject)) {
    reset->ConnectReset({this, &CCreatureContextInteractionBehaviorGOC::Reset});
  }
  if (CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, *EntityGOC(), kGOC_FSMController)) {
    controller->ConnectConnectFSM({this, &CCreatureContextInteractionBehaviorGOC::ConnectFSM},
                                  CFSMControllerGOC::kCFP_Normal);
  }
}

void CCreatureContextInteractionBehaviorGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  mInteracting = false;
  mInterpolating = false;
  mEndRequested = false;
  mInterrupted = false;
  mInteraction = kInvalidUniqueId;
  mInteractionIndex = -1;
  mInterruptedIndex = -1;
  mTimeSinceInteraction = 3.4028235e38f;
  mRequestedPart = CDataEnumValue::Invalid();
  mPart = CDataEnumValue::Invalid();
}

void CCreatureContextInteractionBehaviorGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMSubFlowConnection subFlows[] = {
      {FSM_NAME("ContextInteraction"), {this, &CCreatureContextInteractionBehaviorGOC::ContextInteraction}},
  };
  machine.ConnectSubFlows(subFlows, sizeof(subFlows) / sizeof(subFlows[0]));
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("ShouldDoContextInteraction"),
       {this, &CCreatureContextInteractionBehaviorGOC::ShouldDoContextInteraction}},
      {FSM_NAME("IsInteractionSourceReady"), {this, &CCreatureContextInteractionBehaviorGOC::IsInteractionSourceReady}},
      {FSM_NAME("IsInteractionSourceAtPosition"),
       {this, &CCreatureContextInteractionBehaviorGOC::IsInteractionSourceAtPosition}},
      {FSM_NAME("ShouldAbortContextInteraction"),
       {this, &CCreatureContextInteractionBehaviorGOC::ShouldAbortContextInteraction}},
      {FSM_NAME("ShouldStartInteractionAtSpawn"),
       {this, &CCreatureContextInteractionBehaviorGOC::ShouldStartInteractionAtSpawn}},
      {FSM_NAME("EndContextInteractionRequested"),
       {this, &CCreatureContextInteractionBehaviorGOC::EndContextInteractionRequested}},
      {FSM_NAME("ContextInteraction_ShouldStartPart"),
       {this, &CCreatureContextInteractionBehaviorGOC::ShouldStartPart}},
      {FSM_NAME("ContextInteraction_CanInterrupt"), {this, &CCreatureContextInteractionBehaviorGOC::CanInterrupt}},
      {FSM_NAME("IsInteractionState_None"), {this, &CCreatureContextInteractionBehaviorGOC::IsInteractionState_None}},
      {FSM_NAME("IsInteractionState_Synchronizing"),
       {this, &CCreatureContextInteractionBehaviorGOC::IsInteractionState_Synchronizing}},
      {FSM_NAME("IsInteractionState_Navigating"),
       {this, &CCreatureContextInteractionBehaviorGOC::IsInteractionState_Navigating}},
      {FSM_NAME("IsInteractionState_Interpolating"),
       {this, &CCreatureContextInteractionBehaviorGOC::IsInteractionState_Interpolating}},
      {FSM_NAME("IsInteractionState_Interacting"),
       {this, &CCreatureContextInteractionBehaviorGOC::IsInteractionState_Interacting}},
      {FSM_NAME("IsInteractionState_Completed"),
       {this, &CCreatureContextInteractionBehaviorGOC::IsInteractionState_Completed}},
      {FSM_NAME("IsInteractionState_Aborted"),
       {this, &CCreatureContextInteractionBehaviorGOC::IsInteractionState_Aborted}},
      {FSM_NAME("IsInteractionSyncPointInRange"),
       {this, &CCreatureContextInteractionBehaviorGOC::IsInteractionSyncPointInRange}},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));
  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("SetInteractionGridValueToSource"),
       {this, &CCreatureContextInteractionBehaviorGOC::SetInteractionGridValueToSource}},
      {FSM_NAME("DeactivateInteraction"), {this, &CCreatureContextInteractionBehaviorGOC::DeactivateInteraction}},
      {FSM_NAME("SetInteractionState_None"), {this, &CCreatureContextInteractionBehaviorGOC::SetInteractionState_None}},
      {FSM_NAME("SetInteractionState_Synchronizing"),
       {this, &CCreatureContextInteractionBehaviorGOC::SetInteractionState_Synchronizing}},
      {FSM_NAME("SetInteractionState_Navigating"),
       {this, &CCreatureContextInteractionBehaviorGOC::SetInteractionState_Navigating}},
      {FSM_NAME("SetInteractionState_Interpolating"),
       {this, &CCreatureContextInteractionBehaviorGOC::SetInteractionState_Interpolating}},
      {FSM_NAME("SetInteractionState_Interacting"),
       {this, &CCreatureContextInteractionBehaviorGOC::SetInteractionState_Interacting}},
      {FSM_NAME("SetInteractionState_Completed"),
       {this, &CCreatureContextInteractionBehaviorGOC::SetInteractionState_Completed}},
      {FSM_NAME("SetInteractionState_Aborted"),
       {this, &CCreatureContextInteractionBehaviorGOC::SetInteractionState_Aborted}},
      {FSM_NAME("ContextInteraction_SetTargetForNavigation"),
       {this, &CCreatureContextInteractionBehaviorGOC::SetTargetForNavigation}},
      {FSM_NAME("ContextInteraction_SetNavigationArrivalDistance"),
       {this, &CCreatureContextInteractionBehaviorGOC::SetNavigationArrivalDistance}},
      {FSM_NAME("ContextInteraction_SetNavigationMaxSpeed"),
       {this, &CCreatureContextInteractionBehaviorGOC::SetNavigationMaxSpeed}},
      {FSM_NAME("ContextInteraction_RestoreNavigationMaxSpeed"),
       {this, &CCreatureContextInteractionBehaviorGOC::RestoreNavigationMaxSpeed}},
      {FSM_NAME("ContextInteraction_StartPart"), {this, &CCreatureContextInteractionBehaviorGOC::StartPart}},
      {FSM_NAME("ContextInteraction_InterruptInteraction"),
       {this, &CCreatureContextInteractionBehaviorGOC::InterruptInteraction}},
      {FSM_NAME("ContextInteraction_SearchForInteraction"),
       {this, &CCreatureContextInteractionBehaviorGOC::SearchForInteraction}},
      {FSM_NAME("ContextInteraction_Teleport"), {this, &CCreatureContextInteractionBehaviorGOC::Teleport}},
      {FSM_NAME("ContextInteraction_TeleportFacePlayer"),
       {this, &CCreatureContextInteractionBehaviorGOC::TeleportFacePlayer}},
  };
  machine.ConnectFunctions(functions, sizeof(functions) / sizeof(functions[0]));
}

void CCreatureContextInteractionBehaviorGOC::ContextInteraction(CStateManager& mgr, EFSMStateMsg msg,
                                                                const CFSMProperties& properties, float dt) {
  if (msg == kFSM_Activate) {
    mInteracting = true;
    mEndRequested = false;
    Turning(mgr).PushGetDesiredFaceDirOverrideFunctor(
        {this, &CCreatureContextInteractionBehaviorGOC::GetDesiredFaceDir});
  } else if (msg == kFSM_Deactivate) {
    mInteracting = false;
    CCreatureContextInteractionGOC* const interaction = Interaction(mgr);
    bool interrupted = false;
    if (mInterrupted) {
      interrupted = interaction != nullptr && interaction->GetInterruptType() == 1;
      mInterrupted = false;
    }
    if (interrupted) {
      mInterruptedIndex = mInteractionIndex;
      mInteractionIndex = -1;
      interaction->SetInteractionState(mgr, NContextInteraction::kIS_None);
    } else {
      mTimeSinceInteraction = 0.f;
      mPart = CDataEnumValue::Invalid();
      if (interaction != nullptr) {
        interaction->EndInteraction(mgr);
      }
    }
    Turning(mgr).PopGetDesiredFaceDirOverrideFunctor(
        {this, &CCreatureContextInteractionBehaviorGOC::GetDesiredFaceDir});
  }
}

bool CCreatureContextInteractionBehaviorGOC::ShouldDoContextInteraction(CStateManager& mgr,
                                                                        const CFSMProperties& properties) const {
  const CCreatureContextInteractionGOC* const interaction = GetInteraction(mgr);
  return interaction != nullptr && interaction->IsReallyActive() && !interaction->IsUsedUp();
}

bool CCreatureContextInteractionBehaviorGOC::ShouldDoContextInteraction(const CStateManager& mgr) const {
  const CCreatureContextInteractionGOC* const interaction = GetInteraction(mgr);
  return interaction != nullptr && interaction->IsReallyActive() && !interaction->IsUsedUp();
}

bool CCreatureContextInteractionBehaviorGOC::IsInteractionSourceReady(CStateManager& mgr,
                                                                      const CFSMProperties& properties) const {
  const CCreatureContextInteractionGOC* const interaction = GetInteraction(mgr);
  return interaction != nullptr && interaction->GetInteractionState() != NContextInteraction::kIS_None;
}

bool CCreatureContextInteractionBehaviorGOC::IsInteractionSourceAtPosition(CStateManager& mgr,
                                                                           const CFSMProperties& properties) const {
  return IsInteractionState(mgr, NContextInteraction::kIS_Interacting);
}

bool CCreatureContextInteractionBehaviorGOC::ShouldAbortContextInteraction(CStateManager& mgr,
                                                                           const CFSMProperties& properties) const {
  const CCreatureContextInteractionGOC* const interaction = GetInteraction(mgr);
  return interaction == nullptr || interaction->ShouldAbortInteraction(mgr);
}

bool CCreatureContextInteractionBehaviorGOC::ShouldStartInteractionAtSpawn(CStateManager& mgr,
                                                                           const CFSMProperties& properties) const {
  const CCreatureContextInteractionGOC* const interaction = GetInteraction(mgr);
  return interaction == nullptr || interaction->ShouldStartInteractionAtSpawn();
}

bool CCreatureContextInteractionBehaviorGOC::EndContextInteractionRequested(CStateManager& mgr,
                                                                            const CFSMProperties& properties) const {
  return mEndRequested;
}

bool CCreatureContextInteractionBehaviorGOC::ShouldStartPart(CStateManager& mgr,
                                                             const CFSMProperties& properties) const {
  if (GetInteraction(mgr) == nullptr) {
    return false;
  }
  const SLdrFSMEditorTriggerWithDataEnumValue* const data =
      SLdrFSMEditorTriggerWithDataEnumValue::GetProperties(properties);
  return data != nullptr && data->xc_ == mRequestedPart;
}

bool CCreatureContextInteractionBehaviorGOC::CanInterrupt(CStateManager& mgr, const CFSMProperties& properties) const {
  const CCreatureContextInteractionGOC* const interaction = GetInteraction(mgr);
  return interaction == nullptr || interaction->GetInterruptType() != 0;
}

bool CCreatureContextInteractionBehaviorGOC::IsInteractionState_None(CStateManager& mgr,
                                                                     const CFSMProperties& properties) const {
  return IsInteractionState(mgr, NContextInteraction::kIS_None);
}

bool CCreatureContextInteractionBehaviorGOC::IsInteractionState_Synchronizing(CStateManager& mgr,
                                                                              const CFSMProperties& properties) const {
  return IsInteractionState(mgr, NContextInteraction::kIS_Synchronizing);
}

bool CCreatureContextInteractionBehaviorGOC::IsInteractionState_Navigating(CStateManager& mgr,
                                                                           const CFSMProperties& properties) const {
  return IsInteractionState(mgr, NContextInteraction::kIS_Navigating);
}

bool CCreatureContextInteractionBehaviorGOC::IsInteractionState_Interpolating(CStateManager& mgr,
                                                                              const CFSMProperties& properties) const {
  return IsInteractionState(mgr, NContextInteraction::kIS_Interpolating);
}

bool CCreatureContextInteractionBehaviorGOC::IsInteractionState_Interacting(CStateManager& mgr,
                                                                            const CFSMProperties& properties) const {
  return IsInteractionState(mgr, NContextInteraction::kIS_Interacting);
}

bool CCreatureContextInteractionBehaviorGOC::IsInteractionState_Completed(CStateManager& mgr,
                                                                          const CFSMProperties& properties) const {
  return IsInteractionState(mgr, NContextInteraction::kIS_Completed);
}

bool CCreatureContextInteractionBehaviorGOC::IsInteractionState_Aborted(CStateManager& mgr,
                                                                        const CFSMProperties& properties) const {
  return IsInteractionState(mgr, NContextInteraction::kIS_Aborted);
}

bool CCreatureContextInteractionBehaviorGOC::IsInteractionSyncPointInRange(CStateManager& mgr,
                                                                           const CFSMProperties& properties) const {
  const SLdrFSMEditorTriggerWithReal32Data* const data = SLdrFSMEditorTriggerWithReal32Data::GetProperties(properties);
  if (data == nullptr) {
    return false;
  }
  const CCreatureContextInteractionGOC* const interaction = GetInteraction(mgr);
  if (interaction == nullptr) {
    return false;
  }
  CTransform4f xf = CTransform4f::skIdentity;
  if (!interaction->GetSynchronizationTransform(mgr, xf)) {
    return false;
  }
  const CVector3f offset = xf.GetTranslation() - interaction->EntityGOC()->Placement().mTransform.GetTranslation();
  return offset.MagSquared() <= data->mValue * data->mValue;
}

void CCreatureContextInteractionBehaviorGOC::SetInteractionGridValueToSource(CStateManager& mgr,
                                                                             const CFSMProperties& properties,
                                                                             float dt) {
  const CCreatureContextInteractionGOC* const interaction = GetInteraction(mgr);
  if (interaction == nullptr) {
    return;
  }
  if (const CEntityGOC* const source = interaction->GetInteractionSource(mgr)) {
    const CEntityGOC::SPlacement& placement = EntityGOC()->Placement();
    const float angle =
        GetAngle_RelativeToTransform(placement.mTransform, source->Placement().mTranslation - placement.mTranslation);
    CAnimationControllerProxy& proxy = const_cast< CAnimationControllerProxy& >(
        *CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAnimationControllerId))
             ->GetProxy());
    proxy.GetController().SetGridParameters(CVector2f(CRelAngle::FromRadians(angle).AsDegrees(), 0.f));
    proxy.MasterSlaveGridParametersUpdate(mgr, kFSM_Update, dt);
  }
}

void CCreatureContextInteractionBehaviorGOC::DeactivateInteraction(CStateManager& mgr, const CFSMProperties& properties,
                                                                   float dt) {
  if (CCreatureContextInteractionGOC* const interaction = Interaction(mgr)) {
    interaction->EntityGOC()->QueueScriptMsgToGameObject(skSA_DeactivateGameObject,
                                                         rstl::rc_ptr< const SLdrActionPayload >());
    interaction->SetUsedUp();
  }
}

void CCreatureContextInteractionBehaviorGOC::SetInteractionState_None(CStateManager& mgr,
                                                                      const CFSMProperties& properties, float dt) {
  SetInteractionState(mgr, NContextInteraction::kIS_None);
}

void CCreatureContextInteractionBehaviorGOC::SetInteractionState_Synchronizing(CStateManager& mgr,
                                                                               const CFSMProperties& properties,
                                                                               float dt) {
  SetInteractionState(mgr, NContextInteraction::kIS_Synchronizing);
}

void CCreatureContextInteractionBehaviorGOC::SetInteractionState_Navigating(CStateManager& mgr,
                                                                            const CFSMProperties& properties,
                                                                            float dt) {
  SetInteractionState(mgr, NContextInteraction::kIS_Navigating);
}

void CCreatureContextInteractionBehaviorGOC::SetInteractionState_Interpolating(CStateManager& mgr,
                                                                               const CFSMProperties& properties,
                                                                               float dt) {
  SetInteractionState(mgr, NContextInteraction::kIS_Interpolating);
}

void CCreatureContextInteractionBehaviorGOC::SetInteractionState_Interacting(CStateManager& mgr,
                                                                             const CFSMProperties& properties,
                                                                             float dt) {
  SetInteractionState(mgr, NContextInteraction::kIS_Interacting);
}

void CCreatureContextInteractionBehaviorGOC::SetInteractionState_Completed(CStateManager& mgr,
                                                                           const CFSMProperties& properties, float dt) {
  SetInteractionState(mgr, NContextInteraction::kIS_Completed);
}

void CCreatureContextInteractionBehaviorGOC::SetInteractionState_Aborted(CStateManager& mgr,
                                                                         const CFSMProperties& properties, float dt) {
  SetInteractionState(mgr, NContextInteraction::kIS_Aborted);
}

void CCreatureContextInteractionBehaviorGOC::SetTargetForNavigation(CStateManager& mgr,
                                                                    const CFSMProperties& properties, float dt) {
  const CCreatureContextInteractionGOC* const interaction = GetInteraction(mgr);
  if (interaction == nullptr) {
    return;
  }
  CTransform4f xf = CTransform4f::skIdentity;
  if (interaction->GetSynchronizationTransform(mgr, xf)) {
    Navigation(mgr).SetTargetPosition(xf.GetTranslation());
  }
}

void CCreatureContextInteractionBehaviorGOC::SetNavigationArrivalDistance(CStateManager& mgr,
                                                                          const CFSMProperties& properties, float dt) {
  if (const SLdrFSMEditorFunctionWithReal32Data* const data =
          SLdrFSMEditorFunctionWithReal32Data::GetProperties(properties)) {
    Navigation(mgr).SetDesiredDistance(data->xc_);
  }
}

void CCreatureContextInteractionBehaviorGOC::SetNavigationMaxSpeed(CStateManager& mgr, const CFSMProperties& properties,
                                                                   float dt) {
  if (const SLdrFSMEditorFunctionWithReal32Data* const data =
          SLdrFSMEditorFunctionWithReal32Data::GetProperties(properties)) {
    Navigation(mgr).OverrideMaxSpeed(mgr, data->xc_);
  }
}

void CCreatureContextInteractionBehaviorGOC::RestoreNavigationMaxSpeed(CStateManager& mgr,
                                                                       const CFSMProperties& properties, float dt) {
  Navigation(mgr).RestoreDefaultMaxSpeed(mgr);
}

void CCreatureContextInteractionBehaviorGOC::StartPart(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  if (const SLdrFSMEditorFunctionWithDataEnumValue* const data =
          SLdrFSMEditorFunctionWithDataEnumValue::GetProperties(properties)) {
    StartPart(mgr, data->xc_);
  }
}

void CCreatureContextInteractionBehaviorGOC::StartPart(CStateManager& mgr, const CDataEnumValue& part) {
  mPart = part;
  mRequestedPart = part;
  if (CCreatureContextInteractionGOC* const interaction =
          CCreatureContextInteractionGOC::CastToPtr(mgr.ObjectManager().ComponentById(mInteraction))) {
    interaction->StartPart(mgr, mPart);
  }
}

void CCreatureContextInteractionBehaviorGOC::InterruptInteraction(CStateManager& mgr, const CFSMProperties& properties,
                                                                  float dt) {
  mInterrupted = 1;
}

void CCreatureContextInteractionBehaviorGOC::SearchForInteraction(CStateManager& mgr, const CFSMProperties& properties,
                                                                  float dt) {
  while (!mInteracting && mInteractionIndex == -1) {
    CEntityGOC& entity = *EntityGOC();
    if (!ShouldAllowInteraction(mgr, entity)) {
      return;
    }
    int index = mInterruptedIndex;
    if (index == -1) {
      NContextInteraction::FindAllValidContextInteractions(mgr, entity, mFound);
      if (mFound.empty()) {
        return;
      }
      index = entity.GetArea()->Random().RangeI(0, int(mFound.size()) - 1);
      if (index == -1) {
        return;
      }
    }
    const NContextInteraction::SInteractionInfo& found = mFound[index];
    CCreatureContextInteractionGOC* const interaction =
        static_cast< CCreatureContextInteractionGOC* >(mgr.ObjectManager().ComponentById(found.mId));
    if (interaction == nullptr) {
      return;
    }
    if (interaction->IsReallyActive()) {
      interaction->StartInteraction(mgr, entity, found.mIndex);
      mPart = interaction->GetPart();
      StartContextInteraction(interaction->GetUniqueId(), found.mIndex);
      return;
    }
    EndContextInteraction();
  }
}

void CCreatureContextInteractionBehaviorGOC::Teleport(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  if (const CCreatureContextInteractionGOC* const interaction = GetInteraction(mgr)) {
    TeleportToTransform(mgr, interaction->EntityGOC()->Placement().mTransform);
  }
}

void CCreatureContextInteractionBehaviorGOC::TeleportFacePlayer(CStateManager& mgr, const CFSMProperties& properties,
                                                                float dt) {
  const CCreatureContextInteractionGOC* const interaction = GetInteraction(mgr);
  if (interaction == nullptr) {
    return;
  }
  CTransform4f xf = interaction->EntityGOC()->Placement().mTransform;
  const CVector3f position = xf.GetTranslation();
  if (const CEntityGOC* const player = mgr.GameData()->Player()) {
    const CVector3f& target = player->Placement().mTranslation;
    const CVector3f direction =
        CVector3f(target.GetX() - position.GetX(), 0.f, target.GetZ() - position.GetZ()).AsNormalizedOrZero();
    if (direction.GetZ() != 0.f || direction.GetX() != 0.f || direction.GetY() != 0.f) {
      xf = CTransform4f::LookAt(position, direction + position, CVector3f::skUpVector, 1.9073486e-06f);
    }
  }
  TeleportToTransform(mgr, xf);
}

const rstl::optional_object< CVector3f >
CCreatureContextInteractionBehaviorGOC::GetDesiredFaceDir(const CStateManager& mgr, const float dt) const {
  if (const CCreatureContextInteractionGOC* const interaction = GetInteraction(mgr)) {
    return interaction->EntityGOC()->Placement().mTransform.GetColumn(2);
  }
  return rstl::optional_object< CVector3f >();
}

void CCreatureContextInteractionBehaviorGOC::InterpolateToSyncPoint(CStateManager& mgr, float dt) {
  if (!mInterpolating) {
    return;
  }
  const CCreatureContextInteractionGOC* const interaction = GetInteraction(mgr);
  if (interaction == nullptr) {
    return;
  }
  CTransform4f target = CTransform4f::skIdentity;
  if (!interaction->GetSynchronizationTransform(mgr, target)) {
    return;
  }
  const CTransform4f xf = Animation(mgr).GetEntity().Placement().mTransform;
  const CVector3f way = target.GetTranslation() - xf.GetTranslation();
  const SLdrCreatureContextInteractionBehavior& data = Properties< SLdrCreatureContextInteractionBehavior >();
  const float distance = way.Magnitude();
  const float step = CMath::FastMin(data.x38_ * dt, distance);
  const CVector3f move = distance > 0.f ? way * step * (1.f / distance) : CVector3f::skZeroVector;
  const CVector3f position = move + xf.GetTranslation();
  const CQuaternion turn = CQuaternion::LookAt(CUnitVector3f(xf.Get(0, 2), 0.f, xf.Get(2, 2)),
                                               CUnitVector3f(target.Get(0, 2), 0.f, target.Get(2, 2)),
                                               CRelAngle::FromDegrees(data.x3c_ * dt));
  CTransform4f next = xf * CQuaternion(turn.GetScalar(), xf.TransposeRotate(turn.GetVector())).BuildTransform4f();
  next.SetTranslation(position);
  Movement(mgr).Teleport(mgr, next, CPhysicsObject::ERetainPrevious(1));
}

bool CCreatureContextInteractionBehaviorGOC::TeleportToTransform(CStateManager& mgr, const CTransform4f& xf) {
  const CPathFindGOC* const pathFind =
      CPathFindGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mPathFindId));
  const CPathFindSearch* const search = pathFind->GetSearch();
  const CPFArea* const old = search->Area();
  const CPFArea* const area = search->CPFAreaFromPointWR(xf.GetTranslation(), CPathFindSearch::AreaSearchMode(0));
  if (area == old) {
    return false;
  }
  pathFind->SetArea(area);
  Movement(mgr).Teleport(mgr, xf, CPhysicsObject::ERetainPrevious(0));
  return close_enough(xf, EntityGOC()->Placement().mTransform, 0.001f);
}

void CCreatureContextInteractionBehaviorGOC::ConnectShouldAllowInteraction(
    const TShouldAllowInteractionCallback& callback) {
  rstl::reserve_more(mShouldAllowCallbacks, 1);
  mShouldAllowCallbacks.push_back(callback);
}

bool CCreatureContextInteractionBehaviorGOC::ShouldAllowInteraction(const CStateManager& mgr,
                                                                    const CEntityGOC& entity) const {
  if (mInteracting) {
    return false;
  }
  if (mInterruptedIndex == -1 &&
      (mInteraction != kInvalidUniqueId || !(mTimeSinceInteraction >= skPauseBetweenSearches))) {
    return false;
  }
  for (const TShouldAllowInteractionCallback& callback : mShouldAllowCallbacks) {
    if (!callback(mgr, entity)) {
      return false;
    }
  }
  return true;
}

CTransform4f CCreatureContextInteractionBehaviorGOC::GetTransformForInteractionSource(const CStateManager& mgr) const {
  const CTransform4f xf = Animation(mgr).GetChar().GetTransform(mSyncNode);
  return CTransform4f::FromColumns(-xf.GetColumn(0), xf.GetColumn(1), -xf.GetColumn(2), xf.GetTranslation());
}

void CCreatureContextInteractionBehaviorGOC::StartContextInteraction(TUniqueId id, int index) {
  mInteraction = id;
  mInteractionIndex = index;
  mInterruptedIndex = -1;
}

void CCreatureContextInteractionBehaviorGOC::EndContextInteraction() {
  mInteraction = kInvalidUniqueId;
  mInteractionIndex = -1;
  mInterruptedIndex = -1;
}

// Positive to the left; in radians.
float CCreatureContextInteractionBehaviorGOC::GetAngle_RelativeToTransform(const CTransform4f& xf,
                                                                           const CVector3f& direction) const {
  const float angle =
      CVector2f::GetAngleDiff(CVector2f(xf.Get(0, 2), xf.Get(2, 2)), CVector2f(direction.GetX(), direction.GetZ()));
  return CVector3f::Dot(-xf.GetColumn(0), direction) >= 0.f ? angle : -angle;
}

const CAnimationControllerGOC*
CCreatureContextInteractionBehaviorGOC::GetAnimationControllerComponent(const CStateManager& mgr) const {
  return CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAnimationControllerId));
}

const CCreatureMovementGOC*
CCreatureContextInteractionBehaviorGOC::GetMovementComponent(const CStateManager& mgr) const {
  return CCreatureMovementGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mMovementId));
}

const CCreatureNavigateBehaviorGOC*
CCreatureContextInteractionBehaviorGOC::GetNavigateBehavior(const CStateManager& mgr) const {
  return CCreatureNavigateBehaviorGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mNavigateBehaviorId));
}

const CCreatureTurnBehaviorGOC*
CCreatureContextInteractionBehaviorGOC::GetTurnBehaviorGOC(const CStateManager& mgr) const {
  return CCreatureTurnBehaviorGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mTurnBehaviorId));
}

const CPathFindGOC* CCreatureContextInteractionBehaviorGOC::GetPathFindComponent(const CStateManager& mgr) const {
  return CPathFindGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mPathFindId));
}

inline CAnimationController& CCreatureContextInteractionBehaviorGOC::Animation(const CStateManager& mgr) const {
  return const_cast< CAnimationController& >(
      CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAnimationControllerId))
          ->GetProxy()
          ->GetController());
}

inline CCreatureContextInteractionGOC* CCreatureContextInteractionBehaviorGOC::Interaction(CStateManager& mgr) const {
  return static_cast< CCreatureContextInteractionGOC* >(mgr.ObjectManager().ComponentById(mInteraction));
}

inline const CCreatureContextInteractionGOC*
CCreatureContextInteractionBehaviorGOC::GetInteraction(const CStateManager& mgr) const {
  return static_cast< const CCreatureContextInteractionGOC* >(mgr.GetObjectManager().GetComponentById(mInteraction));
}

inline CCreatureNavigateBehaviorGOC&
CCreatureContextInteractionBehaviorGOC::Navigation(const CStateManager& mgr) const {
  return const_cast< CCreatureNavigateBehaviorGOC& >(
      *CCreatureNavigateBehaviorGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mNavigateBehaviorId)));
}

inline CCreatureTurnBehaviorGOC& CCreatureContextInteractionBehaviorGOC::Turning(const CStateManager& mgr) const {
  return const_cast< CCreatureTurnBehaviorGOC& >(
      *CCreatureTurnBehaviorGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mTurnBehaviorId)));
}

inline CCreatureMovementGOC& CCreatureContextInteractionBehaviorGOC::Movement(const CStateManager& mgr) const {
  return const_cast< CCreatureMovementGOC& >(
      *CCreatureMovementGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mMovementId)));
}

inline bool
CCreatureContextInteractionBehaviorGOC::IsInteractionState(const CStateManager& mgr,
                                                           NContextInteraction::EInteractionState state) const {
  const CCreatureContextInteractionGOC* const interaction = GetInteraction(mgr);
  return interaction != nullptr && interaction->GetInteractionState() == state;
}

inline void
CCreatureContextInteractionBehaviorGOC::SetInteractionState(CStateManager& mgr,
                                                            NContextInteraction::EInteractionState state) const {
  if (CCreatureContextInteractionGOC* const interaction = Interaction(mgr)) {
    interaction->SetInteractionState(mgr, state);
  }
}

COMPONENT_CONSTRUCT(CCreatureContextInteractionBehaviorGOC)
COMPONENT_SIZE(CCreatureContextInteractionBehaviorGOC)
