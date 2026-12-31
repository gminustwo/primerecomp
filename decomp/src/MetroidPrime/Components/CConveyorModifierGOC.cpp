#include "MetroidPrime/Components/CConveyorModifierGOC.hpp"

#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CUniqueIdEnumerator.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/IPhysicsGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrConveyorModifier.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/IRenderMethod.hpp"

// The names are guesses.
static NScriptMsg::EScriptEvent skSE_Started = {0xdcb3908c};
static NScriptMsg::EScriptEvent skSE_Stopped = {0xfcb4469d};
static NScriptMsg::EScriptLink skSL_Conveyor = {0xbb017e86};
static const EComponentInterfaceType skPhysicsInterface = EComponentInterfaceType(0xfbbdacd);

static inline float WrapAngle(float angle) {
  const float rest = angle - float(int(angle * 0.15915494f)) * 6.2831855f;
  return rest < 0.f ? rest + 6.2831855f : rest;
}

COMPONENT_CASTS_SOURCE(CConveyorModifierGOC, 0x1eb2749f)

COMPONENT_TYPE_SOURCE(CConveyorModifierGOC, 0x1eb2749f)

COMPONENT_INTERFACE_SOURCE(CConveyorModifierGOC, 0x1eb2749f)

void CConveyorModifierGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x2dbf99ed:
    OnAction_FullStart(mgr, msg);
    break;
  case 0x3be57e88:
    OnAction_FullStop(mgr, msg);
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
  case 0xab03eb4e:
    OnAction_Stop(mgr, msg);
    break;
  case 0xee636816:
    OnAction_Start(mgr, msg);
    break;
  }
}

void CConveyorModifierGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(false);
}

void CConveyorModifierGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

CConveyorModifierGOC::CConveyorModifierGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CConveyorModifierGOC::Think)
, mTime(0.f)
, mVelocity(CVector3f::skZeroVector)
, mState(kCS_Stopped) {}

CConveyorModifierGOC::~CConveyorModifierGOC() {}

void CConveyorModifierGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  CacheConveyorVelocity();
}

void CConveyorModifierGOC::CacheConveyorVelocity() {
  const SLdrConveyorModifier& properties = Properties< SLdrConveyorModifier >();
  CVector3f direction = properties.x8_;
  if (direction.IsNormalizable() && !(__builtin_fabsf(direction.MagSquared() - 1.f) < 1e-5f)) {
    direction.Normalize();
  }
  mVelocity = AsReal(properties.xd8_) * direction;
}

void CConveyorModifierGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  SetupAnimationStates(mgr);
  if (Properties< SLdrConveyorModifier >().xe9_) {
    SetupDefaultRotations(mgr);
    ChangeConveyorState(mgr, kCS_Running);
  }
}

void CConveyorModifierGOC::SetupAnimationStates(CStateManager& mgr) {
  const SLdrConveyorModifier& properties = Properties< SLdrConveyorModifier >();
  if (properties.x88_.size() == 0 || properties.x88_.size() != properties.xb0_.size()) {
    return;
  }
  int count = 0;
  for (SScriptLinkList::const_iterator it = GetLinks().begin(), end = GetLinks().end(); it != end; ++it) {
    if (it->mLink == skSL_Conveyor) {
      ++count;
    }
  }
  mAnimationStates = rstl::vector< SAnimationState >();
  mAnimationStates.reserve(count);
  for (SScriptLinkList::const_iterator it = GetLinks().begin(); it != GetLinks().end(); ++it) {
    if (!(it->mLink == skSL_Conveyor)) {
      continue;
    }
    mAnimationStates.push_back(SAnimationState());
    SAnimationState& state = mAnimationStates.back();
    CGameObjectComponent* const component =
        mgr.ObjectManager().ComponentById(mgr.GetObjectManager().GetUniqueIdForEditorId(it->mTarget.mEditorId));
    CEntityGOC* const entity = component != nullptr ? component->EntityGOC() : nullptr;
    IRenderMethod* const render = entity != nullptr ? entity->FirstRenderMethod(mgr) : nullptr;
    CChar* const character = render != nullptr ? render->Character() : nullptr;
    if (character == nullptr) {
      continue;
    }
    state.mRollers.reserve(Properties< SLdrConveyorModifier >().xb0_.size());
    for (int i = 0; i < Properties< SLdrConveyorModifier >().xb0_.size(); ++i) {
      const int center = character->GetNodeId(Properties< SLdrConveyorModifier >().x88_[i], NAnim::EAttrSpace(3));
      const int edge = character->GetNodeId(Properties< SLdrConveyorModifier >().xb0_[i], NAnim::EAttrSpace(3));
      if (center == -1 || edge == -1) {
        continue;
      }
      CTransform4f edgeXf = CTransform4f::skIdentity;
      CTransform4f centerXf = edgeXf;
      if (character->GetLocalBindPoseTransform(&centerXf, center) &&
          character->GetLocalBindPoseTransform(&edgeXf, edge)) {
        const CVector3f& scale = entity->Placement().mScale;
        const CVector3f offset((edgeXf.Get(0, 3) - centerXf.Get(0, 3)) * scale.GetX(),
                               (edgeXf.Get(1, 3) - centerXf.Get(1, 3)) * scale.GetY(),
                               (edgeXf.Get(2, 3) - centerXf.Get(2, 3)) * scale.GetZ());
        state.mRollers.push_back(SRoller(center, offset.Magnitude()));
      }
    }
  }
}

void CConveyorModifierGOC::SetupDefaultRotations(CStateManager& mgr) {
  if (mAnimationStates.empty()) {
    return;
  }
  SAnimationState* state = mAnimationStates.data();
  for (SScriptLinkList::const_iterator it = GetLinks().begin(); it != GetLinks().end(); ++it) {
    if (!(it->mLink == skSL_Conveyor)) {
      continue;
    }
    CGameObjectComponent* const component =
        mgr.ObjectManager().ComponentById(mgr.GetObjectManager().GetUniqueIdForEditorId(it->mTarget.mEditorId));
    CEntityGOC* const entity = component != nullptr ? component->EntityGOC() : nullptr;
    if (entity == nullptr) {
      continue;
    }
    SAnimationState& current = *state++;
    IRenderMethod* const render = entity->FirstRenderMethod(mgr);
    CChar* const character = render != nullptr ? render->Character() : nullptr;
    if (character != nullptr) {
      current.mUvPhase = render->GetCachedAnimUvPhase();
      character->BuildPose();
      for (SRoller& roller : current.mRollers) {
        roller.mRotation = CAxisAngle::FromTransform4f(character->GetTransform(roller.mNode));
      }
    }
  }
}

void CConveyorModifierGOC::ChangeConveyorState(CStateManager& mgr, EConveyorState state) {
  if (mState == state) {
    return;
  }
  switch (state) {
  case kCS_Stopped:
    QueueScriptMsgs(skSE_Stopped, mgr);
    mThinkSlot.SetActive(false);
    break;
  case kCS_Starting: {
    const bool active = IsReallyActive();
    SetupDefaultRotations(mgr);
    mThinkSlot.SetActive(active);
    mTime = 0.f;
    break;
  }
  case kCS_Stopping:
    mThinkSlot.SetActive(IsReallyActive());
    mTime = 0.f;
    break;
  case kCS_Running:
    mThinkSlot.SetActive(IsReallyActive());
    QueueScriptMsgs(skSE_Started, mgr);
    break;
  }
  mState = state;
}

void CConveyorModifierGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(IsReallyActive() && mState != kCS_Stopped);
}

void CConveyorModifierGOC::OnAction_Start(CStateManager& mgr, const CScriptMsg& msg) {
  ChangeConveyorState(mgr, kCS_Starting);
}

void CConveyorModifierGOC::OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg) {
  ChangeConveyorState(mgr, kCS_Stopping);
}

void CConveyorModifierGOC::OnAction_FullStart(CStateManager& mgr, const CScriptMsg& msg) {
  ChangeConveyorState(mgr, kCS_Running);
}

void CConveyorModifierGOC::OnAction_FullStop(CStateManager& mgr, const CScriptMsg& msg) {
  SetConveyorVelocity(mgr, CVector3f::skZeroVector, 0.f);
  ChangeConveyorState(mgr, kCS_Stopped);
}

void CConveyorModifierGOC::Think(CStateManager& mgr, float dt) {
  const SLdrConveyorModifier& properties = Properties< SLdrConveyorModifier >();
  float part = 0.f;
  switch (mState) {
  case kCS_Starting: {
    const float duration = AsReal(properties.xdc_);
    if (properties.x18_.GetKnotCount() == 0) {
      part = !(__builtin_fabsf(duration) < 1e-5f) ? CMath::FastMin(mTime / duration, 1.f) : 0.f;
    } else {
      part = properties.x18_.EvaluateAt(mTime, nullptr);
    }
    mTime += dt;
    if (mTime >= duration) {
      part = 1.f;
      ChangeConveyorState(mgr, kCS_Running);
    }
    break;
  }
  case kCS_Stopping: {
    const float duration = AsReal(properties.xe0_);
    if (properties.x50_.GetKnotCount() == 0) {
      part = !(__builtin_fabsf(duration) < 1e-5f) ? CMath::FastFSel(1.f - mTime / duration, 1.f - mTime / duration, 0.f)
                                                  : 0.f;
    } else {
      part = properties.x50_.EvaluateAt(mTime, nullptr);
    }
    mTime += dt;
    if (mTime >= duration) {
      part = 0.f;
      ChangeConveyorState(mgr, kCS_Stopped);
    }
    break;
  }
  case kCS_Running:
    part = 1.f;
    break;
  default:
    break;
  }
  SetConveyorVelocity(mgr, part * mVelocity, dt);
}

void CConveyorModifierGOC::SetConveyorVelocity(CStateManager& mgr, const CVector3f& velocity, float dt) {
  UpdateRotations(mgr, velocity, dt);
  for (SScriptLinkList::const_iterator it = GetLinks().begin(); it != GetLinks().end(); ++it) {
    if (!(it->mLink == skSL_Conveyor)) {
      continue;
    }
    CUniqueIdEnumerator ids = mgr.GetObjectManager().GetUniqueIdListForConnection(it->mTarget);
    while (ids.HasNext()) {
      CGameObjectComponent* const object = mgr.ObjectManager().ComponentById(ids.GetNext());
      if (object == nullptr || object->EntityGOC() == nullptr) {
        continue;
      }
      rstl::vector< TUniqueId > physicsIds;
      object->EntityGOC()->GetAllComponentsByInterfaceType(mgr.GetObjectManager(), skPhysicsInterface, physicsIds);
      for (const TUniqueId& id : physicsIds) {
        CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(id);
        if (component == nullptr || component->GetInterfaceType() != skPhysicsInterface) {
          continue;
        }
        if (CPhysicsObject* const physics = static_cast< IPhysicsGOC* >(component)->PhysicsObject(mgr)) {
          if (Properties< SLdrConveyorModifier >().xe8_) {
            physics->State().SetRiderVelocity(physics->GetTransform().Rotate(velocity));
          } else {
            physics->State().SetRiderVelocity(velocity);
          }
        }
      }
    }
  }
}

void CConveyorModifierGOC::UpdateRotations(CStateManager& mgr, const CVector3f& velocity, float dt) {
  for (SAnimationState& state : mAnimationStates) {
    const float uvLength = AsReal(Properties< SLdrConveyorModifier >().xe4_);
    if (!(__builtin_fabsf(uvLength) < 1e-5f)) {
      state.mUvPhase -= velocity.GetX() / uvLength * dt;
      if (state.mUvPhase > 1.f) {
        state.mUvPhase -= 1.f;
      } else if (state.mUvPhase < 0.f) {
        state.mUvPhase += 1.f;
      }
      state.mUvPhase = CMath::Clamp(0.f, state.mUvPhase, 1.f);
    }
    for (SRoller& roller : state.mRollers) {
      const float speed = CVector3f::Dot(velocity, CVector3f::skRightVector) / roller.mRadius;
      const float angle = WrapAngle(roller.mRotation.Magnitude() + speed * dt);
      roller.mRotation = CAxisAngle(CVector3f::skForwardVector * angle);
    }
  }
}

COMPONENT_CONSTRUCT(CConveyorModifierGOC)
COMPONENT_SIZE(CConveyorModifierGOC)
