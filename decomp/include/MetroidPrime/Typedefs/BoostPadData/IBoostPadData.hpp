#pragma once

#include "MetroidPrime/ScriptLoader/STypedefInterfaceProperties.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"

class IBoostPadData;

struct SLdrIBoostPadData : STypedefInterfaceProperties {
  virtual rstl::auto_ptr< IBoostPadData >
  BuildTypedefInterface(const rstl::rc_ptr< SLdrIBoostPadData >& self) const = 0;
};

// No class of the game is one.
class IBoostPadData : public ITypedefInterface {
public:
  IBoostPadData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~IBoostPadData() override;

  TYPEDEF_INTERFACE(BoostPadData);
};
CHECK_SIZEOF(IBoostPadData, 0x18);
