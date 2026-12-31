#pragma once

#include "Kyoto/CDataEnumValue.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPickupSelector_Generic.hpp"
#include "MetroidPrime/Typedefs/PickupSelector/IPickupSelector.hpp"
#include "rstl/growable_reserved_vector.hpp"

class CPickupSelector_Generic : public IPickupSelector {
public:
  CPickupSelector_Generic(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CPickupSelector_Generic() override;

  TYPEDEF_CLASS(PickupSelector_Generic);

  void Initialize(CStateManager& mgr, const CEntityGOC& entity) override;
  const CDataEnumValue& SelectPickup(CStateManager& mgr, CEntityGOC& entity) override;
  void OnPickupSpawned(CStateManager& mgr, CEntityGOC& entity, const CDataEnumValue& pickup) override;
  void OnPickupDespawned(CStateManager& mgr, CEntityGOC& entity, const CDataEnumValue& pickup) override;

private:
  const SLdrPickupSelector_Generic& GetData() const {
    return static_cast< const SLdrPickupSelector_Generic& >(*mProperties);
  }

  rstl::growable_reserved_vector< CDataEnumValue, 1 > mPickups; // those of the type that may come
};
CHECK_SIZEOF(CPickupSelector_Generic, 0x40);
