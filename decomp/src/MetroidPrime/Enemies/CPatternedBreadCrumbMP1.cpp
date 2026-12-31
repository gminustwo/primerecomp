#include "MetroidPrime/Enemies/CPatternedBreadCrumbMP1.hpp"

#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchAdapterMP1.hpp"

CPatternedBreadCrumbMP1::CPatternedBreadCrumbMP1() {}

CPatternedBreadCrumbMP1::~CPatternedBreadCrumbMP1() {}

void CPatternedBreadCrumbMP1::TryDropCrumb(const CPatternedMP1& patterned) {
  const CVector3f pos = patterned.GetTransform().GetTranslation();
  if (!mPoint.valid() || (pos - *mPoint).MagSquared() >= 25.f) {
    if (const_cast< CPatternedMP1& >(patterned).GetSearchPath()->OnPath(pos) == 0) {
      mPoint = pos;
    }
  }
}

CVector3f CPatternedBreadCrumbMP1::GetPoint(const CPatternedMP1& patterned) const {
  return mPoint.valid() ? *mPoint : patterned.GetTransform().GetTranslation();
}
