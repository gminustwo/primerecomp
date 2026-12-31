#pragma once

#include "Kyoto/Occlusion/COcclusionQuery.hpp"
#include "Kyoto/Occlusion/CQueryResults.hpp"

namespace NOcclusion {

// The names of the values are guesses.
enum EQueryType { kQT_None = -1, kQT_Portal, kQT_Frustum, kQT_Caster, kQT_Cascade };
enum EQueryMethod { kQM_None = -1, kQM_Single, kQM_Multithreaded };

// The answers of the two halves, and both together.
class CQueryIdManager {
public:
  CQueryIdManager();

  bool IsValid() const;
  void InitQueryDataIds(int count);
  void InitOcclusionIds(int count);
  const TIndexVector& GetQueryDataIds(EQueryId id) const;
  TIndexVector& QueryDataIds(EQueryId id);
  const TIdVector& GetOcclusionIds(EQueryId id) const;
  TIdVector& OcclusionIds(EQueryId id);
  bool ProcessQueryDataIds(EQueryMethod method, bool success);
  bool ProcessOcclusionIds(EQueryMethod method, bool success, CQueryResults& results);
  bool ProcessOcclusionIdsMT(EQueryType type, EQueryId id, const rstl::vector< TIdVector, TAllocator >& idsOfObjects);
  inline const TVisibleIds& GetAllOcclusionIds() const { return mOcclusionIds; } // a guess

private:
  int mQueryDataCount;
  rstl::reserved_vector< TIndexVector, 3 > mQueryDataIds; // the last one for both
  int mOcclusionCount;
  TVisibleIds mOcclusionIds;
};
CHECK_SIZEOF(CQueryIdManager, 0x70);

} // namespace NOcclusion
