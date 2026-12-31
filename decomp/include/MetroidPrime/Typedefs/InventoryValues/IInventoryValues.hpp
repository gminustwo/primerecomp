#pragma once

#include "MetroidPrime/ScriptLoader/STypedefInterfaceProperties.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"

class IInventoryValues;

struct SLdrIInventoryValues : STypedefInterfaceProperties {
  virtual rstl::auto_ptr< IInventoryValues >
  BuildTypedefInterface(const rstl::rc_ptr< SLdrIInventoryValues >& self) const = 0;
};

// No class of the game is one. The names of its functions are lost with them.
class IInventoryValues : public ITypedefInterface {
public:
  IInventoryValues(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~IInventoryValues() override;

  TYPEDEF_INTERFACE(InventoryValues);

  virtual void Unknown3() = 0;
};
CHECK_SIZEOF(IInventoryValues, 0x18);
