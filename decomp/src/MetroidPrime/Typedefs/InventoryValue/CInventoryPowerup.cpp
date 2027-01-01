#include "MetroidPrime/Typedefs/InventoryValue/CInventoryPowerup.hpp"

#include "MetroidPrime/CPlayerState.hpp"

CInventoryPowerup::CInventoryPowerup(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IInventoryValue(properties) {}

CInventoryPowerup::~CInventoryPowerup() {}

TYPEDEF_CLASS_SOURCE(InventoryPowerup, 0x71fb80c6)
TYPEDEF_CLASS_BUILDS(InventoryPowerup, InventoryValue)

void CInventoryPowerup::SetInventoryCountAndCapacity(CPlayerState& state) {
  state.SetInventoryCountAndCapacity(GetData().mItem, GetData().mHasItem);
}
