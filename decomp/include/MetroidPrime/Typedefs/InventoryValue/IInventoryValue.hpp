#pragma once

#include "MetroidPrime/ScriptLoader/SLdrIInventoryValue.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"

class CPlayerState;

// How much of an item the player gets.
class IInventoryValue : public ITypedefInterface {
public:
  IInventoryValue(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~IInventoryValue() override;

  TYPEDEF_INTERFACE(InventoryValue);

  virtual void SetInventoryCountAndCapacity(CPlayerState& state) = 0;
};
CHECK_SIZEOF(IInventoryValue, 0x18);
