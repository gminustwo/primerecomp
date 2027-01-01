#include "Kyoto/Materials/CMaterialInstanceData_PassThrough.hpp"

CMaterialInstanceData_PassThrough::CMaterialInstanceData_PassThrough(
    const CGuid& type, TMaterialFlags flags, const rstl::ncrc_ptr< CMaterialInstanceData >& data)
: CMaterialInstanceData(type, flags), mData(data) {
  mDataMask.Add(mData->GetDataMask());
}

CMaterialInstanceData_PassThrough::~CMaterialInstanceData_PassThrough() {}

bool CMaterialInstanceData_PassThrough::IsReady() const { return mData->IsReady(); }

const CMaterialTextureData* CMaterialInstanceData_PassThrough::GetTextureData(EMaterialDataId id) const {
  return mData->GetTextureData(id);
}

const CMaterialData* CMaterialInstanceData_PassThrough::GetComplexData(EMaterialDataId id) const {
  return mData->GetComplexData(id);
}

const CMaterialData* CMaterialInstanceData_PassThrough::GetDebugData(EMaterialDataId id) const {
  return mData->GetDebugData(id);
}

const CColor4f* CMaterialInstanceData_PassThrough::GetColor(EMaterialDataId id) const {
  return mData->GetColor(id);
}

const float* CMaterialInstanceData_PassThrough::GetScalar(EMaterialDataId id) const {
  return mData->GetScalar(id);
}

const int* CMaterialInstanceData_PassThrough::GetInt(EMaterialDataId id) const {
  return mData->GetInt(id);
}

const CVector4i* CMaterialInstanceData_PassThrough::GetInt4(EMaterialDataId id) const {
  return mData->GetInt4(id);
}

const CMatrix4f* CMaterialInstanceData_PassThrough::GetMatrix4(EMaterialDataId id) const {
  return mData->GetMatrix4(id);
}
