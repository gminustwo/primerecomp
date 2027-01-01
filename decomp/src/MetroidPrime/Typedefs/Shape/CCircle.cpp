#include "MetroidPrime/Typedefs/Shape/CCircle.hpp"

CCircle::CCircle(const rstl::rc_ptr< STypedefInterfaceProperties >& properties) : IShape(properties) {}

CCircle::~CCircle() {}

TYPEDEF_CLASS_SOURCE(Circle, 0xfd5cf041)
TYPEDEF_CLASS_BUILDS(Circle, Shape)
