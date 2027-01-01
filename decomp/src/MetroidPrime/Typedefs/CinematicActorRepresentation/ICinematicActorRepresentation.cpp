#include "MetroidPrime/Typedefs/CinematicActorRepresentation/ICinematicActorRepresentation.hpp"

ICinematicActorRepresentation::ICinematicActorRepresentation(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

ICinematicActorRepresentation::~ICinematicActorRepresentation() {}

TYPEDEF_INTERFACE_SOURCE(CinematicActorRepresentation)
