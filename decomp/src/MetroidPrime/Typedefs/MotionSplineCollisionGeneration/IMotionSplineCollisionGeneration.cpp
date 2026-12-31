#include "MetroidPrime/Typedefs/MotionSplineCollisionGeneration/IMotionSplineCollisionGeneration.hpp"

IMotionSplineCollisionGeneration::IMotionSplineCollisionGeneration(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

IMotionSplineCollisionGeneration::~IMotionSplineCollisionGeneration() {}

TYPEDEF_INTERFACE_SOURCE(MotionSplineCollisionGeneration)
