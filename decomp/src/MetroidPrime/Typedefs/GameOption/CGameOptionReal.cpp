#include "MetroidPrime/Typedefs/GameOption/CGameOptionReal.hpp"

CGameOptionReal::CGameOptionReal(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IGameOption(properties) {}

CGameOptionReal::~CGameOptionReal() {}

TYPEDEF_CLASS_SOURCE(GameOptionReal, 0xf0d3112c)
TYPEDEF_CLASS_BUILDS(GameOptionReal, GameOption)
