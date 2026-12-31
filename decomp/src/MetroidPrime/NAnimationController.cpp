#include "MetroidPrime/NAnimationController.hpp"

NAnimationController::CAnimationInfo::CAnimationInfo(int anim, EMirroringMode mirroring)
: mAnim(anim), mMirroring(mirroring) {}

NAnimationController::CAnimationInfo::CAnimationInfo(const CFSMParameterData& parameters, EMirroringMode mirroring)
: mAnim(-1), mParameters(parameters), mMirroring(mirroring) {}
