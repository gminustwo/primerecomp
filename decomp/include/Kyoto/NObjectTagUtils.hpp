#pragma once

#include "Kyoto/CObjectReference.hpp"
#include "Kyoto/CObjectTag.hpp"

namespace NObjectTagUtils {

struct CExtractKeyFromObjectReference {
  inline const CObjectTag& operator()(const CObjectReference* reference) const { return reference->GetObjectTag(); }
};

// Who asked for them doesn't matter.
struct CObjectTagTypeAndIdLess {
  inline bool operator()(const CObjectTag& a, const CObjectTag& b) const {
    return a.GetType() != b.GetType() ? a.GetType() < b.GetType() : a.GetId() < b.GetId();
  }
};

} // namespace NObjectTagUtils
