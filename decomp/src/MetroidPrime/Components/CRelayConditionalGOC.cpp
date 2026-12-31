#include "MetroidPrime/Components/CRelayConditionalGOC.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NConditionalTest.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRelayConditional.hpp"

const EComponentInterfaceType NConditionalTest::skAllowedSourceTypes[5] = {
    EComponentInterfaceType(0xa7db53c1), EComponentInterfaceType(0x91c301a5), EComponentInterfaceType(0x5dd288e),
    EComponentInterfaceType(0x528c1159), EComponentInterfaceType(0x5445f685)};

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_True = {0x5c895041};
static const NScriptMsg::EScriptEvent skSE_False = {0x8f34387f};
static const NScriptMsg::EScriptLink skSL_Source1 = {0x769678fb};
static const NScriptMsg::EScriptLink skSL_Source2 = {0xb522324a};
static const NScriptMsg::EScriptLink skSL_Source3 = {0x96a6d411};
static const NScriptMsg::EScriptLink skSL_Source4 = {0x9a5b6544};

COMPONENT_CASTS_SOURCE(CRelayConditionalGOC, 0xabbcfc6a)

CRelayConditionalGOC::CRelayConditionalGOC(SGOComponentInfo& info) : CGameObjectComponent(info),
                                           mSendWhenLoaded(false) {}

COMPONENT_TYPE_SOURCE(CRelayConditionalGOC, 0xabbcfc6a)

COMPONENT_INTERFACE_SOURCE(CRelayConditionalGOC, 0xabbcfc6a)

void CRelayConditionalGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x3b88408:
    OnAction_Action(mgr, msg);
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
  }
}

void CRelayConditionalGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CRelayConditionalGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CRelayConditionalGOC::~CRelayConditionalGOC() {}

void CRelayConditionalGOC::OnAction_Action(CStateManager& mgr, const CScriptMsg& msg) {
  TrySendConditionalScriptMessages(mgr, msg.GetOriginator());
}

void CRelayConditionalGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  SetupFromScriptData(Properties< SLdrRelayConditional >());
  FindLinkedSource(mgr);
  if (mSendWhenLoaded) {
    TrySendConditionalScriptMessages(mgr, NScriptMsg::SOriginator(kInvalidUniqueId));
  }
}

void CRelayConditionalGOC::SetupFromScriptData(const SLdrRelayConditional& data) {
  mSendWhenLoaded = data.xf8_;
  mTests.clear();
  mTests.push_back(CConditionalTest::BuildConditionalTest(data.x8_, *this));
  mTests.push_back(CConditionalTest::BuildConditionalTest(data.x44_, *this));
  mTests.push_back(CConditionalTest::BuildConditionalTest(data.x80_, *this));
  mTests.push_back(CConditionalTest::BuildConditionalTest(data.xbc_, *this));
}

void CRelayConditionalGOC::FindLinkedSource(const CStateManager& mgr) {
  const TUniqueId sources[4] = {
      GetLinkedSourceValue(mgr, skSL_Source1),
      GetLinkedSourceValue(mgr, skSL_Source2),
      GetLinkedSourceValue(mgr, skSL_Source3),
      GetLinkedSourceValue(mgr, skSL_Source4),
  };
  for (CConditionalTest* it = mTests.begin(); it != mTests.end(); ++it) {
    it->SetSources(sources);
  }
}

void CRelayConditionalGOC::TrySendConditionalScriptMessages(CStateManager& mgr,
                                                            const NScriptMsg::SOriginator& originator) {
  if (IsReallyActive()) {
    QueueScriptMsgs(CheckConditional(mgr) ? skSE_True : skSE_False, mgr, originator);
  }
}

TUniqueId CRelayConditionalGOC::GetLinkedSourceValue(const CStateManager& mgr, NScriptMsg::EScriptLink link) const {
  TUniqueId id = kInvalidUniqueId;
  for (int i = 0; i < 5 && id == kInvalidUniqueId; ++i) {
    id = FindLinkedComponent(mgr.GetObjectManager(), link, NConditionalTest::skAllowedSourceTypes[i]);
  }
  return id;
}

bool CRelayConditionalGOC::CheckConditional(const CStateManager& mgr) const {
  bool result = true;
  bool first = true;
  for (int i = 0; i < mTests.size(); ++i) {
    const CConditionalTest& test = mTests[i];
    if (test.GetBooleanTest() == CConditionalTest::kBT_None) {
      continue;
    }
    const bool passed = test.PassesCondition(mgr, *this);
    if (first) {
      result = passed;
    } else if (test.GetBooleanTest() == CConditionalTest::kBT_Or) {
      result |= passed;
    } else if (test.GetBooleanTest() == CConditionalTest::kBT_And) {
      result &= passed;
    }
    first = false;
  }
  return result;
}

COMPONENT_CONSTRUCT(CRelayConditionalGOC)
COMPONENT_SIZE(CRelayConditionalGOC)
