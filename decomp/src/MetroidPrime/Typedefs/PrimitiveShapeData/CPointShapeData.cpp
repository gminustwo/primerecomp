#include "MetroidPrime/Typedefs/PrimitiveShapeData/CPointShapeData.hpp"

CPointShapeData::CPointShapeData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IPrimitiveShapeData(properties) {}

CPointShapeData::~CPointShapeData() {}

TYPEDEF_CLASS_SOURCE(PointShapeData, 0xf80976bd)
TYPEDEF_CLASS_BUILDS(PointShapeData, PrimitiveShapeData)

const CVector3f& CPointShapeData::GetOffset() const { return GetData().mOffset; }
