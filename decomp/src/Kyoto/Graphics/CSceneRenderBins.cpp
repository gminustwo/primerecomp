#include "Kyoto/Graphics/CSceneRenderBins.hpp"

#include "rstl/reserve_by_doubling.hpp"

CSceneRenderBins::CSceneRenderBins(NRenderMemory::TAllocator& alloc, const CTransform4f& camera,
                                   NSceneRenderContext::TFlags flags)
: mAllocator(&alloc)
, mFlags(flags)
, mInstanced(alloc, 128)
, mDepthFx(NRenderMemory::TReferenceAllocator(alloc))
, mModConNodes(NRenderMemory::TReferenceAllocator(alloc))
, mOcclusionQueries(NRenderMemory::TReferenceAllocator(alloc)) {
  for (int i = 0; i < kSRS_Count; ++i) {
    mSorts.emplace_back(alloc, camera, 128u);
  }
}

CSceneRenderBins::~CSceneRenderBins() {}

void CSceneRenderBins::AddDepthFxNodeData(const NDepthFx::SDepthFxData& data) {
  if (mDepthFx.capacity() < mDepthFx.size() + 1) {
    mDepthFx.reserve(mDepthFx.capacity() + 4);
  }
  mDepthFx.push_back(data);
}

void CSceneRenderBins::AddHardwareOcclusionQuery(const NHardwareOcclusion::SQueryInfo& query) {
  if (mOcclusionQueries.capacity() < mOcclusionQueries.size() + 1) {
    mOcclusionQueries.reserve(mOcclusionQueries.capacity() + 4);
  }
  mOcclusionQueries.push_back(query);
}

rstl::memory_array< const NHardwareOcclusion::SQueryInfo > CSceneRenderBins::GetHardwareOcclusionQueries() const {
  return rstl::memory_array< const NHardwareOcclusion::SQueryInfo >(mOcclusionQueries.data(),
                                                                   mOcclusionQueries.size());
}

void CSceneRenderBins::AddModConNode(CModConSceneNode* node) {
  if (node == nullptr) {
    return;
  }
  rstl::reserve_by_doubling(mModConNodes, mModConNodes.size() + 1, 1);
  mModConNodes.push_back(node);
}

rstl::memory_array< CModConSceneNode* > CSceneRenderBins::ModConNodes() {
  return rstl::memory_array< CModConSceneNode* >(mModConNodes.data(), mModConNodes.size());
}

bool CSceneRenderBins::HasModConNodes() const { return mModConNodes.size() != 0; }

void CSceneRenderBins::AddLightProbeQuery(CBakedLightingProbeHandle* handle, uchar group, const CVector3f& position) {
  if (group >= mProbeBins.size()) {
    mProbeBins.resize(group + 1, CBakedLightingProbeBin(*mAllocator));
  }
  mProbeBins[group].RequestEvaluation(handle, position);
}

rstl::memory_array< const CBakedLightingProbeBin > CSceneRenderBins::GetBakedLightProbeBinsByGroup() const {
  return rstl::memory_array< const CBakedLightingProbeBin >(mProbeBins.begin(), mProbeBins.size());
}

void CSceneRenderBins::Merge(const CSceneRenderBins& other) {
  mFlags = NSceneRenderContext::TFlags(mFlags.GetBits() | other.mFlags.GetBits());
  mSorts[kSRS_Unsorted].MergeEntries(other.mSorts[kSRS_Unsorted]);
  mSorts[kSRS_UnsortedConcurrent].MergeEntries(other.mSorts[kSRS_UnsortedConcurrent]);
  mSorts[kSRS_Sorted].MergeEntries(other.mSorts[kSRS_Sorted]);
  mSorts[kSRS_DelayedSorted].MergeEntries(other.mSorts[kSRS_DelayedSorted]);
  mSorts[kSRS_DepthFxSorted].MergeEntries(other.mSorts[kSRS_DepthFxSorted]);
  mInstanced.MergeEntries(other.mInstanced);
  mDepthFx.insert_into(mDepthFx.end(), other.mDepthFx.size(), other.mDepthFx.begin());
  mModConNodes.insert_into(mModConNodes.end(), other.mModConNodes.size(), other.mModConNodes.begin());
  mOcclusionQueries.insert_into(mOcclusionQueries.end(), other.mOcclusionQueries.size(),
                                other.mOcclusionQueries.begin());
  if (mProbeBins.size() < other.mProbeBins.size()) {
    mProbeBins.resize(ulong(long(other.mProbeBins.size())), CBakedLightingProbeBin(*mAllocator));
  }
  for (int i = 0; i < other.mProbeBins.size(); ++i) {
    mProbeBins[i].MergeEntries(other.mProbeBins[i]);
  }
}
