#include "MetroidPrime/Typedefs/PrimitiveShapeData/CSphereShapeData.hpp"

CSphereShapeData::CSphereShapeData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IPrimitiveShapeData(properties), mSphere(GetData().mCenter, GetData().mRadius) {}

CSphereShapeData::~CSphereShapeData() {}

TYPEDEF_CLASS_SOURCE(SphereShapeData, 0x6ede23e6)
TYPEDEF_CLASS_BUILDS(SphereShapeData, PrimitiveShapeData)

CSphereShapeData::CSphereShapeData(const CSphere& sphere)
: IPrimitiveShapeData(rstl::rc_ptr< STypedefInterfaceProperties >()), mSphere(sphere) {}
