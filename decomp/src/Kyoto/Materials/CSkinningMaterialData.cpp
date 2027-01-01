#include "Kyoto/Materials/CSkinningMaterialData.hpp"

CBaseSkinningMaterialData::CBaseSkinningMaterialData(EMaterialDataId id,
                                                     ESkinningMaterialDataInstanced instanced)
: CMaterialData(id, kMDT_CPLX), mInstanced(instanced) {}
bool CBaseSkinningMaterialData::IsInstanced() const { return mInstanced; }

CSkinningMaterialData::CSkinningMaterialData(EMaterialDataId id, int bones)
: CBaseSkinningMaterialData(id, kSMDI_No), mBones(bones, CTransform4f::skIdentity) {}
CSkinningMaterialData::~CSkinningMaterialData() {}
void CSkinningMaterialData::SetCharRenderData(const CAnimRenderDataRef& data) {
  mCharRenderData = data;
}

CSkinningMaterialDataInstances::CSkinningMaterialDataInstances(EMaterialDataId id)
: CBaseSkinningMaterialData(id, kSMDI_Yes), mBegin(nullptr), mEnd(nullptr) {}
CSkinningMaterialDataInstances::~CSkinningMaterialDataInstances() {}
void CSkinningMaterialDataInstances::SetSkinningDataRange(
    const CSkinningMaterialData* const* begin, const CSkinningMaterialData* const* end) {
  mBegin = begin;
  mEnd = end;
}
const CSkinningMaterialData* const* CSkinningMaterialDataInstances::GetSkinningDataBegin() const {
  return mBegin;
}
const CSkinningMaterialData* const* CSkinningMaterialDataInstances::GetSkinningDataEnd() const {
  return mEnd;
}
