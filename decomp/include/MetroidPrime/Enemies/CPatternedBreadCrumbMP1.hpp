#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CPatternedMP1;

// The last place where a creature could still find a path. The names of the fields are guesses.
class CPatternedBreadCrumbMP1 {
public:
  CPatternedBreadCrumbMP1();
  ~CPatternedBreadCrumbMP1();

  void TryDropCrumb(const CPatternedMP1& patterned);
  CVector3f GetPoint(const CPatternedMP1& patterned) const;
  inline bool HasPoint() const { return mPoint.valid(); }

private:
  rstl::optional_object< CVector3f > mPoint;
};
CHECK_SIZEOF(CPatternedBreadCrumbMP1, 0x10);
