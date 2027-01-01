#pragma once

#include "MetroidPrime/ScriptLoader/SLdrGameOptionBool.hpp"
#include "MetroidPrime/Typedefs/GameOption/IGameOption.hpp"

class CGameOptionBool : public IGameOption {
public:
  CGameOptionBool(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CGameOptionBool() override;

  TYPEDEF_CLASS(GameOptionBool);
};
CHECK_SIZEOF(CGameOptionBool, 0x18);
