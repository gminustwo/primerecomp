#include "MetroidPrime/CAnimationParametersMP1.hpp"

#include "Kyoto/Basics/CStringExtras.hpp"
#include "rstl/string.inl"

CAnimationParametersMP1::CAnimationParametersMP1(const CObjectId& acs, int character,
                                                 int defaultAnim)
: mACSFile(acs)
, mCharacter(CStringExtras::CreateFromInteger(character))
, mDefaultAnim(CStringExtras::CreateFromInteger(defaultAnim)) {}

CAnimationParametersMP1::CAnimationParametersMP1(const CObjectId& acs, const rstl::string& character,
                                                 const rstl::string& defaultAnim)
: mACSFile(acs), mCharacter(character), mDefaultAnim(defaultAnim) {}

// The old files don't fit any more.
CAnimationParametersMP1 CAnimationParametersMP1::LoadAnimationParameters(CInputStream&) {
  return CAnimationParametersMP1(CObjectId::Invalid(), 0, 0);
}
