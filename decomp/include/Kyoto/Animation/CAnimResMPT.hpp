#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "Kyoto/Math/CScale3f.hpp"
#include "rstl/string.hpp"
#include "types.h"

// Which character of an animation set an object shows, how large, and what it does at first.
class CAnimResMPT {
public:
  inline CAnimResMPT(const CObjectId& id, const CScale3f& scale, const CStringHashedCase& character,
                     const CStringHashedCase& defaultAnim, bool loop)
  : mId(id), mScale(scale), mCharacter(character), mDefaultAnim(defaultAnim), mLoop(loop) {}
  inline CAnimResMPT(const CObjectId& id, const CScale3f& scale, const rstl::string& character,
                     const rstl::string& defaultAnim, bool loop)
  : mId(id), mScale(scale), mCharacter(character), mDefaultAnim(defaultAnim), mLoop(loop) {}

  inline const CObjectId& GetId() const { return mId; }
  inline const CScale3f& GetScale() const { return mScale; }
  inline const CStringHashedCase& GetCharacter() const { return mCharacter; }
  inline const CStringHashedCase& GetDefaultAnim() const { return mDefaultAnim; }
  inline bool GetIsLoop() const { return mLoop; }
  inline void SetDefaultAnim(const CStringHashedCase& name) { mDefaultAnim = name; }

  static const CStringHashedCase skInvalidAnimation;
  static const CStringHashedCase skDefaultAnimation;
  static const CStringHashedCase skInvalidCharacter;
  static const CStringHashedCase skDefaultCharacter;

private:
  CObjectId mId;
  CScale3f mScale;
  CStringHashedCase mCharacter;
  CStringHashedCase mDefaultAnim;
  bool mLoop;
};
CHECK_SIZEOF(CAnimResMPT, 0x68);
