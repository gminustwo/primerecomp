#include "MetroidPrime/Components/CPlayerActorMP1GOC.hpp"

#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPlayerActorMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

// The name is a guess.
static const NScriptMsg::EScriptLink skSL_LinkedPlayerActor = {0x00e56513};

COMPONENT_CASTS_SOURCE(CPlayerActorMP1GOC, 0xdb389155)

CPlayerActorMP1GOC::CPlayerActorMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

CPlayerActorMP1GOC::~CPlayerActorMP1GOC() {}

COMPONENT_TYPE_SOURCE(CPlayerActorMP1GOC, 0xdb389155)

void CPlayerActorMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x2842b457:
    OnAction_Play(mgr, msg);
    break;
  case 0x3163c01f:
    OnAction_Reset(mgr, msg);
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x44467444:
    OnAction_Deactivate_Legacy(mgr, msg);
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
  case 0x6ae5c5b1:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0x7d81ec87:
    OnAction_Increment(mgr, msg);
    break;
  case 0xda468e5f:
    OnAction_ToggleActive(mgr, msg);
    break;
  }
}

void CPlayerActorMP1GOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {}

NScriptMsg::EScriptAction CPlayerActorMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x6ae5c5b1};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x44467444};
  case kSM_Increment:
    return NScriptMsg::EScriptAction{0x7d81ec87};
  case kSM_Reset:
    return NScriptMsg::EScriptAction{0x3163c01f};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xda468e5f};
  case kSM_Play:
    return NScriptMsg::EScriptAction{0x2842b457};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CPlayerActorMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action,
                                                                        bool b) const {
  switch (action.mValue) {
  case 0x2842b457:
    return kSM_Play;
  case 0x3163c01f:
    return kSM_Reset;
  case 0x44467444:
    return kSM_Deactivate;
  case 0x6ae5c5b1:
    return kSM_Activate;
  case 0x7d81ec87:
    return kSM_Increment;
  case 0xda468e5f:
    return kSM_ToggleActive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CPlayerActorMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x9b1a6ee7};
  case kSS_Arrived:
    return NScriptMsg::EScriptEvent{0x1e6f2b3};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x4f5dc515};
  case kSS_MaxReached:
    return NScriptMsg::EScriptEvent{0x5316c4ad};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0x1feec8f3};
  case kSS_Damage:
    return NScriptMsg::EScriptEvent{0x3c5ff404};
  case kSS_InvulnDamage:
    return NScriptMsg::EScriptEvent{0x443d1ae4};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CPlayerActorMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x1e6f2b3:
    return kSS_Arrived;
  case 0x1feec8f3:
    return kSS_Dead;
  case 0x3c5ff404:
    return kSS_Damage;
  case 0x443d1ae4:
    return kSS_InvulnDamage;
  case 0x4f5dc515:
    return kSS_Inactive;
  case 0x5316c4ad:
    return kSS_MaxReached;
  case 0x9b1a6ee7:
    return kSS_Active;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CPlayerActorMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Arrived:
  case kSS_Inactive:
  case kSS_MaxReached:
  case kSS_Dead:
  case kSS_Damage:
  case kSS_InvulnDamage:
    return true;
  default:
    return false;
  }
}

void CPlayerActorMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPlayerActorMP1GOC::OnAction_Play(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPlayerActorMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPlayerActorMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CPlayerActorMP1GOC::OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPlayerActorMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPlayerActorMP1GOC::OnAction_Increment(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

COMPONENT_SIZE(CPlayerActorMP1GOC)

CGameObjectComponent* LoadPlayerActorMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrPlayerActorMP1& from = static_cast< const SLdrPlayerActorMP1& >(*info.mProperties);
  const CAnimationParametersMP1 anim = NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(from.mAnimSet);
  if (gpResourceFactory->GetTypeById(anim.GetACSFile()) != 'CHPR') {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CPlayerActorMP1GOC >(in, info);
}

void CPlayerActorMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrPlayerActorMP1& properties = Properties< SLdrPlayerActorMP1 >();
  const CVector3f extent = NTypedefToMP1Type::SLdrXYZVectorToXZYVector3f(properties.x8_);
  const CVector3f offset = NTypedefToMP1Type::SLdrMP1BasisVectorToRS14BasisVector3f(properties.x14_);
  const float mass = properties.mMass;
  const float zMomentum = properties.mZMomentum;
  const CHealthInfoMP1 health = NTypedefToMP1Type::SLdrHealthToHealthInfoMP1(properties.mHealth);
  const CDamageVulnerabilityMP1 vulnerability =
      NTypedefToMP1Type::SLdrVulnerabilityToVulnerabilityMP1(properties.mVulnerability);
  const CAnimationParametersMP1 animation =
      NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(properties.mAnimSet);
  const CActorParametersMP1 actor =
      NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(properties.mActorInformation);
  const bool x203 = properties.x203_;
  const float x1fc = properties.x1fc_;
  const bool loop = properties.mLoop;
  const bool immovable = properties.mImmovable;
  const bool solid = properties.mSolid;
  const uint flags = NTypedefToMP1Type::SLdrFlags6_MP1TypedefToFlags(properties.mFlags);
  const int beam = properties.mBeam;
  CAABox box = CAABox(offset - extent * 0.5f, extent * 0.5f + offset)
                   .GetTransformedAABox(info.mArea->GetTransform().GetRotation());
  CMaterialListMP1 materials;
  if (immovable) {
    materials.Add(kMT_Immovable);
  }
  if (solid) {
    materials.Add(kMT_Solid);
  }
  const CVector3f& scale = EntityGOC()->Placement().mScale;
  const CAnimResMPT suitAnimation(animation.GetACSFile(), CScale3f(scale.GetX(), scale.GetY(), scale.GetZ()),
                                  CPlayerStateMP1::GetSuitTypeNameFromEnum(CPlayerStateMP1::EPlayerSuit(5)).GetString(),
                                  animation.GetInitialAnimation(), loop);
  const CModelDataMP1 model(mgr, *this, AnimResOf(animation, EntityGOC()->Placement().mScale, properties.mLoop),
                            CAnimDataMP1::kTM_Unknown0, CModelLightingDataMP1::FromParams(actor));
  if (NeedsBoxOfModel(extent)) {
    box = CAABox(CVector3f(-0.5f, -0.5f, -0.5f), CVector3f(0.5f, 0.5f, 0.5f));
  }
  mEntity.emplace(CEntityInfoMP1(this, kST_PlayerActor), EntityGOC()->Placement().mTransform, suitAnimation, model, box,
                  true, materials, mass, zMomentum, health, vulnerability, actor, loop, (flags & ~4u) | 0x10,
                  CPlayerStateMP1::EBeamId(beam - 1), CScriptPlayerActorMP1::kOAT_Unknown0, x203, properties.x204_,
                  x1fc);
}

void CPlayerActorMP1GOC::AreaEntitiesLoaded(CStateManager& mgr) {
  IMP1EntityBaseGOC::AreaEntitiesLoaded(mgr);
  mEntity->SetLinkedPlayerActorId(mgr, FindLinkedObject(mgr.GetObjectManager(), skSL_LinkedPlayerActor));
}
