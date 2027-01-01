#include "MetroidPrime/Components/CAnimationVariableRealGOC.hpp"

#include "Kyoto/Animation/CChar.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CRenderGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NEntityPredicates.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnimationVariableReal.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealActionPayload.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skValue = {0xb4549a61};
static const NScriptMsg::EScriptLink skTarget = {0x93870eab};

COMPONENT_CASTS_SOURCE(CAnimationVariableRealGOC, 0x1f8ca08e)

COMPONENT_TYPE_SOURCE(CAnimationVariableRealGOC, 0x1f8ca08e)

void CAnimationVariableRealGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x1129e339:
    OnAction_SetValue(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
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
  case 0x4d2c9571:
    OnAction_QueryValue(mgr, msg);
    break;
  }
}

void CAnimationVariableRealGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CAnimationVariableRealGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CAnimationVariableRealGOC::CAnimationVariableRealGOC(SGOComponentInfo& info)
: IPhaseResponderGOC(info)
, mVariable(Properties< SLdrAnimationVariableReal >().x8_)
, mExternallyDriven(kED_No) {}

CAnimationVariableRealGOC::~CAnimationVariableRealGOC() {}

void CAnimationVariableRealGOC::OnAction_SetValue(CStateManager& mgr, const CScriptMsg& msg,
                                                  const SLdrRealActionPayload& payload) {
  SetVariable(mgr, payload.mValue);
}

void CAnimationVariableRealGOC::OnAction_QueryValue(CStateManager& mgr, const CScriptMsg& msg) {
  const NScriptMsg::SOriginator originator = OriginatorOf(*this);
  SLdrRealActionPayload payload;
  payload.mValue = GetVariable(mgr);
  QueueScriptMsgs(skValue, mgr, originator, AsPayload(rstl::make_ncrc_ptr< SLdrRealActionPayload >(rstl::move(payload))));
}

void CAnimationVariableRealGOC::SetPhase(CStateManager& mgr, float phase, const NScriptMsg::SOriginator& originator,
                                         const CDataEnumValue& tag, int index, const TTags& tags) {
  SetVariable(mgr, phase);
}

void CAnimationVariableRealGOC::SetVariable(CStateManager& mgr, float value) {
  if (!IsReallyActive()) {
    return;
  }
  if (CRenderGOC* const render = RenderGOC(mgr)) {
    if (CChar* const character = CharacterFromRenderGOC(render)) {
      const int variable = GetVariableIdFromChar(character);
      if (variable != -1) {
        character->SetReal32Value(variable, value);
      }
    }
  }
}

void CAnimationVariableRealGOC::SetExternallyDriven(CStateManager& mgr, EExternallyDriven driven,
                                                    const CDataEnumValue& tag, int index, const TTags& tags) {
  if (IsReallyActive()) {
    mExternallyDriven = driven;
  }
}

void CAnimationVariableRealGOC::ResetPhase(CStateManager& mgr, const CDataEnumValue& tag, const TTags& tags) {
  SetVariable(mgr, AsReal(Properties< SLdrAnimationVariableReal >().x20_));
}

CRenderGOC* CAnimationVariableRealGOC::RenderGOC(CStateManager& mgr) {
  CStateManagerObject& objects = mgr.ObjectManager();
  const TUniqueId id = FindOneLinkedObject_if(objects, skTarget, NEntityUtils::CIsActiveEntityPredicate());
  const CGameObjectComponent* const object = objects.GetComponentById(id);
  if (object != nullptr && object->EntityGOC() != nullptr) {
    const TUniqueId render = object->EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(0xdf31ec16));
    if (kInvalidUniqueId != render) {
      return static_cast< CRenderGOC* >(objects.ComponentById(render));
    }
  }
  return nullptr;
}

CChar* CAnimationVariableRealGOC::CharacterFromRenderGOC(CRenderGOC* render) {
  return const_cast< CChar* >(render->GetCharacter());
}

int CAnimationVariableRealGOC::GetVariableIdFromChar(const CChar* character) const {
  return character->GetNodeIdByName(mVariable, NAnim::kAS_Any);
}

float CAnimationVariableRealGOC::GetVariable(const CStateManager& mgr) const {
  float value = 0.f;
  if (const CRenderGOC* const render = GetRenderGOC(mgr)) {
    if (const CChar* const character = GetCharacterFromRenderGOC(render)) {
      const int variable = GetVariableIdFromChar(character);
      if (variable != -1) {
        character->GetReal32Value(variable, value);
      }
    }
  }
  return value;
}

const CRenderGOC* CAnimationVariableRealGOC::GetRenderGOC(const CStateManager& mgr) const {
  return const_cast< CAnimationVariableRealGOC* >(this)->RenderGOC(const_cast< CStateManager& >(mgr));
}

const CChar* CAnimationVariableRealGOC::GetCharacterFromRenderGOC(const CRenderGOC* render) const {
  return render->GetCharacter();
}

COMPONENT_CONSTRUCT(CAnimationVariableRealGOC)
COMPONENT_SIZE(CAnimationVariableRealGOC)
