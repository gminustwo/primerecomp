#include "MetroidPrime/Components/CInventoryTextPaneGOC.hpp"

#include "Kyoto/Basics/CStringExtras.hpp"
#include "MetroidPrime/CPlayerState.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CTextPaneGOC.hpp"
#include "MetroidPrime/Player/CGameState.hpp"
#include "MetroidPrime/ScriptLoader/SLdrInventoryTextPane.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skSL_TextPane = {0x0a093255};
static const EComponentInterfaceType skTextPaneInterface = EComponentInterfaceType(0x47f1169b);

COMPONENT_CASTS_SOURCE(CInventoryTextPaneGOC, 0x79738030)

COMPONENT_TYPE_SOURCE(CInventoryTextPaneGOC, 0x79738030)

COMPONENT_INTERFACE_SOURCE(CInventoryTextPaneGOC, 0x79738030)

void CInventoryTextPaneGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CInventoryTextPaneGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->InventoryAmount().Connect(mSetInventoryCountTextSlot);
}

void CInventoryTextPaneGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mSetInventoryCountTextSlot.Disconnect();
}

CInventoryTextPaneGOC::CInventoryTextPaneGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mSetInventoryCountTextSlot(*this, &CInventoryTextPaneGOC::SetInventoryCountText) {}

CInventoryTextPaneGOC::~CInventoryTextPaneGOC() {}

void CInventoryTextPaneGOC::SetInventoryCountText(CStateManager& mgr, const CDataEnumValue& item, float x, float y) {
  if (IsReallyActive() && item == Properties< SLdrInventoryTextPane >().x8_) {
    if (CTextPaneGOC* const pane = static_cast< CTextPaneGOC* >(mgr.ObjectManager().ComponentById(
            FindLinkedComponent(mgr.GetObjectManager(), skSL_TextPane, skTextPaneInterface)))) {
      const rstl::string count = CStringExtras::CreateFromInteger(int(x));
      const rstl::string text = CStringExtras::ReplaceAll(mTemplate, rstl::string_l("{0}"), count);
      pane->SetText(mgr, text);
    }
  }
}

void CInventoryTextPaneGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (const CTextPaneGOC* const pane = static_cast< const CTextPaneGOC* >(mgr.ObjectManager().ComponentById(
          FindLinkedComponent(mgr.GetObjectManager(), skSL_TextPane, skTextPaneInterface)))) {
    mTemplate = CStringExtras::ConvertToANSI(pane->GetText());
  }
  UpdateInventoryCountText(mgr);
}

void CInventoryTextPaneGOC::UpdateInventoryCountText(CStateManager& mgr) {
  const CDataEnumValue& item = Properties< SLdrInventoryTextPane >().x8_;
  // The last number isn't used; the game leaves it unset.
  SetInventoryCountText(mgr, item, mgr.GetGameState().GetPlayerState().GetInventoryCountReal32(item), 0.f);
}

void CInventoryTextPaneGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  UpdateInventoryCountText(mgr);
}

COMPONENT_CONSTRUCT(CInventoryTextPaneGOC)
COMPONENT_SIZE(CInventoryTextPaneGOC)
