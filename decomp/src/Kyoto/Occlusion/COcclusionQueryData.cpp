#include "Kyoto/Occlusion/COcclusionQueryData.hpp"

namespace NOcclusion {

COcclusionQueryData::COcclusionQueryData(const TDataVersion& version, const rstl::rc_ptr< CCachedQueryData >& cache)
: mVersion(version), mCache(cache) {}

COcclusionQueryData::~COcclusionQueryData() {}

bool COcclusionQueryData::IsValid() const { return false; }

const TDataVersion& COcclusionQueryData::GetVersion() const { return mVersion; }

const rstl::rc_ptr< CCachedQueryData >& COcclusionQueryData::GetQueryDataCache() const { return mCache; }

bool COcclusionQueryData::VersionChanged(const TDataVersion& version) const {
  return version.second != mVersion.second || version.first != mVersion.first;
}

void COcclusionQueryData::InitializeQuery(uchar& query) const {}

int COcclusionQueryData::SetPathQueryMemory(uchar& query, TDataStream& memory) const { return 0; }

int COcclusionQueryData::GetTomeCount() const { return 0; }

int COcclusionQueryData::GetSize(int tome) const { return 0; }

int COcclusionQueryData::GetSize() const { return 0; }

int COcclusionQueryData::GetObjectCount() const { return 0; }

int COcclusionQueryData::GetGateCount() const { return 0; }

uint COcclusionQueryData::GetOcclusionId(int index) const { return uint(-1); }

int COcclusionQueryData::FindGateIndex(uint id) const { return 0; }

int COcclusionQueryData::GetGateStateSize() const { return 0; }

int COcclusionQueryData::GetOcclusionIds(int object, TIdVector& ids) const { return 0; }

} // namespace NOcclusion
