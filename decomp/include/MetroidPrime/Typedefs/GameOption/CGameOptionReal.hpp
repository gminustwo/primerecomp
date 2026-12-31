#pragma once

#include "MetroidPrime/ScriptLoader/SLdrGameOptionReal.hpp"
#include "MetroidPrime/Typedefs/GameOption/IGameOption.hpp"

class CGameOptionReal : public IGameOption {
public:
  CGameOptionReal(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CGameOptionReal() override;

  TYPEDEF_CLASS(GameOptionReal);
};
CHECK_SIZEOF(CGameOptionReal, 0x18);
