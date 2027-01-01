#pragma once

#include "MetroidPrime/NScriptedMotion.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIScriptedMotionControl.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"

struct SLdrIScriptedMotionTimestamp;
struct SLdrScriptedMotionDirectionalityData;

// Moves, turns or scales an object, for as long as it lasts when that is definite.
class IScriptedMotionControl : public ITypedefInterface {
public:
  IScriptedMotionControl(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~IScriptedMotionControl() override;

  TYPEDEF_INTERFACE(ScriptedMotionControl);

  virtual void UpdateAndApplyMotion(NScriptedMotion::IContext& context, NScriptedMotion::CMovedObject& object) = 0;
  virtual const CDataEnumValue& GetTag() const = 0;
  virtual bool IsDefiniteMotion() const = 0;
  virtual float GetDuration() const = 0;
  virtual void InternalTick(NScriptedMotion::IContext& context, float dt);
  virtual void InternalReset(NScriptedMotion::IContext& context);
  virtual const SLdrIScriptedMotionTimestamp* GetInitialTimeForOverride() const = 0;
  virtual const SLdrScriptedMotionDirectionalityData* GetDirectionalityDataForOverride() const = 0;

  void Tick(NScriptedMotion::IContext& context, float dt);
  void PostUpdate(NScriptedMotion::IContext& context);
  NScriptedMotion::EDirection GetDirection() const;
  bool Start(NScriptedMotion::IContext& context, const NScriptedMotion::SDriveTypeBundle& drive);
  bool Stop(NScriptedMotion::IContext& context, const NScriptedMotion::SDriveTypeBundle& drive);
  bool Reset(NScriptedMotion::IContext& context, const NScriptedMotion::STimingData& timing);
  bool SetTime(NScriptedMotion::IContext& context, float time);
  bool SetDirection(NScriptedMotion::IContext& context, NScriptedMotion::EDirection direction);
  bool ReverseDirection(NScriptedMotion::IContext& context);

  // The motion tracks inline these; the names are guesses.
  inline float GetTime() const { return mTiming.mTime; }
  inline bool IsMoving() const { return IsDriven(); }
  inline bool IsOnlySelfDriven() const { return !mParentDriven && !mDecayedDriven && mSelfDriven; }

protected:
  bool IsDriven() const { return mSelfDriven || mParentDriven || mDecayedDriven; } // the name is a guess

  NScriptedMotion::STimingData mTiming;
  float mPreviousTime;
  bool mSelfDriven;
  bool mParentDriven;
  bool mDecayedDriven;
};
CHECK_SIZEOF(IScriptedMotionControl, 0x28);
