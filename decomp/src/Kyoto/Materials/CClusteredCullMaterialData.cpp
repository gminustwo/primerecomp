#include "Kyoto/Materials/CClusteredCullMaterialData.hpp"

CClusteredCullMaterialData::CClusteredCullMaterialData(EMaterialDataId id, EMode mode)
: CMaterialData(id, kMDT_CPLX)
, mMode(mode)
, mChannelCount(0)
, mParams(CVector4i::skZeroVector) {}

CClusteredCullMaterialData::~CClusteredCullMaterialData() {}
