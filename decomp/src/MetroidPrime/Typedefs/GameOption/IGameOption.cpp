#include "MetroidPrime/Typedefs/GameOption/IGameOption.hpp"

IGameOption::IGameOption(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

IGameOption::~IGameOption() {}

TYPEDEF_INTERFACE_SOURCE(GameOption)
