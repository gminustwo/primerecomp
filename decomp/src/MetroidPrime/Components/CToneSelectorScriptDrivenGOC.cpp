#include "MetroidPrime/Components/CToneSelectorScriptDrivenGOC.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIntActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrToneSelectorScriptDriven.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skToneDataLink = {0xf8c4325c};

COMPONENT_CASTS_SOURCE(CToneSelectorScriptDrivenGOC, 0xd0e99272)

CToneSelectorScriptDrivenGOC::CToneSelectorScriptDrivenGOC(SGOComponentInfo& info)
: IToneSelectorGOC(info)
, mToneIndex(0)
, mMaxToneIndex(Properties< SLdrToneSelectorScriptDriven >().x8_)
, mMaxWasSet(false) {}

COMPONENT_TYPE_SOURCE(CToneSelectorScriptDrivenGOC, 0xd0e99272)

void CToneSelectorScriptDrivenGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x16aca421:
    OnAction_SetMaxToneIndex(mgr, msg, PayloadOf< SLdrIntActionPayload >(msg));
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x42e8f8f0:
    OnAction_Decrement(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 0xa29c3474:
    OnAction_SetToneIndex(mgr, msg, PayloadOf< SLdrIntActionPayload >(msg));
    break;
  case 0xa3e5e956:
    OnAction_IncrementAndWrap(mgr, msg);
    break;
  case 0xa46eca80:
    OnAction_DecrementAndWrap(mgr, msg);
    break;
  case 0xf3b929ab:
    OnAction_Increment(mgr, msg);
    break;
  }
}

void CToneSelectorScriptDrivenGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CToneSelectorScriptDrivenGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CToneSelectorScriptDrivenGOC::~CToneSelectorScriptDrivenGOC() {}

void CToneSelectorScriptDrivenGOC::OnAction_SetToneIndex(CStateManager& mgr, const CScriptMsg& msg,
                                                         const SLdrIntActionPayload& payload) {
  if (IsReallyActive()) {
    mToneIndex = payload.x8_;
  }
}

void CToneSelectorScriptDrivenGOC::OnAction_SetMaxToneIndex(CStateManager& mgr, const CScriptMsg& msg,
                                                            const SLdrIntActionPayload& payload) {
  if (IsReallyActive()) {
    mMaxToneIndex = rstl::max_val(1, int(payload.x8_));
    mMaxWasSet = true;
  }
}

void CToneSelectorScriptDrivenGOC::OnAction_Increment(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mToneIndex = rstl::min_val(mToneIndex + 1, mMaxToneIndex);
  }
}

void CToneSelectorScriptDrivenGOC::OnAction_Decrement(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mToneIndex = rstl::max_val(mToneIndex - 1, 0);
  }
}

void CToneSelectorScriptDrivenGOC::OnAction_IncrementAndWrap(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mToneIndex = (mToneIndex + 1) % (mMaxToneIndex + 1);
  }
}

void CToneSelectorScriptDrivenGOC::OnAction_DecrementAndWrap(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mToneIndex = (mToneIndex - 1) % (mMaxToneIndex + 1);
    if (mToneIndex < 0) {
      mToneIndex += mMaxToneIndex + 1;
    }
  }
}

SToneSelection CToneSelectorScriptDrivenGOC::GetToneSelection(const CStateManager& mgr, int index) const {
  rstl::vector< EComponentInterfaceType > types;
  types.reserve(2);
  types.push_back(EComponentInterfaceType(0x067598be));
  types.push_back(EComponentInterfaceType(0xfc397b56));
  const TUniqueId id = FindLinkedComponentPrioritized_if(mgr.GetObjectManager(), skToneDataLink, types,
                                                         NGOCUtils::CIsActiveGOCPredicate());
  return SToneSelection(mToneIndex, 127, id);
}

COMPONENT_CONSTRUCT(CToneSelectorScriptDrivenGOC)
COMPONENT_SIZE(CToneSelectorScriptDrivenGOC)
