#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IPhaseResponderGOC.hpp"
#include "MetroidPrime/ISplineMotionContext.hpp"
#include "MetroidPrime/NObjectFollow.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/Typedefs/OrientationSplineControl/IOrientationSplineControl.hpp"
#include "MetroidPrime/Typedefs/PositionSplineControl/IPositionSplineControl.hpp"
#include "MetroidPrime/Typedefs/ScaleSplineControl/IScaleSplineControl.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/pair.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAxisAngle;
class CGameSplineTimeData;
class CPathControlGOC;
struct SLdrRealActionPayload;
struct SLdrSetTimeWithOffsetPayload;
struct SLdrSplineMotion;
struct SLdrSplineRebuildActionPayload;

namespace NSplineMotionGOC {
// The values' names are guesses: what a rebuild takes as the place the objects started from.
enum ERebuildOption { kRO_KeepInitial, kRO_FromCurrent };
enum ECalculateDurationOption { kCDO_Unknown0, kCDO_Unknown1, kCDO_Unknown2, kCDO_Unknown3 };
} // namespace NSplineMotionGOC

// Moves, turns and scales objects by splines over time: the one it belongs to, or those it is linked to.
class CSplineMotionGOC : public CGameObjectComponent {
public:
  // One of the objects it moves.
  struct STransformObject {
    TUniqueId mId;
    CTransform4f mInitialTransform;
    CVector3f mInitialScale;
    CVector3f mPostRotationOffset;
    bool mFinalPositionPending; // the event for it comes only once
    bool mFinalOrientationPending;
  };

  class CSplineMotionContext : public ISplineMotionContext {
  public:
    CSplineMotionContext(const CSplineMotionGOC& motion, float dt);
    ~CSplineMotionContext() override;
    float GetTime() const override;
    float GetDeltaTime() const override;
    float GetInitialTime() const override;
    float GetDuration() const override;
    TUniqueId GetUniqueId() const override;
    TUniqueId GetTargetObjectId(const CStateManager& mgr, NSplineMotionGOC::ETargetPreference preference,
                                NSplineMotionGOC::EAllowInactiveTargets allowInactive) const override;
    const CEntityGOC* GetEntityGOC() const override;
    const CPathControlGOC* GetPathControl(const CStateManager& mgr) const override;
    const CGameSplineTimeData* GetGameSplineTimeData() const override;
    CVector3f GetCentroidOfMovedObjects(const CStateManager& mgr) const override;
    bool IsLooping() const override;
    bool ReversesAtEnd() const override;
    bool IsMovingForward() const override;
    bool ReachedEndPoint() const override;
    bool ApplyRotationAsAngularVelocity() const override;
    bool LocalSpaceRotation() const override;
    inline void SetTime(float time) { mTime = time; } // the name is a guess

  private:
    const CSplineMotionGOC& mMotion;
    float mTime;
    float mDeltaTime;
  };

  COMPONENT_CASTS(CSplineMotionGOC);

  CSplineMotionGOC(SGOComponentInfo& info);
  ~CSplineMotionGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  enum ESetTimeMovingDirection { kSTMD_Forward, kSTMD_Backward, kSTMD_Unchanged, kSTMD_FromChange }; // the names are guesses
  enum ESetTimeForceTransformUpdate { kSTFTU_No, kSTFTU_Yes }; // as are these

  float GetTime() const;
  void SetTime(CStateManager& mgr, float time, ESetTimeMovingDirection direction, ESetTimeForceTransformUpdate update);
  void SetTimePercentage(CStateManager& mgr, float percentage, ESetTimeMovingDirection direction,
                         ESetTimeForceTransformUpdate update);
  void SetUseExternalTime(CStateManager& mgr, bool useExternalTime);
  void QueueGotoTimeAction(TUniqueId sender, float time);
  void SetPhase(CStateManager& mgr, float phase);
  void SetExternallyDriven(CStateManager& mgr, const IPhaseResponderGOC::EExternallyDriven& driven);
  void ResetPhase(CStateManager& mgr);
  // The game inlines it; the names of it and its field are guesses.
  inline void SetPlaybackRate(float rate) {
    if (!mUseExternalTime) {
      mPlaybackRate = rate;
    }
  }
  inline bool GetUseExternalTime() const { return mUseExternalTime; } // the game inlines it; the name is a guess
  inline float GetDuration() const { return mDuration; } // so is this

  void OnAction_NextWaypoint(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ResetToInitialTransform(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ResetToZeroTime(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ResetToInitialTime(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ResetToInitialTimeAndStop(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ResetToInitialRotation(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetDirectionBackwardsAndStart(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_RestartFromCurrent(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Start(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetDirectionBackwards(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ReverseDirections(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ResetToInitialPosition(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetDirectionForwards(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ReverseDirectionsAndStart(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ResetToInitialTimeAndStart(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetDirectionForwardsAndStart(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ResetToInitialScale(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_RefireFinalOrientationReachedIfPossible(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetSplineOrientation(CStateManager& mgr, const CScriptMsg& msg);

  void OnAction_Rebuild(CStateManager& mgr, const CScriptMsg& msg, const SLdrSplineRebuildActionPayload& payload);
  void OnAction_StartAndGotoTime(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload);
  void OnAction_StopAndSetTime(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload);
  void OnAction_SetTimeWithOffset(CStateManager& mgr, const CScriptMsg& msg,
                                  const SLdrSetTimeWithOffsetPayload& payload);

  static NScriptMsg::EScriptAction GetResetToInitialTimeAndStartAction();
  static NScriptMsg::EScriptAction GetResetToInitialTimeAndStopAction();
  static NScriptMsg::EScriptAction GetSetDirectionAction(bool forward);
  static NScriptMsg::EScriptAction GetStartAction();
  static NScriptMsg::EScriptAction GetStopAction();

  void Think(CStateManager& mgr, float dt);
  void ObjectFollowAfterUpdate(CStateManager& mgr, const float dt, const NObjectFollow::EMovedObject moved);
  void AfterThink(CStateManager& mgr, float dt);

  void RebuildTransformObjects(CStateManager& mgr, NSplineMotionGOC::ERebuildOption option);
  void SnapToNearestSplinePosition(CStateManager& mgr);
  float GetTimePercentage() const;
  CTransform4f GetPredictedTransform(const CStateManager& mgr, float dt, float x) const;
  void SetIsMovingForward(CStateManager& mgr, bool forward);
  void Start(CStateManager& mgr);
  void Stop(CStateManager& mgr);
  CPathControlGOC* PathControl(CStateManager& mgr) const;
  const CPathControlGOC* GetPathControl(const CStateManager& mgr) const;
  void GetExternalObjectsToTransformId(const CStateManager& mgr, NSplineMotionGOC::EAllowInactiveTargets allowInactive,
                                       rstl::growable_reserved_vector< TUniqueId, 32 >& ids) const;
  TUniqueId GetTargetObjectId(const CStateManager& mgr, NSplineMotionGOC::ETargetPreference preference,
                              NSplineMotionGOC::EAllowInactiveTargets allowInactive) const;
  void AddExternalObjectToTransform(CStateManager& mgr, const CEntityGOC& entity);
  void RemoveExternalObjectToTransform(CStateManager& mgr, const CEntityGOC& entity);
  void SetAlwaysUpdateTransform(bool always);
  const CGameSplineTimeData* GetGameSplineTimeData() const;
  CVector3f GetCentroidOfMovedObjects(const CStateManager& mgr) const;

private:
  enum EResetTimeOption { kRTO_InitialTime, kRTO_ZeroTime }; // the values' names are guesses
  enum ESetTimeWarpedToNewTime { kSTWTNT_No, kSTWTNT_Yes }; // as are these

  // The game inlines these; the names are guesses.
  inline float GetInitialTime() const;
  inline void SendDirectionEvent(CStateManager& mgr);

  void EntityLoaded_SharedWithGenerationReset(CStateManager& mgr);
  void UpdateHandles(CStateManager& mgr);
  void UpdateConstrainingVolumes(const CStateManager& mgr);
  void CalculateDuration(CStateManager& mgr, const ISplineMotionContext& context,
                         NSplineMotionGOC::ECalculateDurationOption option);
  void UpdateTransform(CStateManager& mgr, float dt);
  bool ShouldUpdateTransform() const;
  void UpdateTransformCallback(CStateManager& mgr);
  void RebuildPathSplineCallback(CStateManager& mgr);
  void UpdatePosition(CStateManager& mgr, float dt);
  void UpdateRotation(CStateManager& mgr, float dt);
  void UpdateScale(CStateManager& mgr, float dt);
  void HandleConstrainToVolume(CStateManager& mgr);
  bool ShouldAlwaysUpdateRotation() const;
  // Both return how much time the motion took: less at the end of it.
  float UpdateTime(CStateManager& mgr, float dt);
  float SetTimeInternal(CStateManager& mgr, float time, ESetTimeWarpedToNewTime warped);
  float ModifyPredictionTimeForEndConditions(float time) const;
  void UpdatePositionForObj(const CStateManager& mgr, const CSplineMotionContext& context, const CTransform4f& xf,
                            const STransformObject& object, CVector3f& position) const;
  void UpdateRotationForObj(const CStateManager& mgr, const CSplineMotionContext& context,
                            const CTransform4f& initialXf, const CTransform4f& xf, const STransformObject& object,
                            CAxisAngle& rotation, CTransform4f& result, CVector3f& offset) const;
  void HandleFinalPositionReachedEvent(CStateManager& mgr, const ISplineMotionContext& context,
                                       STransformObject& object, CTransform4f initialXf, CTransform4f xf,
                                       CVector3f position);
  void HandleFinalOrientationReachedEvent(CStateManager& mgr, const ISplineMotionContext& context,
                                          STransformObject& object, CTransform4f initialXf, CTransform4f xf,
                                          const CAxisAngle& rotation);
  void Reset(CStateManager& mgr, EResetTimeOption time, NSplineMotionGOC::ERebuildOption rebuild);
  void ResetCollision(CStateManager& mgr);
  void UpdateThinkHandle();
  void UpdateAfterThinkHandle();
  void CreateSpecialCallbacksForEntity(CStateManager& mgr, const TUniqueId& id);
  void StopDrivingEntity(const TUniqueId& id);
  STransformObject RebuildTransformObject(CEntityGOC& entity, NSplineMotionGOC::ERebuildOption option,
                                          const rstl::vector< STransformObject >& old) const;
  void ConnectThinkHandles(CStateManager& mgr);

  TFrameSignal::slot mThinkSlot; // unless it goes after an object that follows another
  NObjectFollow::TMovedSignal::slot mObjectFollowAfterUpdateSlot;
  TFrameSignal::slot mAfterThinkSlot;
  rstl::auto_ptr< IPositionSplineControl > mPositionControl;
  rstl::auto_ptr< IOrientationSplineControl > mOrientationControl;
  rstl::auto_ptr< IScaleSplineControl > mScaleControl;
  rstl::vector< STransformObject > mTransformObjects;
  rstl::vector< TUniqueId > mConstrainingVolumes;
  TUniqueId mPathControlId;
  TUniqueId mSplineOrientationId;
  float mTime;
  float mGotoTime; // where it stops; -1 for nowhere
  float mDuration;
  float mPlaybackRate;
  float mInverseDuration;
  bool mAlwaysUpdateTransform;
  bool mMoving;
  bool mMovingForward;
  bool mReachedEnd;
  bool mUseExternalTime;
  bool mSendReachedStart;
  bool mSendReachedEnd;
  bool mForceTransformUpdate;
  CTransform4f mSplineOrientation;
  CTransform4f mInverseSplineOrientation;
  rstl::single_ptr< ISlot > mSplineTransformUpdatedSlot;
  rstl::single_ptr< ISlot > mRebuildPathSlot;
  rstl::vector< rstl::pair< TUniqueId, rstl::single_ptr< ISlot > > > mEntityCallbacks;

  friend class CSplineMotionContext;
  friend struct SSplineMotionGOCLayout;
};
CHECK_SIZEOF(CSplineMotionGOC, 0x200);
CHECK_SIZEOF(CSplineMotionGOC::STransformObject, 0x50);
CHECK_SIZEOF(CSplineMotionGOC::CSplineMotionContext, 0x18);
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SSplineMotionGOCLayout {
  CHECK_OFFSETOF(CSplineMotionGOC, mUseExternalTime, 0x170);
  CHECK_OFFSETOF(CSplineMotionGOC, mEntityCallbacks, 0x1e8);
};
#pragma clang diagnostic pop
