#pragma once

#include "Kyoto/CDataEnumValue.hpp"
#include "MetroidPrime/SPickupLogic.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPickupSelector_InventoryCheck.hpp"
#include "MetroidPrime/Typedefs/PickupSelector/IPickupSelector.hpp"
#include "rstl/pair.hpp"
#include "rstl/vector.hpp"

class CPickupSelector_InventoryCheck : public IPickupSelector {
public:
  CPickupSelector_InventoryCheck(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CPickupSelector_InventoryCheck() override;

  TYPEDEF_CLASS(PickupSelector_InventoryCheck);

  void Initialize(CStateManager& mgr, const CEntityGOC& entity) override;
  const CDataEnumValue& SelectPickup(CStateManager& mgr, CEntityGOC& entity) override;
  void OnPickupSpawned(CStateManager& mgr, CEntityGOC& entity, const CDataEnumValue& pickup) override;
  void OnPickupDespawned(CStateManager& mgr, CEntityGOC& entity, const CDataEnumValue& pickup) override;

  bool CanSpawnPickup(const CDataEnumValue& pickup) const;
  int GetCurrentPickupAvailability(const CDataEnumValue& pickup) const;
  int GetMaxPickupAvailability(const CDataEnumValue& pickup) const;
  void TakeFromPickupAvailability(const CDataEnumValue& pickup, int count);
  void AddToPickupAvailability(const CDataEnumValue& pickup, int count);
  const CDataEnumValue& GetPickupGroup(const CDataEnumValue& pickup) const;

private:
  const SLdrPickupSelector_InventoryCheck& GetData() const {
    return static_cast< const SLdrPickupSelector_InventoryCheck& >(*mProperties);
  }

  rstl::vector< SPickupLogic > mLogic;
  rstl::vector< rstl::pair< CDataEnumValue, int > > mCounters; // how many of each may still come
};
CHECK_SIZEOF(CPickupSelector_InventoryCheck, 0x38);
