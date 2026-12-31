#pragma once

#include "MetroidPrime/ScriptLoader/SLdrInventoryPowerup.hpp"
#include "MetroidPrime/Typedefs/InventoryValue/IInventoryValue.hpp"

class CInventoryPowerup : public IInventoryValue {
public:
  CInventoryPowerup(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CInventoryPowerup() override;

  TYPEDEF_CLASS(InventoryPowerup);

  void SetInventoryCountAndCapacity(CPlayerState& state) override;

private:
  const SLdrInventoryPowerup& GetData() const { return static_cast< const SLdrInventoryPowerup& >(*mProperties); }
};
CHECK_SIZEOF(CInventoryPowerup, 0x18);
