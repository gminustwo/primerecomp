#pragma once

#include "MetroidPrime/FSM/CFSMParameterData.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

// What the animation controllers and their states share. The names of the values and fields are guesses.
namespace NAnimationController {

enum ELoopAnimation { kLA_No, kLA_Yes };
enum EMirroringMode {
  kMM_None,
  kMM_LeftSide, // mirrored on side 0
  kMM_RightSide // mirrored on side 1
};
enum EAnimationTarget { kAT_Master, kAT_Slave };
// Where a movement in a character's own space goes. The names of the values are guesses.
enum EAnimationFacing {
  kAF_Unknown = -1,
  kAF_NegativeX,
  kAF_PositiveX,
  kAF_PositiveY,
  kAF_NegativeY,
};

enum ESnapTransitionAfterReset { kSTAR_No, kSTAR_Yes };
enum ESnapSlavesAfterReset { kSSAR_No, kSSAR_Yes };

// An animation: by its number, or by what it should be like.
class CAnimationInfo {
public:
  CAnimationInfo(int anim, EMirroringMode mirroring);
  CAnimationInfo(const CFSMParameterData& parameters, EMirroringMode mirroring);
  inline CAnimationInfo(const CAnimationInfo& other) = default;
  inline CAnimationInfo& operator=(const CAnimationInfo& other) = default;
  inline CAnimationInfo& operator=(CAnimationInfo&& other) {
    mAnim = other.mAnim;
    // As optional_object would if it had this; the other one's parameters are left empty.
    if (this != &other) {
      if (other.mParameters.valid()) {
        mParameters.assign(static_cast< CFSMParameterData&& >(*other.mParameters));
      } else {
        mParameters.clear();
      }
    }
    mMirroring = other.mMirroring;
    return *this;
  }

  inline int GetAnim() const { return mAnim; }
  inline const rstl::optional_object< CFSMParameterData >& GetParameters() const { return mParameters; }
  inline EMirroringMode GetMirroring() const { return mMirroring; }
  inline bool IsValid() const { return mAnim != -1 || mParameters.valid(); }

private:
  int mAnim; // -1 for none
  rstl::optional_object< CFSMParameterData > mParameters;
  EMirroringMode mMirroring;
};
CHECK_SIZEOF(CAnimationInfo, 0x54);

} // namespace NAnimationController
