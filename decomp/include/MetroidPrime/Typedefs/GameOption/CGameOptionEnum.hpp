#pragma once

#include "MetroidPrime/ScriptLoader/SLdrGameOptionEnum.hpp"
#include "MetroidPrime/Typedefs/GameOption/IGameOption.hpp"

class CGameOptionEnum : public IGameOption {
public:
  CGameOptionEnum(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CGameOptionEnum() override;

  TYPEDEF_CLASS(GameOptionEnum);
};
CHECK_SIZEOF(CGameOptionEnum, 0x18);
