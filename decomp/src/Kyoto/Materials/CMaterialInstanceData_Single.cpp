#include "Kyoto/Materials/CMaterialInstanceData_Single.hpp"

#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp"
#include "Kyoto/Materials/CMaterialData.hpp"

CMaterialInstanceData_Single::CMaterialInstanceData_Single(const rstl::auto_ptr< CMaterialData >& data)
: CMaterialInstanceData_MaterialDataInterface(skUnknownMaterialId, TMaterialFlags()), mData(data) {
  TMaterialDataMask mask;
  mask.Set(mData->GetId());
  mDataMask.Add(mask);
}

CMaterialInstanceData_Single::~CMaterialInstanceData_Single() {}

const CMaterialData* CMaterialInstanceData_Single::GetMaterialData(EMaterialDataId id, EMaterialDataType type) const {
  return mData->GetId() == id && mData->GetType() == type ? mData.get() : nullptr;
}

bool CMaterialInstanceData_Single::IsReady() const { return mData->IsReady(); }
