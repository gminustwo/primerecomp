#include "Kyoto/Materials/CMaterialInstanceData.hpp"

#include "Kyoto/CGuid.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "Kyoto/Math/CVector4i.hpp"
#include "Kyoto/Materials/CMaterialExec.hpp"
#include "Kyoto/Materials/CMaterialTextureRawData.hpp"

CMaterialInstanceData::CMaterialInstanceData(const CGuid& type, TMaterialFlags flags)
: mFlags(flags), mMaterial(CMaterialExec::RetrieveCachedMaterialHandleByTypeId(type)) {}

CMaterialInstanceData::~CMaterialInstanceData() {}

bool CMaterialInstanceData::IsMaterialDataReady(EMaterialDataId id, EMaterialDataType type) const {
  if (!GetDataMask().Has(id)) {
    return false;
  }
  const CMaterialData* data;
  switch (type) {
  case kMDT_Debug:
    data = GetDebugData(id);
    break;
  case kMDT_TXTR:
    data = GetTextureData(id);
    break;
  case kMDT_CPLX:
    data = GetComplexData(id);
    break;
  case kMDT_COLR:
  case kMDT_SCLR:
  case kMDT_INT1:
  case kMDT_INT4:
  case kMDT_MAT4:
    return true;
  default:
    return false;
  }
  return data != nullptr && data->IsReady();
}

CMaterialTextureData* CMaterialInstanceData::TextureData(EMaterialDataId id) {
  return const_cast< CMaterialTextureData* >(GetTextureData(id));
}
CMaterialTextureRawData* CMaterialInstanceData::TextureRawData(EMaterialDataId id) {
  return const_cast< CMaterialTextureRawData* >(GetTextureRawData(id));
}
const CMaterialTextureRawData* CMaterialInstanceData::GetTextureRawData(EMaterialDataId id) const {
  return static_cast< const CMaterialTextureRawData* >(GetTextureData(id));
}
CMaterialData* CMaterialInstanceData::ComplexData(EMaterialDataId id) {
  return const_cast< CMaterialData* >(GetComplexData(id));
}
CMaterialData* CMaterialInstanceData::DebugData(EMaterialDataId id) {
  return const_cast< CMaterialData* >(GetDebugData(id));
}
CColor4f* CMaterialInstanceData::Color(EMaterialDataId id) {
  return const_cast< CColor4f* >(GetColor(id));
}
float* CMaterialInstanceData::Scalar(EMaterialDataId id) {
  return const_cast< float* >(GetScalar(id));
}
int* CMaterialInstanceData::Int(EMaterialDataId id) { return const_cast< int* >(GetInt(id)); }
CVector4i* CMaterialInstanceData::Int4(EMaterialDataId id) {
  return const_cast< CVector4i* >(GetInt4(id));
}
CMatrix4f* CMaterialInstanceData::Matrix4(EMaterialDataId id) {
  return const_cast< CMatrix4f* >(GetMatrix4(id));
}

void CMaterialInstanceData::BindIntData(EMaterialDataId id, int value) {
  if (int* data = Int(id)) {
    *data = value;
  }
}
void CMaterialInstanceData::BindScalarData(EMaterialDataId id, float value) {
  if (float* data = Scalar(id)) {
    *data = value;
  }
}
void CMaterialInstanceData::BindColorData(EMaterialDataId id, const CColor4f& value) {
  if (CColor4f* data = Color(id)) {
    *data = value;
  }
}
void CMaterialInstanceData::BindVec4Data(EMaterialDataId id, const CVector4f& value) {
  if (CColor4f* data = Color(id)) {
    *reinterpret_cast< CVector4f* >(data) = value;
  }
}
void CMaterialInstanceData::BindIntVec4Data(EMaterialDataId id, const CVector4i& value) {
  if (CVector4i* data = Int4(id)) {
    *data = value;
  }
}
void CMaterialInstanceData::BindMatrix4Data(EMaterialDataId id, const CMatrix4f& value) {
  if (CMatrix4f* data = Matrix4(id)) {
    *data = value;
  }
}
void CMaterialInstanceData::BindTextureData(
    EMaterialDataId id, const rstl::ncrc_ptr< CGraphicsTextureToken >& texture) {
  TextureRawData(id)->SetTexture(texture);
}

CMaterialInstanceData_MaterialDataInterface::CMaterialInstanceData_MaterialDataInterface(
    const CGuid& type, TMaterialFlags flags)
: CMaterialInstanceData(type, flags) {}

const CMaterialTextureData*
CMaterialInstanceData_MaterialDataInterface::GetTextureData(EMaterialDataId id) const {
  return static_cast< const CMaterialTextureData* >(GetMaterialData(id, kMDT_TXTR));
}
const CMaterialData*
CMaterialInstanceData_MaterialDataInterface::GetComplexData(EMaterialDataId id) const {
  return GetMaterialData(id, kMDT_CPLX);
}
const CMaterialData*
CMaterialInstanceData_MaterialDataInterface::GetDebugData(EMaterialDataId id) const {
  return GetMaterialData(id, kMDT_Debug);
}

namespace {
// A single value with a type.
template < typename T >
class TValueMaterialData : public CMaterialData {
public:
  static inline const T* GetValue(const CMaterialData* data) {
    return data != nullptr ? &static_cast< const TValueMaterialData* >(data)->mValue : nullptr;
  }

private:
  T mValue;
};
} // namespace

const CColor4f* CMaterialInstanceData_MaterialDataInterface::GetColor(EMaterialDataId id) const {
  return TValueMaterialData< CColor4f >::GetValue(GetMaterialData(id, kMDT_COLR));
}
const float* CMaterialInstanceData_MaterialDataInterface::GetScalar(EMaterialDataId id) const {
  return TValueMaterialData< float >::GetValue(GetMaterialData(id, kMDT_SCLR));
}
const int* CMaterialInstanceData_MaterialDataInterface::GetInt(EMaterialDataId id) const {
  return TValueMaterialData< int >::GetValue(GetMaterialData(id, kMDT_INT1));
}
const CVector4i* CMaterialInstanceData_MaterialDataInterface::GetInt4(EMaterialDataId id) const {
  return TValueMaterialData< CVector4i >::GetValue(GetMaterialData(id, kMDT_INT4));
}
const CMatrix4f* CMaterialInstanceData_MaterialDataInterface::GetMatrix4(EMaterialDataId id) const {
  return TValueMaterialData< CMatrix4f >::GetValue(GetMaterialData(id, kMDT_MAT4));
}

CMaterialData* CMaterialInstanceData_MaterialDataInterface::MaterialData(EMaterialDataId id,
                                                                         EMaterialDataType type) {
  return const_cast< CMaterialData* >(GetMaterialData(id, type));
}
