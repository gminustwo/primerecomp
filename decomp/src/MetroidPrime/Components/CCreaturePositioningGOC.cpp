#include "MetroidPrime/Components/CCreaturePositioningGOC.hpp"

#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CPathFindGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NGeneration.hpp"
#include "MetroidPrime/PathFinding/CPathFindNavigation.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptLoader/STypedefInterfaceProperties.hpp"

static const NScriptMsg::EScriptEvent skSE_PositionLogicQueried = {0x0de85f32};   // guess
static const NScriptMsg::EScriptEvent skSE_PositionLogicQueried2 = {0xea269330};  // guess
static const NScriptMsg::EScriptEvent skSE_PositionLogicChanged = {0xcf27c5e2};   // guess
static const NScriptMsg::EScriptEvent skSE_PositionLogicIdChanged = {0xcf2d4b87}; // guess
static const NScriptMsg::EScriptLink skSL_AnchorPoint = {0x5d139adf};             // guess

// Null when there is none.
inline rstl::ncrc_ptr< ICreaturePositionLogic > CCreaturePositioningGOC::GetCurrentLogic() const {
  return mCurrentLogic < 0 ? rstl::ncrc_ptr< ICreaturePositionLogic >() : mPositionLogics[mCurrentLogic];
}

static inline bool SamePosition(const rstl::optional_object< CVector3f >& a,
                                const rstl::optional_object< CVector3f >& b) {
  return a.valid() == b.valid() && (!a.valid() || *a == *b);
}

inline void CCreaturePositioningGOC::ChooseTimeAtPositionLimit() {
  const SLdrCreaturePositioning& properties = GetProperties();
  mTimeAtPositionLimit =
      properties.mMinTimeAtPosition + EntityGOC()->GetArea()->Random().RangeF(0.f, properties.mRandomTimeAtPosition);
}

inline void CCreaturePositioningGOC::ClearPositioningLogic(CStateManager& mgr) {
  if (const rstl::ncrc_ptr< ICreaturePositionLogic > logic = GetCurrentLogic()) {
    logic->Deactivate(mgr);
    mCurrentLogic = -1;
  }
  UpdateThinkHandles(mgr);
}

inline bool CCreaturePositioningGOC::HasDesiredPosition() const {
  return GetCurrentLogic() && GetCurrentLogic()->GetDesiredPosition().valid();
}

// Without the height when that doesn't matter.
inline float CCreaturePositioningGOC::DistanceSquaredTo(const CVector3f& position) const {
  const CVector3f delta = position - EntityGOC()->Placement().mTranslation;
  const float x = delta.GetX() * delta.GetX();
  return (GetProperties().mIgnoreHeight ? x : x + delta.GetY() * delta.GetY()) + delta.GetZ() * delta.GetZ();
}

COMPONENT_CASTS_SOURCE(CCreaturePositioningGOC, 0xd5dcb013)

COMPONENT_TYPE_SOURCE(CCreaturePositioningGOC, 0xd5dcb013)

void CCreaturePositioningGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x8bc080d6:
    OnAction_SetPositionLogic(mgr, msg, PayloadOf< SLdrIntActionPayload >(msg));
    break;
  case 0x82145499:
    OnAction_SetPositionLogicAndQuery(mgr, msg, PayloadOf< SLdrIntActionPayload >(msg));
    break;
  case 0xb092f629:
    OnAction_QueryPositionLogic(mgr, msg);
    break;
  case 0xee692d21:
    OnAction_SetPositionLogicId(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 0xa29a59c7:
    OnAction_SetPositionLogicIdAndQuery(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  }
}

void CCreaturePositioningGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
  if (mPositioningManagerId != kInvalidUniqueId) {
    if (CCreaturePositioningManagerGOC* const manager =
            const_cast< CCreaturePositioningManagerGOC* >(GetPositioningManagerGOC(mgr))) {
      manager->RemoveCreature(GetUniqueId());
    }
  }
  if (const rstl::ncrc_ptr< ICreaturePositionLogic > logic = GetCurrentLogic()) {
    logic->Deactivate(mgr);
  }
}

void CCreaturePositioningGOC::OnAction_SetPositionLogic(CStateManager& mgr, const CScriptMsg& msg,
                                                        const SLdrIntActionPayload& payload) {
  if (IsReallyActive()) {
    ChangePositioningLogic(mgr, payload.x8_);
  }
}

void CCreaturePositioningGOC::OnAction_SetPositionLogicAndQuery(CStateManager& mgr, const CScriptMsg& msg,
                                                                const SLdrIntActionPayload& payload) {
  if (IsReallyActive() && ChangePositioningLogic(mgr, payload.x8_)) {
    OnAction_QueryPositionLogic(mgr, msg);
  }
}

void CCreaturePositioningGOC::OnAction_QueryPositionLogic(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive()) {
    return;
  }
  {
    const SConnectionRange connections =
        GetConnectionRange(skSE_PositionLogicQueried, ETypedefInterfaceType(0x0ceae520));
    SConnectionRange::const_iterator it = connections.begin();
    const SConnectionRange::const_iterator end = connections.end();
    for (; it != end; ++it) {
      if (int(static_cast< const SLdrIntEventCriteria& >(*it->mCriteria).x8_) == mCurrentLogic) {
        QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(), msg.GetOriginator());
      }
    }
  }
  const SConnectionRange connections =
      GetConnectionRange(skSE_PositionLogicQueried2, ETypedefInterfaceType(0x0ceae520));
  SConnectionRange::const_iterator it = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  for (; it != end; ++it) {
    if (int(static_cast< const SLdrIntEventCriteria& >(*it->mCriteria).x8_) == mCurrentLogic) {
      QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(), msg.GetOriginator());
    }
  }
}

void CCreaturePositioningGOC::OnAction_SetPositionLogicId(CStateManager& mgr, const CScriptMsg& msg,
                                                          const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive()) {
    ChangePositioningLogic(mgr, payload.mValue);
  }
}

void CCreaturePositioningGOC::OnAction_SetPositionLogicIdAndQuery(CStateManager& mgr, const CScriptMsg& msg,
                                                                  const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive() && ChangePositioningLogic(mgr, payload.mValue)) {
    OnAction_QueryPositionLogic(mgr, msg);
  }
}

CCreaturePositioningGOC::CCreaturePositioningGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mThinkSlot(this, &CCreaturePositioningGOC::Think)
, mAnimationControllerId(kInvalidUniqueId)
, mNavigateBehaviorId(kInvalidUniqueId)
, mPathFindId(kInvalidUniqueId)
, mPositioningManagerId(kInvalidUniqueId)
, mTargetingId(kInvalidUniqueId)
, mAnchorPointId(kInvalidUniqueId)
, mSteeringId(kInvalidUniqueId)
, mCurrentLogic(-1)
, mGetTargetId()
, mTimeAtPosition(0.f)
, mTimeAwayFromPosition(0.f)
, mArrivalDistanceSquared(GetProperties().mArrivalDistance * GetProperties().mArrivalDistance)
, mTimeAtPositionLimit(0.f)
, mTimeWithoutValidPosition(0.f)
, mTimeSinceLogicChange(0.f)
, mThinkSuspended(false) {
  const SLdrCreaturePositioning& properties = GetProperties();
  mPositionLogics.reserve(properties.mPositionLogics.size());
  for (const rstl::rc_ptr< SLdrICreaturePositionLogic > logic : properties.mPositionLogics) {
    rstl::auto_ptr< ICreaturePositionLogic > made = ICreaturePositionLogic::BuildFromScriptData(logic);
    const rstl::ncrc_ptr< ICreaturePositionLogic > shared(made.owns() ? made.release() : nullptr);
    if (shared) {
      mPositionLogics.push_back(shared);
    }
  }
  if (mPositionLogics.size() > 0) {
    mCurrentLogic = 0;
  }
}

void CCreaturePositioningGOC::Think(CStateManager& mgr, float dt) {
  UpdateTimeAtPosition(mgr, dt);
  mTimeSinceLogicChange += dt;
  const rstl::ncrc_ptr< ICreaturePositionLogic > logic = GetCurrentLogic();
  if (!logic) {
    return;
  }
  const SLdrCreaturePositioning& properties = GetProperties();
  if (logic->IsDesiredPositionValid(mgr)) {
    mTimeWithoutValidPosition = 0.f;
  } else {
    mTimeWithoutValidPosition += dt;
    if (mTimeWithoutValidPosition >= properties.mMaxTimeWithoutValidPosition) {
      logic->ResetPosition(mgr);
    }
  }
  if (mTimeAtPosition > 0.f && properties.mMinTimeAtPosition > 0.f && mTimeAtPosition > mTimeAtPositionLimit) {
    logic->ResetPosition(mgr);
    ChooseTimeAtPositionLimit();
  }
  logic->Update(mgr, dt);
}

CCreaturePositioningGOC::~CCreaturePositioningGOC() {}

void CCreaturePositioningGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (!CacheRequiredComponents(mgr)) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
    return;
  }
  for (const rstl::ncrc_ptr< ICreaturePositionLogic >& logic : mPositionLogics) {
    if (!logic->EntityLoaded(mgr, GetUniqueId())) {
      mgr.ObjectManager().DeleteEntityRequest(*this);
      return;
    }
  }
  mSteeringId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_Steering));
  mPositioningManagerId = mgr.GameData()->GetCreaturePositioningManagerId();
  if (mPositioningManagerId != kInvalidUniqueId) {
    if (CCreaturePositioningManagerGOC* const manager =
            const_cast< CCreaturePositioningManagerGOC* >(GetPositioningManagerGOC(mgr))) {
      manager->AddCreature(GetUniqueId());
    }
  }
  ChooseTimeAtPositionLimit();
  if (CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, *EntityGOC(), kGOC_FSMController)) {
    controller->ConnectConnectFSM({this, &CCreaturePositioningGOC::ConnectFSM},
                                  CFSMControllerGOC::EConnectFSMPriority(1));
  }
}

bool CCreaturePositioningGOC::CacheRequiredComponents(const CStateManager& mgr) {
  mAnimationControllerId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_AnimationController));
  bool found = mAnimationControllerId != kInvalidUniqueId;
  mNavigateBehaviorId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureNavigateBehavior));
  found &= mNavigateBehaviorId != kInvalidUniqueId;
  mPathFindId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_PathFind));
  found &= mPathFindId != kInvalidUniqueId;
  mTargetingId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureTargeting));
  found &= mTargetingId != kInvalidUniqueId;
  return found;
}

void CCreaturePositioningGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("HasPositioningComponent"), {this, &CCreaturePositioningGOC::HasPositioningComponent}},
      {FSM_NAME("Positioning_ShouldNavigateToTarget"), {this, &CCreaturePositioningGOC::ShouldNavigateToTarget}},
      {FSM_NAME("Positioning_HeightAdjustmentNeeded"), {this, &CCreaturePositioningGOC::HeightAdjustmentNeeded}},
      {FSM_NAME("Positioning_IsCurrentPositionLogic"), {this, &CCreaturePositioningGOC::IsCurrentPositionLogic}},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));
  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("Positioning_UpdateNavigationTarget"), {this, &CCreaturePositioningGOC::UpdateNavigationTarget}},
      {FSM_NAME("Positioning_SetInitialLocomotionMode"), {this, &CCreaturePositioningGOC::SetInitialLocomotionMode}},
      {FSM_NAME("Positioning_UpdateLocomotionMode"), {this, &CCreaturePositioningGOC::UpdateLocomotionMode}},
      {FSM_NAME("Positioning_ChangePositioningLogic"), {this, &CCreaturePositioningGOC::ChangePositioningLogic}},
      {FSM_NAME("Positioning_ForceUpdatePositionLogic"), {this, &CCreaturePositioningGOC::ForceUpdatePositionLogic}},
  };
  machine.ConnectFunctions(functions, sizeof(functions) / sizeof(functions[0]));
}

void CCreaturePositioningGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  mAnchorPointId = FindLinkedComponent_if(mgr.GetObjectManager(), skSL_AnchorPoint, EComponentInterfaceType(0x044ed3d2),
                                          NGOCUtils::CIsActiveGOCPredicate());
  for (const rstl::ncrc_ptr< ICreaturePositionLogic >& logic : mPositionLogics) {
    if (!logic->AreaEntitiesLoaded(mgr)) {
      mgr.ObjectManager().DeleteEntityRequest(*this);
      return;
    }
  }
  if (const rstl::ncrc_ptr< ICreaturePositionLogic > logic = GetCurrentLogic()) {
    logic->Activate(mgr);
  }
}

void CCreaturePositioningGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  UpdateThinkHandles(mgr);
}

void CCreaturePositioningGOC::UpdateThinkHandles(CStateManager& mgr) {
  const bool active = IsReallyActive() && GetCurrentLogic() && !mThinkSuspended;
  mThinkSlot.SetActive(active);
}

bool CCreaturePositioningGOC::HasPositioningComponent(CStateManager& mgr, const CFSMProperties& properties) const {
  return true;
}

bool CCreaturePositioningGOC::ShouldNavigateToTarget(CStateManager& mgr, const CFSMProperties& properties) const {
  const rstl::optional_object< CVector3f > to = GetDesiredPosition();
  if (!to.valid()) {
    return false;
  }
  const bool ignoreHeight = GetProperties().mIgnoreHeight;
  if (!ignoreHeight && GetPathFindGOC(mgr)->GetSearch()->GetXC87() && HeightAdjustmentNeeded(mgr)) {
    return true;
  }
  return DistanceSquaredTo(*to) > mArrivalDistanceSquared;
}

bool CCreaturePositioningGOC::HeightAdjustmentNeeded(CStateManager& mgr, const CFSMProperties& properties) const {
  return HeightAdjustmentNeeded(mgr);
}

bool CCreaturePositioningGOC::HeightAdjustmentNeeded(const CStateManager& mgr) const {
  if (!GetPathFindGOC(mgr)->GetSearch()->GetXC87()) {
    return false;
  }
  CVector3f position = EntityGOC()->Placement().mTranslation;
  AdjustTeamPosHeight(position, mgr);
  return EntityGOC()->Placement().mTranslation.GetY() < position.GetY();
}

bool CCreaturePositioningGOC::IsCurrentPositionLogic(CStateManager& mgr, const CFSMProperties& properties) const {
  if (const SLdrFSMEditorTriggerWithIntegerData* const data =
          SLdrFSMEditorTriggerWithIntegerData::GetProperties(properties)) {
    return data->mValue == mCurrentLogic;
  }
  if (const SLdrFSMEditorTriggerWithDataEnumValue* const data =
          SLdrFSMEditorTriggerWithDataEnumValue::GetProperties(properties)) {
    const rstl::ncrc_ptr< ICreaturePositionLogic > logic = GetCurrentLogic();
    return logic ? data->xc_ == logic->GetCommonData().mLogicType : !data->xc_.IsValid();
  }
  return false;
}

void CCreaturePositioningGOC::UpdateNavigationTarget(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  const rstl::ncrc_ptr< ICreaturePositionLogic > logic = GetCurrentLogic();
  if (!logic) {
    return;
  }
  const rstl::optional_object< CVector3f > to = GetWaypointPosition();
  if (!to.valid()) {
    return;
  }
  CCreatureNavigateBehaviorGOC* const navigation =
      const_cast< CCreatureNavigateBehaviorGOC* >(GetNavigationBehavior(mgr));
  navigation->SetTargetPosition(*to);
  navigation->SetDesiredDistance(GetProperties().mArrivalDistance * 0.5f);
  const float distance = logic->GetMinimumDistanceFromTarget(mgr);
  const CEntityGOC* const target = distance > 0.f ? GetTargetingGOC(mgr)->GetTargetEntityGOC(mgr) : nullptr;
  CPathFindSearch* const search = GetPathFindGOC(mgr)->GetSearch();
  if (target != nullptr) {
    search->SetPositionToAvoid(target->Placement().mTranslation, distance + 1.f);
  } else {
    search->ClearPositionToAvoid();
  }
  if (!SamePosition(mNavigationTarget, to)) {
    mNavigationTarget = to;
    navigation->RequestUpdatedPath(mgr);
  }
}

void CCreaturePositioningGOC::SetInitialLocomotionMode(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  SetInitialLocomotionMode(mgr);
}

void CCreaturePositioningGOC::SetInitialLocomotionMode(CStateManager& mgr) {
  const rstl::ncrc_ptr< ICreaturePositionLogic > logic = GetCurrentLogic();
  if (!logic) {
    return;
  }
  mTimeSinceLogicChange = 0.f;
  CCreatureNavigateBehaviorGOC* const navigation =
      const_cast< CCreatureNavigateBehaviorGOC* >(GetNavigationBehavior(mgr));
  logic->SetInitialLocomotionMode(mgr, *navigation);
  rstl::optional_object< CVector3f > to;
  if (GetCurrentLogic()) {
    to = GetCurrentLogic()->GetDesiredPosition();
  }
  if (!to.valid() || navigation->GetLocomotionMode() == CPathFindNavigation::kLM_Directional) {
    return;
  }
  const SLdrLocomotionModeControl* const control = GetCurrentLogic()->GetLocomotionModeControl();
  if (control == nullptr || !navigation->SupportsDirectionalLocomotion()) {
    return;
  }
  CPathFindNavigation::ELocomotionMode mode = navigation->GetLocomotionMode();
  const float distance = (*to - EntityGOC()->Placement().mTranslation).MagSquared();
  const uint wayPoints = GetPathFindGOC(mgr)->GetSearch()->GetNumRemainingWayPoints();
  if (distance < control->x0_ * control->x0_ && wayPoints < 3) {
    mode = CPathFindNavigation::kLM_Directional;
  } else if (distance <= control->x4_ * control->x4_ && WillRequireTurnToFaceTargetAtDest(mgr, *to)) {
    mode = CPathFindNavigation::kLM_Directional;
  }
  navigation->SetLocomotionMode(mgr, mode);
}

void CCreaturePositioningGOC::UpdateLocomotionMode(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  UpdateLocomotionMode(mgr);
}

void CCreaturePositioningGOC::UpdateLocomotionMode(CStateManager& mgr) {
  const rstl::ncrc_ptr< ICreaturePositionLogic > logic = GetCurrentLogic();
  if (!logic) {
    return;
  }
  CCreatureNavigateBehaviorGOC* const navigation =
      const_cast< CCreatureNavigateBehaviorGOC* >(GetNavigationBehavior(mgr));
  logic->UpdateLocomotionMode(mgr, *navigation);
  const SLdrLocomotionModeControl* const control = logic->GetLocomotionModeControl();
  if (!navigation->Getx2f7()) {
    return;
  }
  const bool pathOver = navigation->IsPathOver(mgr);
  if (control == nullptr || pathOver) {
    return;
  }
  const CPathFindGOC* const pathFind = GetPathFindGOC(mgr);
  const CPathFindSearch* const search = pathFind->GetSearch();
  if (search->GetWayPoints().size() < 2) {
    return;
  }
  const CVector3f to = search->GetWayPoints()[search->GetWayPoints().size() - 1].GetPointWR();
  const float distance = (to - EntityGOC()->Placement().mTranslation).MagSquared();
  const uint wayPoints = pathFind->GetSearch()->GetNumRemainingWayPoints();
  const CPathFindNavigation::ELocomotionMode oldMode = navigation->GetLocomotionMode();
  TUniqueId target = GetTargetingGOC(mgr)->GetTargetId();
  const CSteeringGOC* const steering = GetSteeringGOC(mgr);
  const bool mayChange = mTimeSinceLogicChange >= control->x8_ && !pathFind->GetSearch()->Getxc83() &&
                         navigation->SupportsDirectionalLocomotion() && navigation->SupportsForwardLocomotion(mgr);
  const float nearDistance = control->x0_ * control->x0_;
  CPathFindNavigation::ELocomotionMode mode = oldMode;
  if (mayChange && navigation->GetLocomotionMode() == CPathFindNavigation::kLM_Forward) {
    if (steering != nullptr && !close_enough(steering->GetSeparation(), CVector3f::skZeroVector, 0.0001f)) {
      mode = CPathFindNavigation::kLM_Directional;
    }
    if (wayPoints < 3 && distance < nearDistance && WillRequireTurnToFaceTargetAtDest(mgr, to)) {
      mode = CPathFindNavigation::kLM_Directional;
    }
  } else if (mayChange && navigation->GetLocomotionMode() == CPathFindNavigation::kLM_Directional &&
             (steering == nullptr || close_enough(steering->GetSeparation(), CVector3f::skZeroVector, 0.0001f))) {
    mode = CPathFindNavigation::kLM_Forward;
    if (wayPoints < 3 && !(distance >= control->x4_ * control->x4_)) {
      mode = oldMode;
      if (!(distance < nearDistance) && search->GetWayPoints().size() < 3 &&
          pathFind->FacingPoint2D(to, control->mTurnToFaceTargetThreshold * (3.1415927f / 180.f)) &&
          !WillRequireTurnToFaceTargetAtDest(mgr, to)) {
        mode = CPathFindNavigation::kLM_Forward;
      }
    }
  }
  if (mode != navigation->GetLocomotionMode()) {
    navigation->SetLocomotionMode(mgr, mode);
    mTimeSinceLogicChange = 0.f;
  }
  if (wayPoints >= 3 && !(distance < nearDistance) && mode == CPathFindNavigation::kLM_Directional) {
    target = kInvalidUniqueId;
  }
  navigation->SetOrientationTarget(target);
}

void CCreaturePositioningGOC::ChangePositioningLogic(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  if (const SLdrFSMEditorFunctionWithIntegerData* const data =
          SLdrFSMEditorFunctionWithIntegerData::GetProperties(properties)) {
    ChangePositioningLogic(mgr, data->xc_);
  } else if (const SLdrFSMEditorFunctionWithDataEnumValue* const data =
                 SLdrFSMEditorFunctionWithDataEnumValue::GetProperties(properties)) {
    ChangePositioningLogic(mgr, data->xc_);
  } else if (const SLdrFSMEditorAutoVarFunction* const data = SLdrFSMEditorAutoVarFunction::GetProperties(properties)) {
    const rstl::optional_object< float > logic =
        GetAnimationControllerGOC(mgr)->GetAnimationController().GetAutoVarFSM().GetReal32FromVar(data->mVariable);
    if (logic.valid()) {
      ChangePositioningLogic(mgr, int(*logic));
    }
  }
}

bool CCreaturePositioningGOC::ChangePositioningLogic(CStateManager& mgr, int logic) {
  if (logic >= mPositionLogics.size()) {
    return false;
  }
  if (logic < 0) {
    ClearPositioningLogic(mgr);
    return true;
  }
  if (GetCurrentLogic() == mPositionLogics[logic]) {
    return false;
  }
  ChangePositioningLogic_Internal(mgr, logic);
  return true;
}

bool CCreaturePositioningGOC::ChangePositioningLogic(CStateManager& mgr, const CDataEnumValue& logicType) {
  if (!logicType.IsValid()) {
    ClearPositioningLogic(mgr);
    return true;
  }
  for (int i = 0; i < mPositionLogics.size(); ++i) {
    if (mPositionLogics[i]->GetCommonData().mLogicType == logicType) {
      ChangePositioningLogic_Internal(mgr, i);
      return true;
    }
  }
  return false;
}

void CCreaturePositioningGOC::ForceUpdatePositionLogic(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  ForceUpdatePositionLogic(mgr, dt);
}

void CCreaturePositioningGOC::ForceUpdatePositionLogic(CStateManager& mgr, float dt) {
  if (const rstl::ncrc_ptr< ICreaturePositionLogic > logic = GetCurrentLogic()) {
    logic->Update(mgr, dt);
  }
}

const rstl::optional_object< CVector3f > CCreaturePositioningGOC::GetDesiredPosition() const {
  if (const rstl::ncrc_ptr< ICreaturePositionLogic > logic = GetCurrentLogic()) {
    return GetCurrentLogic()->GetDesiredPosition();
  }
  return rstl::optional_object< CVector3f >();
}

const CPathFindGOC* CCreaturePositioningGOC::GetPathFindGOC(const CStateManager& mgr) const {
  return CPathFindGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mPathFindId));
}

const rstl::optional_object< CVector3f > CCreaturePositioningGOC::GetWaypointPosition() const {
  if (const rstl::ncrc_ptr< ICreaturePositionLogic > logic = GetCurrentLogic()) {
    return GetCurrentLogic()->GetWaypointPosition();
  }
  return rstl::optional_object< CVector3f >();
}

const CCreatureTargetingGOC* CCreaturePositioningGOC::GetTargetingGOC(const CStateManager& mgr) const {
  return CCreatureTargetingGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mTargetingId));
}

const CAnimationControllerGOC* CCreaturePositioningGOC::GetAnimationControllerGOC(const CStateManager& mgr) const {
  return CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAnimationControllerId));
}

bool CCreaturePositioningGOC::RestoreDefaultPositioningLogic(CStateManager& mgr) {
  if (mPositionLogics.size() > 0 && GetCurrentLogic() != mPositionLogics[0]) {
    ChangePositioningLogic_Internal(mgr, 0);
    return true;
  }
  return false;
}

void CCreaturePositioningGOC::SuspendThink(CStateManager& mgr, bool suspend) {
  mThinkSuspended = suspend;
  UpdateThinkHandles(mgr);
}

void CCreaturePositioningGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  UpdateThinkHandles(mgr);
  const rstl::ncrc_ptr< ICreaturePositionLogic > logic = GetCurrentLogic();
  if (IsReallyActive()) {
    if (logic) {
      logic->Activate(mgr);
    }
    return;
  }
  if (logic) {
    logic->Deactivate(mgr);
  }
  if (CCreaturePositioningManagerGOC* const manager =
          const_cast< CCreaturePositioningManagerGOC* >(GetPositioningManagerGOC(mgr))) {
    manager->RemoveCreature(GetUniqueId());
  }
}

NGeneration::EResetResult CCreaturePositioningGOC::ResetForGeneration(CStateManager& mgr,
                                                                      const NGeneration::SGenerateOptions& options) {
  if (!CacheRequiredComponents(mgr)) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
    return NGeneration::EResetResult(0);
  }
  for (const rstl::ncrc_ptr< ICreaturePositionLogic >& logic : mPositionLogics) {
    if (!logic->EntityLoaded(mgr, GetUniqueId())) {
      mgr.ObjectManager().DeleteEntityRequest(*this);
      return NGeneration::EResetResult(0);
    }
  }
  mSteeringId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_Steering));
  mPositioningManagerId = mgr.GameData()->GetCreaturePositioningManagerId();
  if (CCreaturePositioningManagerGOC* const manager =
          const_cast< CCreaturePositioningManagerGOC* >(GetPositioningManagerGOC(mgr))) {
    manager->AddCreature(GetUniqueId());
  }
  ChooseTimeAtPositionLimit();
  mAnchorPointId = FindLinkedComponent_if(mgr.GetObjectManager(), skSL_AnchorPoint, EComponentInterfaceType(0x044ed3d2),
                                          NGOCUtils::CIsActiveGOCPredicate());
  for (const rstl::ncrc_ptr< ICreaturePositionLogic >& logic : mPositionLogics) {
    if (!logic->AreaEntitiesLoaded(mgr)) {
      mgr.ObjectManager().DeleteEntityRequest(*this);
      return NGeneration::EResetResult(0);
    }
  }
  if (const rstl::ncrc_ptr< ICreaturePositionLogic > logic = GetCurrentLogic()) {
    logic->Activate(mgr);
  }
  return NGeneration::EResetResult(0);
}

void CCreaturePositioningGOC::UpdateTimeAtPosition(const CStateManager& mgr, float dt) {
  if (const CCreatureDeployActionBehaviorGOC* const deployAction = FindComponent< CCreatureDeployActionBehaviorGOC >(
          const_cast< CStateManager& >(mgr), *EntityGOC(), kGOC_CreatureDeployActionBehavior)) {
    if (deployAction->IsDeployingAction()) {
      return;
    }
  }
  if (HasDesiredPosition() && DistanceSquaredTo(*GetCurrentLogic()->GetDesiredPosition()) < mArrivalDistanceSquared) {
    mTimeAtPosition += dt;
    mTimeAwayFromPosition = 0.f;
  } else {
    mTimeAtPosition = 0.f;
    mTimeAwayFromPosition += dt;
  }
}

TUniqueId CCreaturePositioningGOC::GetTargetId(const CStateManager& mgr) const {
  if (mGetTargetId) {
    return mGetTargetId();
  }
  return GetTargetingGOC(mgr)->GetTargetId();
}

bool CCreaturePositioningGOC::IsPositionReserved(const CStateManager& mgr, const CVector3f& position,
                                                 float radius) const {
  const CCreaturePositioningManagerGOC* const manager = GetPositioningManagerGOC(mgr);
  return manager != nullptr && manager->IsPositionReserved(mgr, position, radius, GetUniqueId());
}

const CCreaturePositioningManagerGOC*
CCreaturePositioningGOC::GetPositioningManagerGOC(const CStateManager& mgr) const {
  return CCreaturePositioningManagerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mPositioningManagerId));
}

bool CCreaturePositioningGOC::ReservePosition(const CStateManager& mgr, const CVector3f& position) {
  return ReservePosition(mgr, position, GetProperties().mCollisionRadius);
}

bool CCreaturePositioningGOC::ReservePosition(const CStateManager& mgr, const CVector3f& position, float radius) {
  CCreaturePositioningManagerGOC* const manager =
      const_cast< CCreaturePositioningManagerGOC* >(GetPositioningManagerGOC(mgr));
  return manager != nullptr && manager->ReservePosition(mgr, position, radius, GetUniqueId());
}

void CCreaturePositioningGOC::ForceReservePosition(const CStateManager& mgr, const CVector3f& position) {
  ForceReservePosition(mgr, position, GetProperties().mCollisionRadius);
}

void CCreaturePositioningGOC::ForceReservePosition(const CStateManager& mgr, const CVector3f& position, float radius) {
  if (CCreaturePositioningManagerGOC* const manager =
          const_cast< CCreaturePositioningManagerGOC* >(GetPositioningManagerGOC(mgr))) {
    manager->ForceReservePosition(mgr, position, radius, GetUniqueId());
  }
}

void CCreaturePositioningGOC::FreePosition(const CStateManager& mgr, const CVector3f& position) {
  if (CCreaturePositioningManagerGOC* const manager =
          const_cast< CCreaturePositioningManagerGOC* >(GetPositioningManagerGOC(mgr))) {
    manager->FreePosition(mgr, position, GetUniqueId());
  }
}

bool CCreaturePositioningGOC::FindReservationForOwner(const CStateManager& mgr,
                                                      CCreaturePositioningManagerGOC::SReservedPosition& out) const {
  const CCreaturePositioningManagerGOC* const manager = GetPositioningManagerGOC(mgr);
  return manager != nullptr && manager->FindReservedPositionForOwner(GetUniqueId(), out);
}

void CCreaturePositioningGOC::ChangePositioningLogic_Internal(CStateManager& mgr, int logic) {
  if (const rstl::ncrc_ptr< ICreaturePositionLogic > old = GetCurrentLogic()) {
    old->Deactivate(mgr);
  }
  mCurrentLogic = logic;
  if (const rstl::ncrc_ptr< ICreaturePositionLogic > current = GetCurrentLogic()) {
    current->Activate(mgr);
  }
  mTimeAtPosition = 0.f;
  mTimeAwayFromPosition = 0.f;
  mTimeWithoutValidPosition = 0.f;
  {
    const SConnectionRange connections =
        GetConnectionRange(skSE_PositionLogicChanged, ETypedefInterfaceType(0x0ceae520));
    SConnectionRange::const_iterator it = connections.begin();
    const SConnectionRange::const_iterator end = connections.end();
    for (; it != end; ++it) {
      if (int(static_cast< const SLdrIntEventCriteria& >(*it->mCriteria).x8_) == mCurrentLogic) {
        QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(),
                                         NScriptMsg::SOriginator(GetUniqueId()));
      }
    }
  }
  const rstl::ncrc_ptr< ICreaturePositionLogic > current = GetCurrentLogic();
  if (!current) {
    const SConnectionRange connections =
        GetConnectionRange(skSE_PositionLogicIdChanged, ETypedefInterfaceType(0xa62a133d));
    SConnectionRange::const_iterator it = connections.begin();
    const SConnectionRange::const_iterator end = connections.end();
    for (; it != end; ++it) {
      if (!static_cast< const SLdrDataEnumValueEventCriteria& >(*it->mCriteria).x8_.IsValid()) {
        QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(),
                                         NScriptMsg::SOriginator(GetUniqueId()));
      }
    }
  } else {
    const SLdrCommonPositioningData& data = current->GetCommonData();
    const SConnectionRange connections =
        GetConnectionRange(skSE_PositionLogicIdChanged, ETypedefInterfaceType(0xa62a133d));
    SConnectionRange::const_iterator it = connections.begin();
    const SConnectionRange::const_iterator end = connections.end();
    for (; it != end; ++it) {
      if (static_cast< const SLdrDataEnumValueEventCriteria& >(*it->mCriteria).x8_ == data.mLogicType) {
        QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(),
                                         NScriptMsg::SOriginator(GetUniqueId()));
      }
    }
  }
}

void CCreaturePositioningGOC::SetDesiredPosition(CStateManager& mgr, const CVector3f& position) {
  if (const rstl::ncrc_ptr< ICreaturePositionLogic > logic = GetCurrentLogic()) {
    logic->SetDesiredPosition(mgr, position);
  }
}

void CCreaturePositioningGOC::AdjustTeamPosHeight(CVector3f& position, const CStateManager& mgr) const {
  const CEntityGOC* const target = GetTargetingGOC(mgr)->GetTargetEntityGOC(mgr);
  GetPathFindGOC(mgr)->AdjustCreatureUp(mgr, position, target, rstl::optional_object< float >());
}

const CCreatureNavigateBehaviorGOC* CCreaturePositioningGOC::GetNavigationBehavior(const CStateManager& mgr) const {
  return CCreatureNavigateBehaviorGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mNavigateBehaviorId));
}

const CSteeringGOC* CCreaturePositioningGOC::GetSteeringGOC(const CStateManager& mgr) const {
  return CSteeringGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mSteeringId));
}

const CAnimationControllerProxy* CCreaturePositioningGOC::GetAnimationControllerProxy(const CStateManager& mgr) const {
  return CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAnimationControllerId))
      ->GetProxy();
}

bool CCreaturePositioningGOC::WillRequireTurnToFaceTargetAtDest(const CStateManager& mgr,
                                                                const CVector3f& position) const {
  const rstl::ncrc_ptr< ICreaturePositionLogic > logic = GetCurrentLogic();
  const SLdrLocomotionModeControl* const control = logic ? logic->GetLocomotionModeControl() : nullptr;
  if (control == nullptr) {
    return false;
  }
  const CEntityGOC* const target = GetTargetingGOC(mgr)->GetTargetEntityGOC(mgr);
  if (target == nullptr) {
    return false;
  }
  const CVector3f& translation = EntityGOC()->Placement().mTranslation;
  const float distance =
      CVector2f(position.GetX() - translation.GetX(), position.GetZ() - translation.GetZ()).Magnitude();
  CVector3f facing = position - translation;
  if (!facing.IsNormalizable()) {
    facing = EntityGOC()->Placement().mTransform.GetColumn(2);
  }
  const float time =
      GetNavigationBehavior(mgr)->CalculateTimeToMoveDistance(mgr, CPathFindNavigation::kLM_Forward, distance);
  const CVector3f toTarget = NActorTargeting::GetDesiredFaceTargetDir(mgr, *target, position, time);
  return !CVector2f::IsAngleBetweenLessThan(CVector2f(facing.GetX(), facing.GetZ()),
                                            CVector2f(toTarget.GetX(), toTarget.GetZ()),
                                            CRelAngle::FromDegrees(control->mTurnToFaceTargetThreshold));
}

COMPONENT_CONSTRUCT(CCreaturePositioningGOC)
COMPONENT_SIZE(CCreaturePositioningGOC)
