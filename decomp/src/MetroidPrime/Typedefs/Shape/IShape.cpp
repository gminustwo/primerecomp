#include "MetroidPrime/Typedefs/Shape/IShape.hpp"

IShape::IShape(const rstl::rc_ptr< STypedefInterfaceProperties >& properties) : ITypedefInterface(properties) {}

IShape::~IShape() {}

TYPEDEF_INTERFACE_SOURCE(Shape)
