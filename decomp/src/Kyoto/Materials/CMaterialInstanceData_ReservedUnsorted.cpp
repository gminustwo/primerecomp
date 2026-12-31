#include "Kyoto/Materials/CMaterialInstanceData_ReservedUnsorted.hpp"

#include "Kyoto/Materials/CMaterialData.hpp"

CMaterialInstanceData_ReservedUnsorted::CMaterialInstanceData_ReservedUnsorted(
    const CGuid& type, TMaterialFlags flags, rstl::memory_array< rstl::auto_ptr< const CMaterialData > > data)
: CMaterialInstanceData_MaterialDataInterface(type, flags) {
  for (const rstl::auto_ptr< const CMaterialData >& item : data) {
    TMaterialDataMask mask;
    mask.Set(item->GetId());
    mDataMask.Add(mask);
    mData.push_back(item);
  }
}

CMaterialInstanceData_ReservedUnsorted::~CMaterialInstanceData_ReservedUnsorted() {}

bool CMaterialInstanceData_ReservedUnsorted::IsReady() const {
  for (const rstl::auto_ptr< const CMaterialData >& item : mData) {
    if (!item->IsReady()) {
      return false;
    }
  }
  return true;
}

const CMaterialData* CMaterialInstanceData_ReservedUnsorted::GetMaterialData(EMaterialDataId id,
                                                                             EMaterialDataType type) const {
  for (const rstl::auto_ptr< const CMaterialData >& item : mData) {
    if (item->GetId() == id && item->GetType() == type) {
      return item.get();
    }
  }
  return nullptr;
}

void CMaterialInstanceData_ReservedUnsorted::AddMaterialData(const rstl::auto_ptr< const CMaterialData >& data) {
  if (data.get() == nullptr) {
    return;
  }
  TMaterialDataMask mask;
  mask.Set(data->GetId());
  mDataMask.Add(mask);
  mData.push_back(data);
}
