#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

struct SLdrDataEnumValueActionPayload;
class CDataEnumValue;
class CTransform4f;
class IPickupSelector;

class CPickupManagerGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CPickupManagerGOC);

  CPickupManagerGOC(SGOComponentInfo& info);
  ~CPickupManagerGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_PickupDespawned(CStateManager& mgr, const CScriptMsg& msg,
                                const SLdrDataEnumValueActionPayload& payload);

  void SetAsActiveSingletonInstance(bool active);

  void DropPickup(CStateManager& mgr, const CTransform4f& xf, const CDataEnumValue& pickup, const CDataEnumValue& kind);

  static CPickupManagerGOC* spActiveInstance;

private:
  rstl::ncrc_ptr< IPickupSelector > mSelector;
};
CHECK_SIZEOF(CPickupManagerGOC, 0x80);
