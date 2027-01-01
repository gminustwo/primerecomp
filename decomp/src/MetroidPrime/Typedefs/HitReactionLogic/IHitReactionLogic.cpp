#include "MetroidPrime/Typedefs/HitReactionLogic/IHitReactionLogic.hpp"

IHitReactionLogic::IHitReactionLogic(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

IHitReactionLogic::~IHitReactionLogic() {}

TYPEDEF_INTERFACE_SOURCE(HitReactionLogic)
