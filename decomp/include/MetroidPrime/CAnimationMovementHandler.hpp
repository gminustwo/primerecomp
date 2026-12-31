#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CChar;
class CStateManager;

// Moves an actor by what its animations say. The names of the fields and of the enum's values are guesses.
class CAnimationMovementHandler {
public:
  enum EMovementFlag { kMF_StopTranslation, kMF_StopRotation, kMF_Count };
  typedef rstl::enum_bit_field< EMovementFlag, uint, kMF_Count > TMovementFlags;
  typedef TSignalR< void, CStateManager&, const float > TMovementSignal;

  static const TMovementFlags skMovementFlagsNone;
  static const TMovementFlags skMovementFlagsStopTranslation;
  static const TMovementFlags skMovementFlagsStopRotation;
  static const TMovementFlags skMovementFlagsStopTranslationAndRotation;

  CAnimationMovementHandler();

  CQuaternion GetAdjustedRotationDelta() const;
  void UpdateAllConstraints(const CChar& character);
  // Whether a state of the character's skeleton stops one of them.
  void UpdateConstraint(const CChar& character, uint flag, const rstl::string& state);
  void Update(CStateManager& mgr, const CChar& character, float dt);

  // The game inlines these; the names are guesses.
  inline TMovementFlags GetFlags() const { return TMovementFlags(mFlags); }
  inline void SetFlags(const TMovementFlags& flags) { mFlags = flags.GetBits(); }
  inline void SetScale(const CVector3f& scale) { mScale = scale; }
  inline CVector3f GetAdjustedTranslation() const { return CVector3f::ByElementMultiply(mTranslation, mScale); }
  inline void SetRotationScale(float scale) { mRotationScale = scale; }
  inline bool HasAny(const TMovementFlags& flags) const { return (mFlags & flags.GetBits()) != 0; }
  inline CVector3f GetScaledTranslation() const {
    return CVector3f(mTranslation.GetX() * mScale.GetX(), mTranslation.GetY() * mScale.GetY(),
                     mTranslation.GetZ() * mScale.GetZ());
  }
  inline float GetPlaybackScale() const { return mPlaybackScale; }
  inline void SetPlaybackScale(float scale) { mPlaybackScale = scale; }
  inline TMovementSignal& Signal() { return mSignal; }

private:
  bool mHasMovement; // whether an animation ever had one
  CVector3f mTranslation;
  CQuaternion mRotation;
  TMovementSignal mSignal; // once a frame
  float mPlaybackScale;    // of the time the render method gets
  CVector3f mScale;        // of the translation
  float mRotationScale;
  uint mFlags : kMF_Count; // of EMovementFlag
};
CHECK_SIZEOF(CAnimationMovementHandler, 0x60);
