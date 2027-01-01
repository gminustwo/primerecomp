#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Occlusion/NOcclusion.hpp"
#include "rstl/bit_vector.hpp"
#include "rstl/pair.hpp"

namespace NOcclusion {
class COcclusionData;

typedef rstl::pair< uint, uint > TDataVersion;                    // of what, and how often it changed; a guess
typedef rstl::bit_vector< rstl::vector< uchar, TAllocator > > TBits; // the names of these are guesses
typedef rstl::vector< int, TAllocator > TIndexVector;

enum EResourceUpdate { kRU_Areas, kRU_QueryData }; // guesses
enum EResourceState { kRS_Added, kRS_Removed };

// Which rooms are loaded, and which data they need.
class CQueryDataState {
public:
  // Counts who uses what, and keeps what changed until someone has dealt with it.
  class CResourceDataTracker {
  public:
    typedef rstl::enum_bit_field< EResourceState, uchar, kRS_Removed > TStateMask;

    CResourceDataTracker();

    void Initialize(const TDataVersion& version, int count);
    void UpdateResourceState(int index, EResourceState state);
    void UpdateVersion();
    void ResetDeltas();
    const TBits& GetResourceIndexMask() const;
    const TStateMask& GetResourceStateMask() const;
    bool IsDirty() const;
    bool IsDirty(EResourceState state) const;
    const TDataVersion& GetCurrentVersion() const;
    const TIndexVector& GetResourceIndexAdds() const;
    int GetAppendedIndexCount() const;
    int GetRemovedIndexCount() const;

    // The count of what was taken out stays. The name is a guess.
    inline void Clear() {
      mVersion = TDataVersion(uint(-1), uint(-1));
      mIndexMask.clear();
      mStateMask = TStateMask();
      mAdds.clear();
      mUseCounts.clear();
    }

  private:
    TDataVersion mVersion;
    TBits mIndexMask;
    TStateMask mStateMask;
    int mRemovedCount;
    TIndexVector mAdds;
    TIndexVector mUseCounts;
  };

  CQueryDataState();
  virtual ~CQueryDataState();
  virtual void AppendArea(ESceneQueryUsage usage, uchar area, const COcclusionData& data) = 0;
  // Whether that was the one it began with, so that nothing is left.
  virtual bool RemoveArea(ESceneQueryUsage usage, uchar area, const COcclusionData& data) = 0;

  void NewResource(ESceneQueryUsage usage, uchar area, CObjectId id, const COcclusionData& data);
  void Clear();
  bool Update();
  bool IsDirty(EResourceUpdate update) const;
  void ResetDeltas();
  bool IsDirty() const;
  bool IsDirty(EResourceUpdate update, EResourceState state) const;
  int GetAppendCount(EResourceUpdate update) const;
  const TIndexVector& GetAppends(EResourceUpdate update) const;
  int GetRemoveCount(EResourceUpdate update) const;
  const TBits& GetResourceIndexMask(EResourceUpdate update) const;
  const TDataVersion& GetDataVersion(EResourceUpdate update) const;
  bool IsValid() const;

protected:
  bool mValid;
  uchar mAreaId; // where it began
  rstl::reserved_vector< CResourceDataTracker, 2 > mTrackers;
};
CHECK_SIZEOF(CQueryDataState::CResourceDataTracker, 0x48);
CHECK_SIZEOF(CQueryDataState, 0xa8);

} // namespace NOcclusion
