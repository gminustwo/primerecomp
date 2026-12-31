#pragma once

#include "MetroidPrime/ScriptLoader/SLdrGameOptionInt.hpp"
#include "MetroidPrime/Typedefs/GameOption/IGameOption.hpp"

class CGameOptionInt : public IGameOption {
public:
  CGameOptionInt(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CGameOptionInt() override;

  TYPEDEF_CLASS(GameOptionInt);
};
CHECK_SIZEOF(CGameOptionInt, 0x18);
