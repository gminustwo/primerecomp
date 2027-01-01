#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

struct SLdrDataEnumValueActionPayload;
struct SLdrInventoryActionPayload;

// Lets scripts read and change how much the player has of an item.
class CInventoryItemGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CInventoryItemGOC);

  CInventoryItemGOC(SGOComponentInfo& info);
  ~CInventoryItemGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_SetAmount(CStateManager& mgr, const CScriptMsg& msg, const SLdrInventoryActionPayload& payload);
  void OnAction_ChangeCapacity(CStateManager& mgr, const CScriptMsg& msg, const SLdrInventoryActionPayload& payload);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetAmountUsingSource(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ChangeAmount(CStateManager& mgr, const CScriptMsg& msg, const SLdrInventoryActionPayload& payload);
  void OnAction_SetCapacityUsingSource(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetCapacity(CStateManager& mgr, const CScriptMsg& msg, const SLdrInventoryActionPayload& payload);
  void OnAction_QueryAmount(CStateManager& mgr, const CScriptMsg& msg, const SLdrDataEnumValueActionPayload& payload);

  int GetCurrentInventoryCount(const CStateManager& mgr) const;
  void SetCurrentInventoryCount(CStateManager& mgr, int count);
  void InventoryAmountChanged(CStateManager& mgr, const CDataEnumValue& item, float x, float y);
  void InventoryCapacityChanged(CStateManager& mgr, const CDataEnumValue& item, float x, float y);
  void EvaluateConnectionStatus(CStateManager& mgr);
  void EvaluateInventoryCountEvents(CStateManager& mgr);

private:
  TInventorySignal::slot mInventoryAmountChangedSlot;
  TInventorySignal::slot mInventoryCapacityChangedSlot;
};
CHECK_SIZEOF(CInventoryItemGOC, 0xc0);
