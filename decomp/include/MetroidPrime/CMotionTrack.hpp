#pragma once

#include "Kyoto/CDataEnumValue.hpp"
#include "MetroidPrime/NScriptedMotion.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionTrack.hpp"
#include "MetroidPrime/Typedefs/ScriptedMotionControl/IScriptedMotionControl.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"
#include "types.h"

struct SLdrIScriptedMotionTimestamp;

namespace NScriptedMotion {
// Controls that run at the same time. The names of the fields are guesses.
class CMotionTrack {
public:
  explicit CMotionTrack(const SLdrScriptedMotionTrack& data);
  ~CMotionTrack();

  static void RefreshFromScriptData(rstl::auto_ptr< CMotionTrack >& track, const SLdrScriptedMotionTrack& data);
  void RefreshControls();

  void Tick(IContext& context, float dt);
  void UpdateAndApplyMotion(IContext& context, CMovedObject& object);
  void PostUpdate(IContext& context);

  float GetCurrentTime() const;
  float GetEffectiveDuration() const; // of the longest control that moves
  float GetAbsoluteDuration() const;  // of the longest of all
  rstl::optional_object< EDirection > GetDirection() const;
  bool IsMoving() const;
  bool IsSelfDriven() const;

  bool TrackStart(IContext& context, const SDriveTypeBundle& drive);
  bool TrackStop(IContext& context, const SDriveTypeBundle& drive);
  bool TrackReset(IContext& context, const STimingData& timing);
  bool TrackSetDirection(IContext& context, EDirection direction);
  bool TrackReverseDirection(IContext& context);
  bool TrackSetTime(IContext& context, float time);
  STimingData OverrideTimingData(IContext& context, const STimingData& timing) const;

  SActionResult ControlStart(IContext& context, const CDataEnumValue& control, const SDriveTypeBundle& drive);
  SActionResult ControlStop(IContext& context, const CDataEnumValue& control, const SDriveTypeBundle& drive);
  SActionResult ControlReset(IContext& context, const CDataEnumValue& control, const STimingData& timing);
  SActionResult ControlSetDirection(IContext& context, const CDataEnumValue& control, EDirection direction);
  SActionResult ControlReverseDirection(IContext& context, const CDataEnumValue& control);
  SActionResult ControlSetTime(IContext& context, const CDataEnumValue& control,
                               const SLdrIScriptedMotionTimestamp& timestamp);

  // The game inlines these; the names are guesses.
  inline const CDataEnumValue& GetTag() const { return mData.mScriptedMotionCommonDefiniteData.mTag; }
  inline bool IsDrivenByParent() const { return mParentDriven || mDecayedDriven; }

private:
  SLdrScriptedMotionTrack mData;
  rstl::vector< rstl::auto_ptr< IScriptedMotionControl > > mControls;
  float mPreviousTime;
  bool mParentDriven;
  bool mDecayedDriven;
};
CHECK_SIZEOF(CMotionTrack, 0x60);
} // namespace NScriptedMotion
