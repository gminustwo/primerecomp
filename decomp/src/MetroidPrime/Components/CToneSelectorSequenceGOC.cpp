#include "MetroidPrime/Components/CToneSelectorSequenceGOC.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrToneSelectorSequence.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skToneDataLink = {0x05a0809b};

COMPONENT_CASTS_SOURCE(CToneSelectorSequenceGOC, 0x8f4a3a35)

CToneSelectorSequenceGOC::CToneSelectorSequenceGOC(SGOComponentInfo& info) : IToneSelectorGOC(info) {}

COMPONENT_TYPE_SOURCE(CToneSelectorSequenceGOC, 0x8f4a3a35)

void CToneSelectorSequenceGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  }
}

void CToneSelectorSequenceGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CToneSelectorSequenceGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CToneSelectorSequenceGOC::~CToneSelectorSequenceGOC() {}

SToneSelection CToneSelectorSequenceGOC::GetToneSelection(const CStateManager& mgr, int index) const {
  const TSLdrVector< int >& tones = Properties< SLdrToneSelectorSequence >().x8_;
  if (!tones.empty()) {
    index = tones[index % tones.size()];
  }
  rstl::vector< EComponentInterfaceType > types;
  types.reserve(2);
  types.push_back(EComponentInterfaceType(0x067598be));
  types.push_back(EComponentInterfaceType(0xfc397b56));
  return SToneSelection(index, 127,
                        FindLinkedComponentPrioritized_if(mgr.GetObjectManager(), skToneDataLink, types,
                                                          NGOCUtils::CIsActiveGOCPredicate()));
}

COMPONENT_CONSTRUCT(CToneSelectorSequenceGOC)
COMPONENT_SIZE(CToneSelectorSequenceGOC)
