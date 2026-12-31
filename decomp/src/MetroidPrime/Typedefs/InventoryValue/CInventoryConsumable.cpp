#include "MetroidPrime/Typedefs/InventoryValue/CInventoryConsumable.hpp"

#include "MetroidPrime/CPlayerState.hpp"

CInventoryConsumable::CInventoryConsumable(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IInventoryValue(properties) {}

CInventoryConsumable::~CInventoryConsumable() {}

TYPEDEF_CLASS_SOURCE(InventoryConsumable, 0xdff63833)
TYPEDEF_CLASS_BUILDS(InventoryConsumable, InventoryValue)

void CInventoryConsumable::SetInventoryCountAndCapacity(CPlayerState& state) {
  state.SetInventoryCountAndCapacity(GetData().mItem, GetData().mCount);
}
