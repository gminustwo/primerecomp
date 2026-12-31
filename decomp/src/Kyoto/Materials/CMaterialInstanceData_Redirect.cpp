#include "Kyoto/Materials/CMaterialInstanceData_Redirect.hpp"

CMaterialInstanceData_Redirect::CMaterialInstanceData_Redirect(
    const CGuid& type, TMaterialFlags flags,
    const rstl::reserved_vector< SMaterialInstanceDataRedirection, 1 >& redirections, const CMaterialInstanceData& data)
: CMaterialInstanceData(type, flags), mRedirections(redirections), mData(data) {
  for (const SMaterialInstanceDataRedirection& redirection : redirections) {
    mDataMask.Add(TMaterialDataMask(redirection.mFrom));
  }
}

CMaterialInstanceData_Redirect::CMaterialInstanceData_Redirect(const CGuid& type, TMaterialFlags flags, EMaterialDataId from,
                                                               EMaterialDataId to, const CMaterialInstanceData& data)
: CMaterialInstanceData(type, flags), mData(data) {
  mRedirections.push_back(SMaterialInstanceDataRedirection(from, to));
  mDataMask.Add(TMaterialDataMask(from));
}

CMaterialInstanceData_Redirect::~CMaterialInstanceData_Redirect() {}

bool CMaterialInstanceData_Redirect::IsReady() const { return mData.IsReady(); }

EMaterialDataId CMaterialInstanceData_Redirect::GetRedirectedId(EMaterialDataId id) const {
  for (const SMaterialInstanceDataRedirection& redirection : mRedirections) {
    if (redirection.mFrom == id) {
      return redirection.mTo;
    }
  }
  return EMaterialDataId(-1);
}

const CMaterialTextureData* CMaterialInstanceData_Redirect::GetTextureData(EMaterialDataId id) const {
  return mData.GetTextureData(GetRedirectedId(id));
}

const CMaterialData* CMaterialInstanceData_Redirect::GetComplexData(EMaterialDataId id) const {
  return mData.GetComplexData(GetRedirectedId(id));
}

const CMaterialData* CMaterialInstanceData_Redirect::GetDebugData(EMaterialDataId id) const {
  return mData.GetDebugData(GetRedirectedId(id));
}

const CColor4f* CMaterialInstanceData_Redirect::GetColor(EMaterialDataId id) const {
  return mData.GetColor(GetRedirectedId(id));
}

const float* CMaterialInstanceData_Redirect::GetScalar(EMaterialDataId id) const {
  return mData.GetScalar(GetRedirectedId(id));
}

const int* CMaterialInstanceData_Redirect::GetInt(EMaterialDataId id) const {
  return mData.GetInt(GetRedirectedId(id));
}

const CVector4i* CMaterialInstanceData_Redirect::GetInt4(EMaterialDataId id) const {
  return mData.GetInt4(GetRedirectedId(id));
}

const CMatrix4f* CMaterialInstanceData_Redirect::GetMatrix4(EMaterialDataId id) const {
  return mData.GetMatrix4(GetRedirectedId(id));
}
