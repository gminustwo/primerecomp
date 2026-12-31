#pragma once

#include "MetroidPrime/ScriptLoader/SLdrIGameOption.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"

class IGameOption : public ITypedefInterface {
public:
  IGameOption(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~IGameOption() override;

  TYPEDEF_INTERFACE(GameOption);
};
CHECK_SIZEOF(IGameOption, 0x18);
