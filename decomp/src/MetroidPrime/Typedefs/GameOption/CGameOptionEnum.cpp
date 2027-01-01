#include "MetroidPrime/Typedefs/GameOption/CGameOptionEnum.hpp"

CGameOptionEnum::CGameOptionEnum(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IGameOption(properties) {}

CGameOptionEnum::~CGameOptionEnum() {}

TYPEDEF_CLASS_SOURCE(GameOptionEnum, 0xfd6ab794)
TYPEDEF_CLASS_BUILDS(GameOptionEnum, GameOption)
