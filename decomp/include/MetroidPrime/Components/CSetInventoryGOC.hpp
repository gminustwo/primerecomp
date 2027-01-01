#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Typedefs/InventoryValues/IInventoryValues.hpp"
#include "types.h"

class CSetInventoryGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CSetInventoryGOC);

  CSetInventoryGOC(SGOComponentInfo& info);
  ~CSetInventoryGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_SetInventory(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void SetInventory(CStateManager& mgr);

private:
  rstl::auto_ptr< IInventoryValues > mInventoryValues;
};
CHECK_SIZEOF(CSetInventoryGOC, 0x80);
