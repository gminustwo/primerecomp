#include "MetroidPrime/Typedefs/GameOption/CGameOptionBool.hpp"

CGameOptionBool::CGameOptionBool(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IGameOption(properties) {}

CGameOptionBool::~CGameOptionBool() {}

TYPEDEF_CLASS_SOURCE(GameOptionBool, 0xeeba1127)
TYPEDEF_CLASS_BUILDS(GameOptionBool, GameOption)
