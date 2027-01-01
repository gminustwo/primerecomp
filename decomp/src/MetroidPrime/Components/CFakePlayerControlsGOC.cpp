#include "MetroidPrime/Components/CFakePlayerControlsGOC.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NControlMapper.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFakePlayerControls.hpp"

static const NScriptMsg::EScriptLink skPhysics = {0x98b5f161}; // the name is a guess

COMPONENT_CASTS_SOURCE(CFakePlayerControlsGOC, 0x4ec5fa3a)

CFakePlayerControlsGOC::CFakePlayerControlsGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CFakePlayerControlsGOC::Think)
, x80_(kInvalidUniqueId) {}

CFakePlayerControlsGOC::~CFakePlayerControlsGOC() {}

COMPONENT_TYPE_SOURCE(CFakePlayerControlsGOC, 0x4ec5fa3a)

COMPONENT_INTERFACE_SOURCE(CFakePlayerControlsGOC, 0x4ec5fa3a)

void CFakePlayerControlsGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  }
}

void CFakePlayerControlsGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(IsReallyActive());
}

void CFakePlayerControlsGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

void CFakePlayerControlsGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

void CFakePlayerControlsGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  x80_ = FindLinkedObject(mgr.GetObjectManager(), skPhysics);
}

void CFakePlayerControlsGOC::Think(CStateManager& mgr, float dt) {
  const CCommandFrame& commands = mgr.GetCommandFrame();
  const CFinalInput& input = mgr.GetFinalInput();
  const float forward = commands.GetAnalogInput(NControlCommands::GetDataEnumValueForCommand(NControlCommands::kC_None),
                                                input, CCommandFrame::kFM_Filtered);
  const float backward = commands.GetAnalogInput(
      NControlCommands::GetDataEnumValueForCommand(NControlCommands::kC_None), input, CCommandFrame::kFM_Filtered);
  const bool jump = commands.GetDigitalPressedInput(
      NControlCommands::GetDataEnumValueForCommand(NControlCommands::kC_JumpOrBoost), input,
      CCommandFrame::kFM_Filtered);
  CDynamicActorCollisionGOC* const physics =
      CDynamicActorCollisionGOC::CastToPtr(mgr.ObjectManager().ComponentById(x80_));
  if (physics == nullptr) {
    return;
  }
  CPhysicsObject* const object = physics->PhysicsObject(mgr);
  if (object == nullptr) {
    return;
  }
  const SLdrFakePlayerControls& properties = Properties< SLdrFakePlayerControls >();
  CPhysicsState& state = object->State();
  state.AddImpulse((forward - backward) * dt * properties.x8_ * EntityGOC()->Placement().mTransform.GetColumn(2));
  CVector3f velocity = state.GetVelocity();
  static const float skMaxChange = properties.x8_;
  const float change =
      velocity.GetX() * (state.GetObjectState() == CPhysicsState::kOS_OnGround ? 0.04f : 0.01f) - velocity.GetX();
  velocity.SetX(-CMath::FastMin(CMath::FastMax(-skMaxChange, change), skMaxChange));
  state.SetVelocity(velocity);
  if (jump && state.GetObjectState() == CPhysicsState::kOS_OnGround) {
    state.AddImpulse(properties.xc_ * dt * CVector3f::skUpVector);
    physics->SetMovementType(mgr, CDynamicActorCollisionGOC::kMT_Unknown1);
  }
}

COMPONENT_CONSTRUCT(CFakePlayerControlsGOC)
COMPONENT_SIZE(CFakePlayerControlsGOC)
