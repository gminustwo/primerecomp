#include "Collision/CMaterialFilterMP1.hpp"

const CMaterialFilterMP1 CMaterialFilterMP1::skPassEverything(CMaterialListMP1(0xfffffffful),
                                                              CMaterialListMP1(), kFT_Always);

bool CMaterialFilterMP1::Passes(const CMaterialListMP1& list) const {
  switch (mType) {
  case kFT_Always:
    return true;
  case kFT_Include:
    return mInclude.SharesMaterials(list);
  case kFT_Exclude:
    return !mExclude.SharesMaterials(list);
  case kFT_IncludeExclude:
    return mInclude.SharesMaterials(list) && !mExclude.SharesMaterials(list);
  default:
    return true;
  }
}
