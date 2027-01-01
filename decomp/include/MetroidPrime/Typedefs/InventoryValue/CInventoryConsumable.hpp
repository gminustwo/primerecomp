#pragma once

#include "MetroidPrime/ScriptLoader/SLdrInventoryConsumable.hpp"
#include "MetroidPrime/Typedefs/InventoryValue/IInventoryValue.hpp"

class CInventoryConsumable : public IInventoryValue {
public:
  CInventoryConsumable(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CInventoryConsumable() override;

  TYPEDEF_CLASS(InventoryConsumable);

  void SetInventoryCountAndCapacity(CPlayerState& state) override;

private:
  const SLdrInventoryConsumable& GetData() const { return static_cast< const SLdrInventoryConsumable& >(*mProperties); }
};
CHECK_SIZEOF(CInventoryConsumable, 0x18);
