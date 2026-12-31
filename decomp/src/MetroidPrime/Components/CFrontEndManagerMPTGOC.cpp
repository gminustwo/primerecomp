#include "MetroidPrime/Components/CFrontEndManagerMPTGOC.hpp"

#include "Kyoto/Basics/COsContext.hpp"
#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/Graphics/CColorAccessibilityManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CTrilogyUtilMPT.hpp"
#include "MetroidPrime/Components/CFrontEndManagerGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/Player/CGameOptions.hpp"
#include "MetroidPrime/Player/CGameState.hpp"

// The names of all of these are guesses.
static const NScriptMsg::EScriptLink skBaseGame = {0x8caa6268};

// One option, its value while nobody has chosen, and those for the console's regions.
static const CDataEnumValue skRegionOption(0xf2d0cad5);
static const CDataEnumValue skRegionValueEurope(0x5b962a44);
static const CDataEnumValue skRegionValueAmerica(0x3190ab81);
static const CDataEnumValue skRegionValueJapan(0x955a5270);
static const CDataEnumValue skRegionValueUnset(0x524f2a8b);

static const CDataEnumValue* const skRegionValues[] = {
    &skRegionValueJapan,   &skRegionValueEurope, &skRegionValueAmerica,
    &skRegionValueAmerica, &skRegionValueJapan,  &skRegionValueJapan,
};

// Another, for the console's languages.
static const CDataEnumValue skLanguageOption(0xd4d9e24a);
static const CDataEnumValue skLanguageValue1(0x96c58ce8);
static const CDataEnumValue skLanguageValue2(0xac9884ab);
static const CDataEnumValue skLanguageValueUnset(0x543318ec);

COMPONENT_CASTS_SOURCE(CFrontEndManagerMPTGOC, 0x72f2a8fe)

CFrontEndManagerMPTGOC::CFrontEndManagerMPTGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mBeginFrameSlot(*this, &CFrontEndManagerMPTGOC::BeginFrame)
, mBaseGameId(kInvalidUniqueId) {}

CFrontEndManagerMPTGOC::~CFrontEndManagerMPTGOC() {}

COMPONENT_TYPE_SOURCE(CFrontEndManagerMPTGOC, 0x72f2a8fe)

COMPONENT_INTERFACE_SOURCE(CFrontEndManagerMPTGOC, 0x72f2a8fe)

void CFrontEndManagerMPTGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0xc3f31f20:
    OnAction_FixupGameOptions(mgr, msg);
    break;
  }
}

void CFrontEndManagerMPTGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CFrontEndManagerMPTGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->BeginFrame().Connect(mBeginFrameSlot);
  mBeginFrameSlot.SetActive(IsReallyActive());
}

void CFrontEndManagerMPTGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mBeginFrameSlot.Disconnect();
}

void CFrontEndManagerMPTGOC::OnAction_FixupGameOptions(CStateManager& mgr, const CScriptMsg& msg) {
  FixupGameOptions(mgr);
}

void CFrontEndManagerMPTGOC::BeginFrame(CStateManager& mgr, float dt) {
  const CGameOptions& options = *mgr.GetGameState().GameOptions();
  const CTrilogyUtilMPT::EColorAssistMode mode =
      CTrilogyUtilMPT::ConvertColorAssistModeToEnum(options.GetEnumValue(CTrilogyUtilMPT::GetColorAssistModeDataEnum()));
  const CTrilogyUtilMPT::EColorAssistStrength strength = CTrilogyUtilMPT::ConvertColorAssistStrengthToEnum(
      options.GetEnumValue(CTrilogyUtilMPT::GetColorAssistStrengthDataEnum()));
  CColorAccessibilityManager::QueueColorBlindMode(CTrilogyUtilMPT::GetColorBlindTypeFromOptions(mode, strength));
}

void CFrontEndManagerMPTGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  mBaseGameId = FindLinkedComponent(mgr.ObjectManager(), skBaseGame, EComponentInterfaceType(0x8f472283));
}

void CFrontEndManagerMPTGOC::FixupGameOptions(CStateManager& mgr) {
  CGameOptions& options = *mgr.GameState().GameOptions();
  if (options.GetEnumValue(skRegionOption) == skRegionValueUnset) {
    const int region = COsContext::GetRegion();
    const CDataEnumValue& value = uint(region) < 6 ? *skRegionValues[region] : skRegionValueAmerica;
    options.SetEnumValue(skRegionOption, value);
  }
  if (options.GetEnumValue(skLanguageOption) == skLanguageValueUnset) {
    const CDataEnumValue* value;
    switch (COsContext::GetLanguage()) {
    case COsContext::kLA_Japanese:
    case COsContext::kLA_English:
    case COsContext::kLA_SimplifiedChinese:
    case COsContext::kLA_TraditionalChinese:
    case COsContext::kLA_Korean:
      value = &skLanguageValue1;
      break;
    default:
      value = &skLanguageValue2;
      break;
    }
    options.SetEnumValue(skLanguageOption, *value);
  }
}

CFrontEndManagerGOC* CFrontEndManagerMPTGOC::FrontEndManagerBaseGame(CStateManager& mgr) const {
  return CFrontEndManagerGOC::CastToPtr(mgr.ObjectManager().ComponentById(mBaseGameId));
}

COMPONENT_CONSTRUCT(CFrontEndManagerMPTGOC)
COMPONENT_SIZE(CFrontEndManagerMPTGOC)
