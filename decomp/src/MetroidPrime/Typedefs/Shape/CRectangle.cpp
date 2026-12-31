#include "MetroidPrime/Typedefs/Shape/CRectangle.hpp"

CRectangle::CRectangle(const rstl::rc_ptr< STypedefInterfaceProperties >& properties) : IShape(properties) {}

CRectangle::~CRectangle() {}

TYPEDEF_CLASS_SOURCE(Rectangle, 0x1d8fdce1)
TYPEDEF_CLASS_BUILDS(Rectangle, Shape)
