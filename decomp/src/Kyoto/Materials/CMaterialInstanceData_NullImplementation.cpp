#include "Kyoto/Materials/CMaterialInstanceData.hpp"

CMaterialInstanceData_NullImplementation::CMaterialInstanceData_NullImplementation(const CGuid& type,
                                                                                   TMaterialFlags flags)
: CMaterialInstanceData(type, flags) {}

const CMaterialTextureData* CMaterialInstanceData_NullImplementation::GetTextureData(EMaterialDataId id) const {
  return nullptr;
}

const CMaterialData* CMaterialInstanceData_NullImplementation::GetComplexData(EMaterialDataId id) const {
  return nullptr;
}

const CMaterialData* CMaterialInstanceData_NullImplementation::GetDebugData(EMaterialDataId id) const {
  return nullptr;
}

const CColor4f* CMaterialInstanceData_NullImplementation::GetColor(EMaterialDataId id) const {
  return nullptr;
}

const float* CMaterialInstanceData_NullImplementation::GetScalar(EMaterialDataId id) const {
  return nullptr;
}

const int* CMaterialInstanceData_NullImplementation::GetInt(EMaterialDataId id) const {
  return nullptr;
}

const CVector4i* CMaterialInstanceData_NullImplementation::GetInt4(EMaterialDataId id) const {
  return nullptr;
}

const CMatrix4f* CMaterialInstanceData_NullImplementation::GetMatrix4(EMaterialDataId id) const {
  return nullptr;
}

CMaterialInstanceData_NoData::CMaterialInstanceData_NoData(const CGuid& type, TMaterialFlags flags)
: CMaterialInstanceData_NullImplementation(type, flags) {}

bool CMaterialInstanceData_NoData::IsReady() const { return true; }
