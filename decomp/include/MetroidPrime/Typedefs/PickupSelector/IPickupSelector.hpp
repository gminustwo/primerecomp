#pragma once

#include "MetroidPrime/ScriptLoader/SLdrIPickupSelector.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"
#include "rstl/auto_ptr.hpp"

class CDataEnumValue;
class CEntityGOC;
class CStateManager;
struct SLdrIPickupSelector;

// Which pickup an entity leaves behind.
class IPickupSelector : public ITypedefInterface {
public:
  IPickupSelector(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~IPickupSelector() override;

  TYPEDEF_INTERFACE(PickupSelector);

  virtual void Initialize(CStateManager& mgr, const CEntityGOC& entity) = 0;
  virtual const CDataEnumValue& SelectPickup(CStateManager& mgr, CEntityGOC& entity) = 0;
  virtual void OnPickupSpawned(CStateManager& mgr, CEntityGOC& entity, const CDataEnumValue& pickup) = 0;
  virtual void OnPickupDespawned(CStateManager& mgr, CEntityGOC& entity, const CDataEnumValue& pickup) = 0;
};
CHECK_SIZEOF(IPickupSelector, 0x18);
