#include "Kyoto/Materials/CMaterialData.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "rstl/algorithm.hpp"

namespace {

struct SMaterialDataIdLess {
  inline bool operator()(const CMaterialData* a, const CMaterialData* b) const { return a->GetId() < b->GetId(); }
  inline bool operator()(const CMaterialData* a, EMaterialDataId b) const { return a->GetId() < b; }
  inline bool operator()(EMaterialDataId a, const CMaterialData* b) const { return a < b->GetId(); }
};

} // namespace

CMaterialInstanceData_Sorted::CMaterialInstanceData_Sorted(const CGuid& type, TMaterialFlags flags,
                                                           const rstl::vector< CMaterialData* >& data)
: CMaterialInstanceData_MaterialDataInterface(type, flags), mData(data) {
  SortMaterialData();
  RebuildMaterialDataMask();
}

void CMaterialInstanceData_Sorted::SortMaterialData() { rstl::sort(mData.begin(), mData.end(), SMaterialDataIdLess()); }

void CMaterialInstanceData_Sorted::RebuildMaterialDataMask() {
  mDataMask = TMaterialDataMask();
  for (const CMaterialData* data : mData) {
    mDataMask.Add(TMaterialDataMask(data->GetId()));
  }
}

CMaterialInstanceData_Sorted::CMaterialInstanceData_Sorted(const CGuid& type, TMaterialFlags flags,
                                                           rstl::vector< CMaterialData* >&& data)
: CMaterialInstanceData_MaterialDataInterface(type, flags), mData(rstl::move(data)) {
  SortMaterialData();
  RebuildMaterialDataMask();
}

CMaterialInstanceData_Sorted::~CMaterialInstanceData_Sorted() {
  for (CMaterialData* data : mData) {
    delete data;
  }
  mData.clear();
}

CMaterialInstanceData_Sorted::CMaterialInstanceData_Sorted(CMaterialInstanceData_Sorted&& other)
: CMaterialInstanceData_MaterialDataInterface(other), mData(rstl::move(other.mData)) {}

CMaterialInstanceData_Sorted& CMaterialInstanceData_Sorted::operator=(CMaterialInstanceData_Sorted&& other) {
  CMaterialInstanceData_MaterialDataInterface::operator=(other);
  mData = rstl::move(other.mData);
  return *this;
}

const CMaterialData* CMaterialInstanceData_Sorted::GetMaterialData(EMaterialDataId id,
                                                                   EMaterialDataType type) const {
  const auto found = rstl::binary_find(mData.begin(), mData.end(), id, SMaterialDataIdLess());
  if (found == mData.end()) {
    return nullptr;
  }
  const CMaterialData* data = *found;
  return data->GetType() == type ? data : nullptr;
}

bool CMaterialInstanceData_Sorted::IsReady() const {
  for (const CMaterialData* data : mData) {
    if (data != nullptr && !data->IsReady()) {
      return false;
    }
  }
  return true;
}

CMaterialInstanceData_Query::CMaterialInstanceData_Query(const CGuid& type, TMaterialFlags flags)
: CMaterialInstanceData_Sorted(type, flags, rstl::vector< CMaterialData* >()) {}
