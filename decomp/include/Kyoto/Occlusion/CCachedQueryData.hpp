#pragma once

#include "Kyoto/Occlusion/COcclusionData.hpp"
#include "Kyoto/Occlusion/CQueryDataState.hpp"
#include "rstl/rc_ptr.hpp"

namespace NOcclusion {

// Copies of the data the loaded rooms need.
class CCachedQueryData {
public:
  typedef rstl::vector< rstl::rc_ptr< CQueryData >, TAllocator > TData; // the names are guesses
  typedef rstl::vector< uchar*, TAllocator > TImplPtrs;

  CCachedQueryData();
  CCachedQueryData(ESceneQueryUsage usage, const CQueryDataState& state, const COcclusionData& data);
  // Takes over what is still needed.
  CCachedQueryData(ESceneQueryUsage usage, const CQueryDataState& state, const COcclusionData& data,
                   const CCachedQueryData& old);

  int GetCachedCount() const;
  const TData& GetCachedData() const;
  bool IsValid() const;
  uchar* GetUniqueImplPtr(int index) const;
  void GetUniqueImplPtrs(TImplPtrs& out) const;

private:
  inline void Append(const CQueryDataState& state, const COcclusionData& data); // the name is a guess

  ESceneQueryUsage mUsage;
  TData mData;
};
CHECK_SIZEOF(CCachedQueryData, 0x18);

} // namespace NOcclusion
