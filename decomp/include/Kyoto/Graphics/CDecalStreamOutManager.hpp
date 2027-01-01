#pragma once

#include "Kyoto/Alloc/IAllocator.hpp"
#include "Kyoto/Basics/CStopwatch.hpp"
#include "Kyoto/Graphics/CGraphicsStreamOutStatsQueryToken.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Graphics/NGraphicsPerf.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/tracked_allocator.hpp"
#include "types.h"

class CGraphicsDeviceContext;

namespace NRenderDecal {
// The vertex buffers that the graphics processor fills with the triangles below decals. The names of the fields are
// guesses.
class CDecalStreamOutManager {
public:
  typedef rstl::ncrc_ptr< CGraphicsVertexBufferToken > TBuffer;

  enum EStreamOutStatus : int { kSOS_Submitted, kSOS_Idle }; // the names are guesses
  enum EBufferState : int { kBS_Ready, kBS_Retired };

  struct SDecalGeometryBuffer {
    inline SDecalGeometryBuffer() : mResidentCount(0), mState(kBS_Ready), mKey(0) {}

    TBuffer mBuffer;
    int mResidentCount; // the decals in it
    EBufferState mState;
    uint mKey; // the memory manager's
  };

  // Of what was submitted last. The names are guesses.
  struct SCompletedResults {
    inline SCompletedResults(const SStreamOutStats* stats, float cpuTime, float gpuTime)
    : mStats(stats), mCpuTime(cpuTime), mGpuTime(gpuTime) {}

    const SStreamOutStats* mStats;
    float mCpuTime; // in milliseconds
    float mGpuTime;
  };

  explicit CDecalStreamOutManager(uint maximumVertices);
  ~CDecalStreamOutManager();

  void InitializeStreamOutBuffers(CGraphicsVertexComponentCollector&& components, int count);
  TBuffer BuildStreamOutBuffer(uint& key) const;
  uint GetMaximumStreamOutVertices() const;
  EStreamOutStatus GetStreamOutStatus() const;
  rstl::optional_object< SCompletedResults > GetCompletedResults(CGraphicsDeviceContext& context) const;
  void TransitionStatus(EStreamOutStatus status);
  void BeginStatTracking(CGraphicsDeviceContext& context);
  void EndStatTracking(CGraphicsDeviceContext& context);
  void AdvanceStream(uint vertices);
  void RetireCurrentStreamBuffer();
  SDecalGeometryBuffer* NextReadyGeometryBuffer();
  uint GetStreamOffset() const;
  uint GetCurrentGeometryBufferIndex() const;
  uint GetCurrentVertIndex() const;
  SDecalGeometryBuffer* ActiveGeometryBuffer();
  const SDecalGeometryBuffer* GetGeometryBuffer(uint index) const;
  void IncResidentCount(uint index);
  void DecResidentCount(uint index);

private:
  EStreamOutStatus mStatus;
  uint mMaximumVertices;
  uint mStreamOffset; // in bytes
  uint mVertexStride;
  rstl::growable_reserved_vector< SDecalGeometryBuffer, 4,
                                  rstl::tracked_allocator< IAllocator::ECategory(7), IAllocator::EHint(0), 8 > >
      mBuffers;
  SDecalGeometryBuffer* mCurrent;
  rstl::ncrc_ptr< CGraphicsStreamOutStatsQueryToken > mStatsQuery;
  float mCpuTime;
  CStopwatch mStopwatch;
  rstl::ncrc_ptr< NGraphicsPerf::CGraphicsProfile > mProfile;
  bool xf0_;
  CGraphicsVertexComponentCollector mComponents;
};
CHECK_SIZEOF(CDecalStreamOutManager, 0x120);
} // namespace NRenderDecal
