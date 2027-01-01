#include "MetroidPrime/Typedefs/GameOption/CGameOptionInt.hpp"

CGameOptionInt::CGameOptionInt(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IGameOption(properties) {}

CGameOptionInt::~CGameOptionInt() {}

TYPEDEF_CLASS_SOURCE(GameOptionInt, 0xae78ba5f)
TYPEDEF_CLASS_BUILDS(GameOptionInt, GameOption)
