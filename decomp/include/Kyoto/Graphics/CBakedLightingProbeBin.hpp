#pragma once

#include "Kyoto/Graphics/NRenderMemory.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// Which of the light probes that were worked out for this picture is somebody's.
class CBakedLightingProbeHandle {
public:
  CBakedLightingProbeHandle();
  ~CBakedLightingProbeHandle();
  static CBakedLightingProbeHandle MakeInvalid();
  static CBakedLightingProbeHandle MakeInitialized();

  bool IsInvalid() const;
  bool IsInitialized() const;
  bool IsPending() const;
  bool IsComplete() const;
  void SetPending();
  uint GetProbeIndex() const;
  void SetProbeIndex(uint index);

private:
  // The names are guesses. Anything below is a probe's number, of which there are at most 1024.
  enum : uint { kPending = 0x401, kInitialized, kInvalid };

  explicit inline CBakedLightingProbeHandle(uint index) : mIndex(index) {}

  uint mIndex;
};
CHECK_SIZEOF(CBakedLightingProbeHandle, 0x4);

// The places in one group of rooms where the light is wanted for a picture.
class CBakedLightingProbeBin {
public:
  typedef rstl::vector< CVector3f, NRenderMemory::TReferenceAllocator > TPositions;                 // the names are
  typedef rstl::vector< CBakedLightingProbeHandle*, NRenderMemory::TReferenceAllocator > THandles; // guesses

  explicit CBakedLightingProbeBin(NRenderMemory::TAllocator& alloc);
  inline CBakedLightingProbeBin(const CBakedLightingProbeBin& other)
  : mPositions(other.mPositions), mHandles(other.mHandles) {}
  ~CBakedLightingProbeBin();

  void RequestEvaluation(CBakedLightingProbeHandle* handle, const CVector3f& position);
  void MergeEntries(const CBakedLightingProbeBin& other);

  inline const TPositions& GetPositions() const { return mPositions; }
  inline const THandles& GetHandles() const { return mHandles; }

private:
  TPositions mPositions;
  THandles mHandles;
};
CHECK_SIZEOF(CBakedLightingProbeBin, 0x30);
