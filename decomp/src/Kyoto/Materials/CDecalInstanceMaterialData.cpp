#include "Kyoto/Materials/CDecalInstanceMaterialData.hpp"

CDecalInstanceMaterialData::CDecalInstanceMaterialData(EMaterialDataId id, uint maxInstances)
: CMaterialData(id, kMDT_CPLX), mInstances(maxInstances), mCount(0) {}

CDecalInstanceMaterialData::~CDecalInstanceMaterialData() {}

SDecalInstanceData::SDecalInstanceData() {}
