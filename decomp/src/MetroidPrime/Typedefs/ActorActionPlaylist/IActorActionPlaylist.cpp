#include "MetroidPrime/Typedefs/ActorActionPlaylist/IActorActionPlaylist.hpp"

IActorActionPlaylist::IActorActionPlaylist(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

IActorActionPlaylist::~IActorActionPlaylist() {}

TYPEDEF_INTERFACE_SOURCE(ActorActionPlaylist)
