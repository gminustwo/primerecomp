#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CEulerAngles.hpp"
#include "MetroidPrime/NGeneration.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

namespace NGeneration {

// How a generator wants its objects. Without a place given they stay where the original is. The names of the fields are
// guesses.
struct SGenerateOptions {
  inline SGenerateOptions(const SGenerationInfo& generation, TUniqueId generatorId, const CTransform4f& xf)
  : mGeneration(generation)
  , mGeneratorId(generatorId)
  , mGeneratorTransform(xf)
  , mOffset(CVector3f::skZeroVector)
  , mRotation(CRelAngle::FromRadians(0.f), CRelAngle::FromRadians(0.f), CRelAngle::FromRadians(0.f),
              CEulerAngles::kRO_PitchYawRoll)
  , mMinScale(1.f)
  , mMaxScale(1.f)
  , mLocalOffset(false)
  , mKeepRotation(false)
  , mAddRotation(false)
  , mRelativeToGenerator(false)
  , mSetAreaTransform(true)
  , x89_(true)
  , x8a_(true)
  , mFaceHorizontally(false)
  , mRelativeToPlace(false) {}

  SGenerationInfo mGeneration;
  TUniqueId mGeneratorId; // who sends the new object its messages
  CTransform4f mGeneratorTransform;
  CVector3f mOffset;
  CEulerAngles mRotation;
  rstl::optional_object< CVector3f > mFacingTarget;
  float mMinScale; // somewhere between these two
  float mMaxScale;
  bool mLocalOffset;            // offset and rotation are relative to the new object, not to the world
  bool mKeepRotation;           // the original's
  bool mAddRotation;            // to the original's
  bool mRelativeToGenerator;    // it stands to the place as the original does to the generator
  bool mSetAreaTransform;       // the new place is also the one to go back to
  bool x89_;
  bool x8a_;
  bool mFaceHorizontally;       // face the target, or away from the origin, without looking up or down
  bool mRelativeToPlace;        // the original's own transform is relative to the place
};
CHECK_OFFSETOF(SGenerateOptions, mGeneratorTransform, 0x20);
CHECK_OFFSETOF(SGenerateOptions, mFacingTarget, 0x6c);
CHECK_OFFSETOF(SGenerateOptions, mMinScale, 0x7c);
CHECK_OFFSETOF(SGenerateOptions, mRelativeToPlace, 0x8c);
CHECK_SIZEOF(SGenerateOptions, 0x90);

} // namespace NGeneration
