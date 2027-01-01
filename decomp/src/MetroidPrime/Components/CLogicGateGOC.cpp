#include "MetroidPrime/Components/CLogicGateGOC.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CBooleanGOC.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLogicGate.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_False = {0x80ed9147};
static const NScriptMsg::EScriptEvent skSE_True = {0x54d8e12e};
static const NScriptMsg::EScriptLink skSL_Input = {0x867529af};
static const NScriptMsg::EScriptLink skSL_Output = {0xa6d34223};
static const EComponentInterfaceType skBooleanInterface = EComponentInterfaceType(0x5dd288e);

enum {
  kLGT_Or,
  kLGT_And,
  kLGT_NotAnd,
  kLGT_NotOr,
  kLGT_OnlyOne,
  kLGT_Odd,
  kLGT_Different,
  kLGT_NotOnlyOne,
  kLGT_Even,
  kLGT_Same
};

COMPONENT_CASTS_SOURCE(CLogicGateGOC, 0x9340932c)

CLogicGateGOC::CLogicGateGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

COMPONENT_TYPE_SOURCE(CLogicGateGOC, 0x9340932c)

COMPONENT_INTERFACE_SOURCE(CLogicGateGOC, 0x9340932c)

void CLogicGateGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

CLogicGateGOC::~CLogicGateGOC() {}

void CLogicGateGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mInputSlots.clear();
}

void CLogicGateGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  InitializeOutput(mgr);
}

void CLogicGateGOC::InitializeOutput(CStateManager& mgr) {
  TInputs inputs;
  FindLinkedComponents(mgr.GetObjectManager(), skSL_Input, skBooleanInterface, inputs);
  mInputSlots.clear();
  mInputSlots.reserve(ulong(inputs.size()));
  for (TInputs::const_iterator it = inputs.begin(), end = inputs.end(); it != end; ++it) {
    if (CBooleanGOC* input = CBooleanGOC::CastToPtr(mgr.ObjectManager().ComponentById(*it))) {
      mInputSlots.push_back(input->ConnectStateChangedEvent(
          TFunctorR< void, CStateManager& >(this, &CLogicGateGOC::OnInputStateChangedEvent)));
    }
  }
  CalculateOutputState(mgr);
}

void CLogicGateGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    CalculateOutputState(mgr);
  }
}

inline bool CLogicGateGOC::CalculateOutput(const CStateManagerObject& objects, int type, const TInputs& inputs) {
  if (inputs.empty()) {
    return false;
  }
  TInputs::const_iterator it = inputs.begin();
  switch (type) {
  case kLGT_OnlyOne:
  case kLGT_NotOnlyOne: {
    bool found = false;
    for (TInputs::const_iterator end = inputs.end(); it != end; ++it) {
      const CGameObjectComponent* input = objects.GetComponentById(*it);
      if (input != nullptr && static_cast< const CBooleanGOC* >(input)->GetValue()) {
        if (found) {
          return false;
        }
        found = true;
      }
    }
    return found;
  }
  case kLGT_Odd:
  case kLGT_Even: {
    uchar count = 0;
    for (TInputs::const_iterator end = inputs.end(); it != end; ++it) {
      if (const CGameObjectComponent* input = objects.GetComponentById(*it)) {
        count += static_cast< const CBooleanGOC* >(input)->GetValue();
      }
    }
    return (count & 1) != 0;
  }
  }
  // The rest look for one input that settles it.
  bool wanted = true;
  bool output = false;
  switch (type) {
  case kLGT_Or:
  case kLGT_NotOr:
    break;
  case kLGT_Different:
  case kLGT_Same: {
    const CGameObjectComponent* first = objects.GetComponentById(*it);
    wanted = first != nullptr && !static_cast< const CBooleanGOC* >(first)->GetValue();
    ++it;
    break;
  }
  default:
    wanted = false;
    output = true;
    break;
  }
  for (; it != inputs.end(); ++it) {
    const CGameObjectComponent* input = objects.GetComponentById(*it);
    if (input != nullptr && static_cast< const CBooleanGOC* >(input)->GetValue() == wanted) {
      return !output;
    }
  }
  return output;
}

void CLogicGateGOC::CalculateOutputState(CStateManager& mgr) {
  CBooleanGOC* output = CBooleanGOC::CastToPtr(
      mgr.ObjectManager().ComponentById(FindLinkedComponent(mgr.GetObjectManager(), skSL_Output, skBooleanInterface)));
  if (output == nullptr) {
    return;
  }
  TInputs inputs;
  FindLinkedComponents_if(mgr.GetObjectManager(), skSL_Input, skBooleanInterface, NGOCUtils::CIsActiveGOCPredicate(),
                          inputs);
  bool state = CalculateOutput(mgr.GetObjectManager(), Properties< SLdrLogicGate >().mLogicGateType, inputs);
  switch (Properties< SLdrLogicGate >().mLogicGateType) {
  case kLGT_NotAnd:
  case kLGT_NotOr:
  case kLGT_NotOnlyOne:
  case kLGT_Even:
  case kLGT_Same:
    state = !state;
    break;
  default:
    break;
  }
  if (output->SetState(mgr, state)) {
    QueueScriptMsgs(state ? skSE_True : skSE_False, mgr);
  }
}

void CLogicGateGOC::OnInputStateChangedEvent(CStateManager& mgr) {
  if (IsReallyActive()) {
    CalculateOutputState(mgr);
  }
}

COMPONENT_CONSTRUCT(CLogicGateGOC)
COMPONENT_SIZE(CLogicGateGOC)
