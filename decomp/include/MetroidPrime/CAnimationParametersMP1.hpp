#pragma once

#include "Kyoto/CObjectId.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CInputStream;

// Which character of an animation set, and what it does at first: by name now, by number in the GameCube game.
class CAnimationParametersMP1 {
public:
  CAnimationParametersMP1(const CObjectId& acs, int character, int defaultAnim);
  CAnimationParametersMP1(const CObjectId& acs, const rstl::string& character,
                          const rstl::string& defaultAnim);
  inline explicit CAnimationParametersMP1(CInputStream& in)
  : mACSFile(in), mCharacter(in), mDefaultAnim(in) {}

  static CAnimationParametersMP1 LoadAnimationParameters(CInputStream& in);

  inline const CObjectId& GetACSFile() const { return mACSFile; }
  inline const rstl::string& GetCharacter() const { return mCharacter; }
  inline const rstl::string& GetInitialAnimation() const { return mDefaultAnim; }

private:
  CObjectId mACSFile;
  rstl::string mCharacter;
  rstl::string mDefaultAnim;
};
CHECK_SIZEOF(CAnimationParametersMP1, 0x40);
