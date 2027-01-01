#include "MetroidPrime/Typedefs/PrimitiveShapeData/IPrimitiveShapeData.hpp"

IPrimitiveShapeData::IPrimitiveShapeData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

IPrimitiveShapeData::~IPrimitiveShapeData() {}

TYPEDEF_INTERFACE_SOURCE(PrimitiveShapeData)
