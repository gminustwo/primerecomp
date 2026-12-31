#include "MetroidPrime/Components/CCreatureTurnProceduralGOC.hpp"

#include "Kyoto/CRandom16.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CCreatureTargetingGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureTurnProcedural.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/reserve_more.hpp"

static const NScriptMsg::EScriptLink skTurnSlave = {0xfaf04946}; // the name is a guess

COMPONENT_CASTS_SOURCE(CCreatureTurnProceduralGOC, 0x7fcbc2ad)

CCreatureTurnProceduralGOC::CCreatureTurnProceduralGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mThinkSlot(*this, &CCreatureTurnProceduralGOC::Think)
, mSteeringId(kInvalidUniqueId)
, mTargetingId(kInvalidUniqueId)
, mTimeUntilTurn(0.f)
, mEnabled(false) {}

COMPONENT_TYPE_SOURCE(CCreatureTurnProceduralGOC, 0x7fcbc2ad)

void CCreatureTurnProceduralGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0xa1d17a7e:
    OnAction_AddTurnSlave(mgr, msg);
    break;
  case 0xa30614c3:
    OnAction_RemoveTurnSlave(mgr, msg);
    break;
  }
}

void CCreatureTurnProceduralGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

void CCreatureTurnProceduralGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

void CCreatureTurnProceduralGOC::OnAction_AddTurnSlave(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive()) {
    return;
  }
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(msg.GetOriginator().mId);
  const TUniqueId id = component != nullptr ? component->GetEntityUniqueId() : kInvalidUniqueId;
  if (rstl::find(mSlaves.begin(), mSlaves.end(), id) == mSlaves.end()) {
    rstl::reserve_more(mSlaves, 1);
    mSlaves.push_back(id);
  }
}

void CCreatureTurnProceduralGOC::OnAction_RemoveTurnSlave(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive()) {
    return;
  }
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(msg.GetOriginator().mId);
  const TUniqueId id = component != nullptr ? component->GetEntityUniqueId() : kInvalidUniqueId;
  const rstl::vector< TUniqueId >::iterator slave = rstl::find(mSlaves.begin(), mSlaves.end(), id);
  if (slave != mSlaves.end()) {
    mSlaves.erase(slave);
  }
}

void CCreatureTurnProceduralGOC::Think(CStateManager& mgr, float dt) {
  mTimeUntilTurn = CMath::FastMax(0.f, mTimeUntilTurn - dt);
  CSteeringGOC& steering = const_cast< CSteeringGOC& >(*GetSteeringComponent(mgr));
  if (steering.GetFaceTargetMode() == CSteeringGOC::kFTM_Rotate) {
    if (ShouldEndTurn(mgr)) {
      steering.SetFaceTargetMode(CSteeringGOC::kFTM_None);
      const SLdrMinMaxDouble& pause = Properties< SLdrCreatureTurnProcedural >().mMinMaxDouble;
      mTimeUntilTurn = EntityGOC()->GetArea()->Random().RangeF(pause.mMin, pause.mMax);
    }
  } else if (ShouldTurn(mgr)) {
    steering.SetFaceTargetMode(CSteeringGOC::kFTM_Rotate);
  }
  SetSlaveTurnMode(mgr, steering.GetFaceTargetMode());
}

CCreatureTurnProceduralGOC::~CCreatureTurnProceduralGOC() {}

bool CCreatureTurnProceduralGOC::SetupRequiredComponents(const CStateManager& mgr) {
  mSteeringId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_Steering));
  mTargetingId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureTargeting));
  return mSteeringId != kInvalidUniqueId && mTargetingId != kInvalidUniqueId;
}

void CCreatureTurnProceduralGOC::ConnectCreatureFunctors(CStateManager& mgr) {
  if (CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, *EntityGOC(), kGOC_FSMController)) {
    controller->ConnectConnectFSM({this, &CCreatureTurnProceduralGOC::ConnectFSM},
                                  CFSMControllerGOC::EConnectFSMPriority(1));
  }
}

void CCreatureTurnProceduralGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("TurnProcedural_IsEnabled"), {this, &CCreatureTurnProceduralGOC::IsEnabled}},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));
  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("TurnProcedural_Enable"), {this, &CCreatureTurnProceduralGOC::Enable}},
      {FSM_NAME("TurnProcedural_Disable"), {this, &CCreatureTurnProceduralGOC::Disable}},
  };
  machine.ConnectFunctions(functions, sizeof(functions) / sizeof(functions[0]));
}

bool CCreatureTurnProceduralGOC::IsEnabled(CStateManager& mgr, const CFSMProperties& properties) const {
  return mEnabled;
}

void CCreatureTurnProceduralGOC::Enable(CStateManager& mgr, const CFSMProperties& properties, const float dt) {
  Enable();
}

void CCreatureTurnProceduralGOC::Enable() {
  if (!mEnabled) {
    mEnabled = true;
    mThinkSlot.SetActive(ShouldThink());
  }
}

void CCreatureTurnProceduralGOC::Disable(CStateManager& mgr, const CFSMProperties& properties, const float dt) {
  Disable(mgr);
}

void CCreatureTurnProceduralGOC::Disable(CStateManager& mgr) {
  if (mEnabled) {
    mEnabled = false;
    CSteeringGOC& steering = const_cast< CSteeringGOC& >(*GetSteeringComponent(mgr));
    steering.SetFaceTargetMode(CSteeringGOC::kFTM_None);
    SetSlaveTurnMode(mgr, steering.GetFaceTargetMode());
    mThinkSlot.SetActive(ShouldThink());
  }
}

void CCreatureTurnProceduralGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (!SetupRequiredComponents(mgr)) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
    return;
  }
  ConnectCreatureFunctors(mgr);
  FindLinkedObjects(mgr.GetObjectManager(), skTurnSlave, mSlaves);
}

void CCreatureTurnProceduralGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(ShouldThink());
}

bool CCreatureTurnProceduralGOC::ShouldThink() const {
  return IsReallyActive() && mEnabled;
}

void CCreatureTurnProceduralGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  mTimeUntilTurn = 0.f;
  mSlaves.clear();
  FindLinkedObjects(mgr.GetObjectManager(), skTurnSlave, mSlaves);
}

bool CCreatureTurnProceduralGOC::ShouldEndTurn(const CStateManager& mgr) const {
  if (!mEnabled || !GetSteeringComponent(mgr)->AllowTurnToFaceTarget(mgr)) {
    return true;
  }
  static const CRelAngle skMaxAngle = CRelAngle::FromDegrees(1.f); // the name is a guess
  return GetTurnAngle(mgr).AsRadians() <= skMaxAngle.AsRadians();
}

bool CCreatureTurnProceduralGOC::ShouldTurn(const CStateManager& mgr) const {
  if (ShouldEndTurn(mgr)) {
    return false;
  }
  const float angle = GetTurnAngle(mgr).AsDegrees();
  const SLdrCreatureTurnProcedural& properties = Properties< SLdrCreatureTurnProcedural >();
  if (angle >= properties.x14_) {
    return true;
  }
  return !(mTimeUntilTurn > 0.f) && angle >= properties.x10_;
}

void CCreatureTurnProceduralGOC::SetSlaveTurnMode(CStateManager& mgr, CSteeringGOC::EFaceTargetMode mode) {
  for (const TUniqueId& id : mSlaves) {
    const CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(id);
    if (component != nullptr && component->EntityGOC() != nullptr) {
      if (CSteeringGOC* const steering = FindComponent< CSteeringGOC >(mgr, *component->EntityGOC(), kGOC_Steering)) {
        steering->SetFaceTargetMode(mode);
      }
    }
  }
}

const CRelAngle CCreatureTurnProceduralGOC::GetTurnAngle(const CStateManager& mgr) const {
  if (const CEntityGOC* const target = GetTargetingComponent(mgr)->GetTargetEntityGOC(mgr)) {
    const CTransform4f& xf = EntityGOC()->Placement().mTransform;
    const CVector3f& position = EntityGOC()->Placement().mTranslation;
    const CVector3f& targetPosition = target->Placement().mTranslation;
    const CVector2f way(targetPosition.GetX() - position.GetX(), targetPosition.GetZ() - position.GetZ());
    const CVector2f forward(xf.GetColumn(2).GetX(), xf.GetColumn(2).GetZ());
    return CRelAngle::FromRadians(CVector2f::GetAngleDiff(way, forward));
  }
  return CRelAngle::FromRadians(0.f);
}

const CCreatureTargetingGOC* CCreatureTurnProceduralGOC::GetTargetingComponent(const CStateManager& mgr) const {
  return CCreatureTargetingGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mTargetingId));
}

const CSteeringGOC* CCreatureTurnProceduralGOC::GetSteeringComponent(const CStateManager& mgr) const {
  return CSteeringGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mSteeringId));
}

COMPONENT_CONSTRUCT(CCreatureTurnProceduralGOC)
COMPONENT_SIZE(CCreatureTurnProceduralGOC)
