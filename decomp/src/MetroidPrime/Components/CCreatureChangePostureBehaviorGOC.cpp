#include "MetroidPrime/Components/CCreatureChangePostureBehaviorGOC.hpp"

#include "Kyoto/Animation/CAnimNotify.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CAnimationUserEventRouter.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CCreatureActionBroadcasterGOC.hpp"
#include "MetroidPrime/Components/CCreatureTargetingGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/CSteeringGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithPASEnum.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorTriggerWithPASEnum.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NGeneration.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureChangePostureBehavior.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPostureEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPosturePayload.hpp"
#include "MetroidPrime/ScriptLoader/STypedefInterfaceProperties.hpp"
#include "rstl/reserve_more.hpp"

// What the animations call the postures.
static const int skPostures[] = {1, 2, 3, 4, 5, 6, 7, 8, 9};

static const NScriptMsg::EScriptEvent skSE_PostureChanged = {0x575a8516};

static const int kUE_SetPostureToRequested = 0x4e53; // the name is a guess

// The postures by the numbers that the state machines' files have for them.
static const NPosture::EPosture skPosturesOfParameters[] = {
    NPosture::kP_None,     NPosture::kP_Unknown0, NPosture::kP_Unknown1, NPosture::kP_Unknown2, NPosture::kP_Unknown3,
    NPosture::kP_Unknown4, NPosture::kP_Unknown5, NPosture::kP_Unknown6, NPosture::kP_Unknown7, NPosture::kP_Unknown8,
};

COMPONENT_CASTS_SOURCE(CCreatureChangePostureBehaviorGOC, 0x97422c3f)

COMPONENT_TYPE_SOURCE(CCreatureChangePostureBehaviorGOC, 0x97422c3f)

void CCreatureChangePostureBehaviorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(IsReallyActive());
}

void CCreatureChangePostureBehaviorGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

void CCreatureChangePostureBehaviorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

int CCreatureChangePostureBehaviorGOC::GetPostureAnimParam() const {
  return skPostures[mPosture];
}

int CCreatureChangePostureBehaviorGOC::GetRequestedPostureAnimParam() const {
  return skPostures[mRequestedPosture != NPosture::kP_None ? mRequestedPosture : mPosture];
}

void CCreatureChangePostureBehaviorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x8cf1f8d7:
    OnAction_RequestPosture(mgr, msg, PayloadOf< SLdrPosturePayload >(msg));
    break;
  case 0xa4fc9e75:
    OnAction_ForceRequestPosture(mgr, msg, PayloadOf< SLdrPosturePayload >(msg));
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
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  }
}

void CCreatureChangePostureBehaviorGOC::OnAction_RequestPosture(CStateManager& mgr, const CScriptMsg& msg,
                                                                const SLdrPosturePayload& payload) {
  if (IsReallyActive()) {
    RequestPosture(NPosture::EPosture(payload.mPosture));
  }
}

void CCreatureChangePostureBehaviorGOC::OnAction_ForceRequestPosture(CStateManager& mgr, const CScriptMsg& msg,
                                                                     const SLdrPosturePayload& payload) {
  if (IsReallyActive()) {
    ForceRequestPosture(NPosture::EPosture(payload.mPosture));
  }
}

CCreatureChangePostureBehaviorGOC::CCreatureChangePostureBehaviorGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mThinkSlot(this, &CCreatureChangePostureBehaviorGOC::Think)
, mTargetingId(kInvalidUniqueId)
, mSteeringId(kInvalidUniqueId)
, mPosture(NPosture::EPosture(Properties< SLdrCreatureChangePostureBehavior >().mPosture))
, mRequestedPosture(NPosture::kP_None)
, mForceRequested(false)
, mTimeSinceShout(3.4028235e38f) {}

void CCreatureChangePostureBehaviorGOC::Think(CStateManager& mgr, float dt) {
  mTimeSinceShout += dt;
}

CCreatureChangePostureBehaviorGOC::~CCreatureChangePostureBehaviorGOC() {}

void CCreatureChangePostureBehaviorGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  SetupRequiredComponents();
  ConnectCreatureFunctors(mgr);
  AddAnimationUserEventHandlers(mgr);
}

void CCreatureChangePostureBehaviorGOC::SetupRequiredComponents() {
  mTargetingId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureTargeting));
  mSteeringId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_Steering));
}

void CCreatureChangePostureBehaviorGOC::ConnectCreatureFunctors(CStateManager& mgr) {
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, *EntityGOC(), kGOC_ResetObject)) {
    reset->ConnectReset({this, &CCreatureChangePostureBehaviorGOC::Reset});
  }
  if (CCreatureActionBroadcasterGOC* const actionBroadcaster =
          FindComponent< CCreatureActionBroadcasterGOC >(mgr, *EntityGOC(), kGOC_CreatureActionBroadcaster)) {
    actionBroadcaster->ConnectCreatureActionListen(
        {this, &CCreatureChangePostureBehaviorGOC::HandleOtherCreatureAction});
  }
  if (CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, *EntityGOC(), kGOC_FSMController)) {
    controller->ConnectConnectFSM({this, &CCreatureChangePostureBehaviorGOC::ConnectFSM},
                                  CFSMControllerGOC::EConnectFSMPriority(1));
  }
}

void CCreatureChangePostureBehaviorGOC::AddAnimationUserEventHandlers(CStateManager& mgr) {
  if (CAnimationControllerGOC* const controller =
          FindComponent< CAnimationControllerGOC >(mgr, *EntityGOC(), kGOC_AnimationController)) {
    controller->UserEventRouter().AddHandler(kUE_SetPostureToRequested,
                                             {this, &CCreatureChangePostureBehaviorGOC::HandleSetPostureToRequested});
  }
}

NGeneration::EResetResult
CCreatureChangePostureBehaviorGOC::ResetForGeneration(CStateManager& mgr,
                                                      const NGeneration::SGenerateOptions& options) {
  SetupRequiredComponents();
  mPosture = NPosture::EPosture(Properties< SLdrCreatureChangePostureBehavior >().mPosture);
  mRequestedPosture = NPosture::kP_None;
  mForceRequested = false;
  mTimeSinceShout = 3.4028235e38f;
  return NGeneration::EResetResult(0);
}

void CCreatureChangePostureBehaviorGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  mPosture = NPosture::EPosture(Properties< SLdrCreatureChangePostureBehavior >().mPosture);
  mRequestedPosture = NPosture::kP_None;
  mForceRequested = false;
  mTimeSinceShout = 3.4028235e38f;
}

void CCreatureChangePostureBehaviorGOC::RequestPosture(NPosture::EPosture posture) {
  if (mPosture != posture) {
    mRequestedPosture = posture;
    mForceRequested = false;
  }
}

void CCreatureChangePostureBehaviorGOC::RequestPosture(CStateManager& mgr, const CFSMProperties& properties,
                                                       const float dt) {
  if (const SLdrFSMEditorFunctionWithPASEnum* const data =
          SLdrFSMEditorFunctionWithPASEnum::GetProperties(properties)) {
    RequestPosture(skPosturesOfParameters[data->mParameter.GetValue()]);
  }
}

void CCreatureChangePostureBehaviorGOC::ForceRequestPosture(NPosture::EPosture posture) {
  mRequestedPosture = posture;
  mForceRequested = true;
}

void CCreatureChangePostureBehaviorGOC::ForceRequestPosture(CStateManager& mgr, const CFSMProperties& properties,
                                                            const float dt) {
  if (const SLdrFSMEditorFunctionWithPASEnum* const data =
          SLdrFSMEditorFunctionWithPASEnum::GetProperties(properties)) {
    ForceRequestPosture(skPosturesOfParameters[data->mParameter.GetValue()]);
  }
}

void CCreatureChangePostureBehaviorGOC::ClearRequestPosture() {
  mRequestedPosture = NPosture::kP_None;
  mForceRequested = false;
}

void CCreatureChangePostureBehaviorGOC::ClearRequestPosture(CStateManager& mgr, const CFSMProperties& properties,
                                                            const float dt) {
  ClearRequestPosture();
}

bool CCreatureChangePostureBehaviorGOC::IsCurrentPosture(CStateManager& mgr, const CFSMProperties& properties) const {
  const SLdrFSMEditorTriggerWithPASEnum* const data = SLdrFSMEditorTriggerWithPASEnum::GetProperties(properties);
  return data != nullptr && mPosture == skPosturesOfParameters[data->mParameter.GetValue()];
}

bool CCreatureChangePostureBehaviorGOC::IsRequestedPosture(CStateManager& mgr, const CFSMProperties& properties) const {
  const SLdrFSMEditorTriggerWithPASEnum* const data = SLdrFSMEditorTriggerWithPASEnum::GetProperties(properties);
  return data != nullptr && mRequestedPosture == skPosturesOfParameters[data->mParameter.GetValue()];
}

bool CCreatureChangePostureBehaviorGOC::IsForceRequestedPosture(CStateManager& mgr,
                                                                const CFSMProperties& properties) const {
  const SLdrFSMEditorTriggerWithPASEnum* const data = SLdrFSMEditorTriggerWithPASEnum::GetProperties(properties);
  return data != nullptr && mForceRequested && mRequestedPosture == skPosturesOfParameters[data->mParameter.GetValue()];
}

bool CCreatureChangePostureBehaviorGOC::ShouldTurnToFaceTarget(CStateManager& mgr,
                                                               const CFSMProperties& properties) const {
  return mTargetingId != kInvalidUniqueId && Properties< SLdrCreatureChangePostureBehavior >().x14_;
}

bool CCreatureChangePostureBehaviorGOC::ShouldPlayChangePostureAfterTurn(CStateManager& mgr,
                                                                         const CFSMProperties& properties) const {
  return Properties< SLdrCreatureChangePostureBehavior >().x15_;
}

bool CCreatureChangePostureBehaviorGOC::SyncTeamChangeAlertPosture(CStateManager& mgr,
                                                                   const CFSMProperties& properties) const {
  return true;
}

void CCreatureChangePostureBehaviorGOC::SetPosture(CStateManager& mgr, const CFSMProperties& properties,
                                                   const float dt) {
  if (const SLdrFSMEditorFunctionWithPASEnum* const data =
          SLdrFSMEditorFunctionWithPASEnum::GetProperties(properties)) {
    SetPosture(mgr, skPosturesOfParameters[data->mParameter.GetValue()]);
  }
}

void CCreatureChangePostureBehaviorGOC::SetPosture(CStateManager& mgr, NPosture::EPosture posture) {
  const NPosture::EPosture last = mPosture;
  if (last == posture) {
    return;
  }
  mPosture = posture;
  mRequestedPosture = NPosture::kP_None;
  mForceRequested = false;
  for (const THandlePostureChangedFunctorCallback& callback : mPostureChangedCallbacks) {
    callback(mgr, posture, last);
  }
  const SConnectionRange connections = GetConnectionRange(skSE_PostureChanged, ETypedefInterfaceType(0x5f8f982f));
  SConnectionRange::const_iterator connection = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  for (; connection != end; ++connection) {
    if (NPosture::EPosture(static_cast< const SLdrPostureEventCriteria& >(*connection->mCriteria).mPosture) ==
        mPosture) {
      QueueScriptMessagesForConnection(mgr, *connection, rstl::rc_ptr< const SLdrActionPayload >(),
                                       OriginatorOf(*this));
    }
  }
}

void CCreatureChangePostureBehaviorGOC::ChangePosture(CStateManager& mgr, const EFSMStateMsg msg,
                                                      const CFSMProperties& properties, const float dt) {}

bool CCreatureChangePostureBehaviorGOC::ShouldShout(const CStateManager& mgr) const {
  return Properties< SLdrCreatureChangePostureBehavior >().x16_ && !(mTimeSinceShout < 1.f);
}

bool CCreatureChangePostureBehaviorGOC::ShouldShout(CStateManager& mgr, const CFSMProperties& properties) const {
  return ShouldShout(mgr);
}

void CCreatureChangePostureBehaviorGOC::HandleOtherCreatureAction(CStateManager& mgr, TUniqueId creature,
                                                                  NCreature::EBroadcastAction action) {
  if (int(action) != 0) {
    return;
  }
  const CGameObjectComponent* const other = mgr.GetObjectManager().GetComponentById(creature);
  if (other != nullptr && other->EntityGOC() != nullptr) {
    const CVector3f way = EntityGOC()->Placement().mTranslation - other->EntityGOC()->Placement().mTranslation;
    const float distance = Properties< SLdrCreatureChangePostureBehavior >().xc_;
    if (way.MagSquared() <= distance * distance) {
      mTimeSinceShout = 0.f;
    }
  }
}

bool CCreatureChangePostureBehaviorGOC::StandDownTimeElapsed(CStateManager& mgr,
                                                             const CFSMProperties& properties) const {
  const CCreatureTargetingGOC* const targeting = GetTargetingComponent(mgr);
  return targeting == nullptr ||
         targeting->GetTimeWithoutTarget() > Properties< SLdrCreatureChangePostureBehavior >().x10_;
}

const CCreatureTargetingGOC* CCreatureChangePostureBehaviorGOC::GetTargetingComponent(const CStateManager& mgr) const {
  return CCreatureTargetingGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mTargetingId));
}

void CCreatureChangePostureBehaviorGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("IsCurrentPosture"), {this, &CCreatureChangePostureBehaviorGOC::IsCurrentPosture}},
      {FSM_NAME("IsRequestedPosture"), {this, &CCreatureChangePostureBehaviorGOC::IsRequestedPosture}},
      {FSM_NAME("IsForceRequestedPosture"), {this, &CCreatureChangePostureBehaviorGOC::IsForceRequestedPosture}},
      {FSM_NAME("SyncTeamChangeAlertPosture"), {this, &CCreatureChangePostureBehaviorGOC::SyncTeamChangeAlertPosture}},
      {FSM_NAME("ChangePosture_ShouldTurnToFaceTarget"),
       {this, &CCreatureChangePostureBehaviorGOC::ShouldTurnToFaceTarget}},
      {FSM_NAME("ChangePosture_ShouldPlayChangePostureAfterTurn"),
       {this, &CCreatureChangePostureBehaviorGOC::ShouldPlayChangePostureAfterTurn}},
      {FSM_NAME("ChangePosture_StandDownTimeElapsed"),
       {this, &CCreatureChangePostureBehaviorGOC::StandDownTimeElapsed}},
      {FSM_NAME("ChangePosture_ShouldShout"), {this, &CCreatureChangePostureBehaviorGOC::ShouldShout}},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));
  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("SetPosture"), {this, &CCreatureChangePostureBehaviorGOC::SetPosture}},
      {FSM_NAME("RequestPosture"), {this, &CCreatureChangePostureBehaviorGOC::RequestPosture}},
      {FSM_NAME("ForceRequestPosture"), {this, &CCreatureChangePostureBehaviorGOC::ForceRequestPosture}},
      {FSM_NAME("ClearRequestPosture"), {this, &CCreatureChangePostureBehaviorGOC::ClearRequestPosture}},
  };
  machine.ConnectFunctions(functions, sizeof(functions) / sizeof(functions[0]));
  const SFSMSubFlowConnection subFlows[] = {
      {FSM_NAME("ChangePosture"), {this, &CCreatureChangePostureBehaviorGOC::ChangePosture}},
  };
  machine.ConnectSubFlows(subFlows, sizeof(subFlows) / sizeof(subFlows[0]));
}

const CSteeringGOC* CCreatureChangePostureBehaviorGOC::GetSteeringComponent(const CStateManager& mgr) const {
  return CSteeringGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mSteeringId));
}

void CCreatureChangePostureBehaviorGOC::HandleSetPostureToRequested(CStateManager& mgr, const CAnimUserNotify& notify) {
  if (mRequestedPosture != NPosture::kP_None) {
    SetPosture(mgr, mRequestedPosture);
  }
}

void CCreatureChangePostureBehaviorGOC::ConnectHandlePostureChangedFunctor(
    const THandlePostureChangedFunctorCallback& callback) {
  rstl::reserve_more(mPostureChangedCallbacks, 1);
  mPostureChangedCallbacks.push_back(callback);
}

COMPONENT_CONSTRUCT(CCreatureChangePostureBehaviorGOC)
COMPONENT_SIZE(CCreatureChangePostureBehaviorGOC)
