#include "Kyoto/Materials/CMaterialData.hpp"

CPODMaterialData::CPODMaterialData(EMaterialDataId id) : CMaterialData(id, kMDT_CPLX) {}
CPODMaterialData::~CPODMaterialData() {}
bool CPODMaterialData::IsReady() const { return true; }
