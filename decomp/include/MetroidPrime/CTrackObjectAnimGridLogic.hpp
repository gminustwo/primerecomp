#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/Typedefs/AnimationGridDriver/IAnimationGridDriver.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CChar;
struct SLdrAnimGridDriverTrackObject;

// Aims a grid of animations at an object. The names of the fields are guesses.
class CTrackObjectAnimGridLogic {
public:
  CTrackObjectAnimGridLogic(const SLdrAnimGridDriverTrackObject& data);

  void Configure(CStateManager& mgr, TUniqueId id,
                 const TFunctorR< void, CStateManager&, const IAnimationGridDriver::ELogicEvent >& callback);
  // Where in the grid to be.
  CVector2f UpdateGrid(CStateManager& mgr, float dt, const CEntityGOC* target);
  void Reset(CStateManager& mgr);

private:
  void UpdateLockTimer(float dt);
  CVector2f GetLocatorDeltas(CStateManager& mgr, const CChar& chr, const CVector3f& target) const;
  CVector2f GetCameraFacingDeltas(CStateManager& mgr, const CChar& chr, const CVector3f& target) const;
  CVector2f GetDeltas(CStateManager& mgr, const CChar& chr, const CVector3f& target) const;
  rstl::optional_object< CVector3f > GetPlayerTargetPosition(CStateManager& mgr, float dt, const CChar& chr);
  rstl::optional_object< CVector3f > GetTargetPosition(CStateManager& mgr, float dt, const CChar& chr,
                                                       const CEntityGOC* target);

  const SLdrAnimGridDriverTrackObject* mData;
  TUniqueId mId;
  CVector2f mDeltas;
  int mLocator;
  bool mAtRest;
  float mNegativeScaleX;
  float mPositiveScaleX;
  float mPositiveScaleY;
  float mNegativeScaleY;
  TFunctorR< void, CStateManager&, const IAnimationGridDriver::ELogicEvent > mCallback;
  float mLockTimer; // until it takes another player as its target
  TUniqueId mTargetId;
};
CHECK_SIZEOF(CTrackObjectAnimGridLogic, 0x58);
