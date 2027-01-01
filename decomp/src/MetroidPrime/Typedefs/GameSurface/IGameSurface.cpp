#include "MetroidPrime/Typedefs/GameSurface/IGameSurface.hpp"

IGameSurface::IGameSurface(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

IGameSurface::~IGameSurface() {}

TYPEDEF_INTERFACE_SOURCE(GameSurface)
