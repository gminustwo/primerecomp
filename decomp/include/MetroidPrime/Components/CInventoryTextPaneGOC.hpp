#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/string.hpp"
#include "types.h"

// Writes how many of an item the player has into a text pane, where it says {0}.
class CInventoryTextPaneGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CInventoryTextPaneGOC);

  CInventoryTextPaneGOC(SGOComponentInfo& info);
  ~CInventoryTextPaneGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void SetInventoryCountText(CStateManager& mgr, const CDataEnumValue& item, float x, float y);
  void UpdateInventoryCountText(CStateManager& mgr);

private:
  TInventorySignal::slot mSetInventoryCountTextSlot;
  rstl::string mTemplate;
};
CHECK_SIZEOF(CInventoryTextPaneGOC, 0xc0);
