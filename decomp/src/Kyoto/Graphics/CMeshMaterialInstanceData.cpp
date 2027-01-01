#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp"

#include "Kyoto/CGuid.hpp"
#include "Kyoto/Materials/CMaterialData.hpp"

CMeshMaterialInstanceDataFramework::CMeshMaterialInstanceDataFramework() {}

void CMeshMaterialInstanceDataFramework::AddMaterialData(const CMaterialData* data) { mMaterialData.push_back(data); }

CMeshMaterialInstanceData::CMeshMaterialInstanceData(const rstl::vector< const CMaterialData* >* materialData,
                                                     ushort first, ushort count)
: CMaterialInstanceData_MaterialDataInterface(skUnknownMaterialId, TMaterialFlags())
, mMaterialData(materialData)
, mFirst(first)
, mCount(count) {
  for (int i = 0; i < count; ++i) {
    mAllData.Add(TMaterialDataMask((*materialData)[first + i]->GetId()));
  }
  mDataMask = mAllData;
}

const CMaterialData* CMeshMaterialInstanceData::GetMaterialData(EMaterialDataId id, EMaterialDataType) const {
  for (ulong i = 0; i < mCount; ++i) {
    const CMaterialData* const data = (*mMaterialData)[mFirst + i];
    if (data->GetId() == id) {
      return data;
    }
  }
  return nullptr;
}

void CMeshMaterialInstanceData::SetExclusionMask(TMaterialDataMask excluded) {
  mExcluded = excluded;
  mDataMask = mAllData;
  mDataMask.Remove(excluded);
}
