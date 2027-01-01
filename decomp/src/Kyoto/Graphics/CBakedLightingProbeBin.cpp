#include "Kyoto/Graphics/CBakedLightingProbeBin.hpp"

#include "rstl/reserve_by_doubling.hpp"

CBakedLightingProbeHandle::CBakedLightingProbeHandle() : mIndex(kInvalid) {}

CBakedLightingProbeHandle::~CBakedLightingProbeHandle() {}

CBakedLightingProbeHandle CBakedLightingProbeHandle::MakeInvalid() { return CBakedLightingProbeHandle(uint(kInvalid)); }

CBakedLightingProbeHandle CBakedLightingProbeHandle::MakeInitialized() {
  return CBakedLightingProbeHandle(uint(kInitialized));
}

bool CBakedLightingProbeHandle::IsInvalid() const { return mIndex == kInvalid; }

bool CBakedLightingProbeHandle::IsInitialized() const { return mIndex == kInitialized; }

bool CBakedLightingProbeHandle::IsPending() const { return mIndex == kPending; }

bool CBakedLightingProbeHandle::IsComplete() const { return mIndex < kPending; }

void CBakedLightingProbeHandle::SetPending() { mIndex = kPending; }

uint CBakedLightingProbeHandle::GetProbeIndex() const { return mIndex; }

void CBakedLightingProbeHandle::SetProbeIndex(uint index) { mIndex = index; }

CBakedLightingProbeBin::CBakedLightingProbeBin(NRenderMemory::TAllocator& alloc)
: mPositions(NRenderMemory::TReferenceAllocator(alloc)), mHandles(NRenderMemory::TReferenceAllocator(alloc)) {}

CBakedLightingProbeBin::~CBakedLightingProbeBin() {}

void CBakedLightingProbeBin::RequestEvaluation(CBakedLightingProbeHandle* handle, const CVector3f& position) {
  if (handle == nullptr) {
    return;
  }
  handle->SetPending();
  rstl::reserve_by_doubling(mPositions, mPositions.size() + 1, 1);
  rstl::reserve_by_doubling(mHandles, mHandles.size() + 1, 1);
  mPositions.push_back(position);
  mHandles.push_back(handle);
}

void CBakedLightingProbeBin::MergeEntries(const CBakedLightingProbeBin& other) {
  if (other.mPositions.size() == 0) {
    return;
  }
  mPositions.insert_into(mPositions.end(), other.mPositions.size(), other.mPositions.begin());
  mHandles.insert_into(mHandles.end(), other.mHandles.size(), other.mHandles.begin());
}
