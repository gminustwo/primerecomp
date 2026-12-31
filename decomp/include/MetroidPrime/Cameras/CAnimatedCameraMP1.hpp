#pragma once

#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Math/CMotionSpline.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/Cameras/CGameCameraMP1.hpp"
#include "MetroidPrime/SObjectInfo.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/intrusive_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAnimScriptNotify;
class CStateManagerGameLogicMP1;
struct SLdrAnimatedCameraMP1;

// The values are those of CCinematicCameraMP1::EFlags; the first name is a guess.
namespace NCinematicCameraMP1 {
enum ECameraFlags { kCF_OutofPlayerEye = 0x2, kCF_IntoPlayerEye = 0x4 };
} // namespace NCinematicCameraMP1

// A camera that an animation moves. It can fly out of Samus' eye before that and back into it afterwards.
class CAnimatedCameraMP1 : public CGameCameraMP1 {
public:
  // A stretch of time in which the speed goes evenly from one to another. The names of the fields are guesses.
  struct SLinearScalingSegment {
    inline SLinearScalingSegment(float start, float end, float startScale, float endScale)
    : mStart(start), mEnd(end), mStartScale(startScale), mEndScale(endScale) {}

    float mStart;
    float mEnd;
    float mStartScale;
    float mEndScale;
  };

  CAnimatedCameraMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const SLdrAnimatedCameraMP1& data,
                     float nearz, float farz);
  ~CAnimatedCameraMP1() override;

  void* TypesMatch(int type) const override;
  void ProcessInput(const CFinalInput& input, CStateManager& mgr) override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void Reset(const CTransform4f& xf, CStateManager& mgr) override;

  void DoMoveOutState(CStateManager& mgr, float dt);
  void DoAnimatingState(CStateManager& mgr, float dt);
  void DoMoveInState(CStateManager& mgr, float dt);
  void ThinkCinematicActors(CStateManager& mgr, rstl::vector< TUniqueId >& ids, float dt);
  bool CheckFlag(NCinematicCameraMP1::ECameraFlags flag) const;
  bool GetDoMoveOut() const;
  bool GetDoMoveIn() const;
  void SaveTotalDuration();
  float GetMoveOutDuration() const;
  float GetMoveInDuration() const;
  float GetDurationRemaining() const;
  void SetCinematicCameraId(CStateManager& mgr, const TUniqueId& id);
  // Takes the ways out of and into the eye from the cinematic cameras that follow each other from that one on.
  void ConnectToCinematicCamera(CStateManager& mgr);
  void SetPreventRenderIds(CStateManager& mgr, const rstl::vector< TUniqueId >& ids);
  void AllowRenderOfObjects(CStateManager& mgr, rstl::vector< TUniqueId >& ids);
  void PreventRenderOfObjects(CStateManager& mgr, rstl::vector< TUniqueId >& ids);
  void SetCinematicActorIds(CStateManager& mgr, const rstl::vector< TUniqueId >& ids);
  void StopCinematicActors(CStateManager& mgr, rstl::vector< TUniqueId >& ids);
  void StartCinematicActors(CStateManager& mgr, rstl::vector< TUniqueId >& ids);
  void SetupCharacter(CStateManager& mgr);
  void ConnectScriptEventSignals(CStateManager& mgr);
  void Activate(CStateManager& mgr);
  void WasDeactivated(CStateManager& mgr);
  void CleanUp(CStateManager& mgr);
  // How far along something is that moves at those speeds.
  float ScaleTime(float time, const rstl::vector< SLinearScalingSegment >& segments) const;
  // Whether the animation is still running.
  bool AdvanceAnimation(float dt, CTransform4f& xf, float& fov);
  // So that the last step (or the first) is as long as the camera's there. Weak, or a newer compiler than the game's
  // leaves out the camera when it calls them, as they need nothing of it.
  [[gnu::weak]] void CalculateBeginningSplineTimeScaleParameters(const CMotionSpline& spline, float duration,
                                                                 float distance,
                                                                 rstl::vector< SLinearScalingSegment >& segments);
  [[gnu::weak]] void CalculateEndingSplineTimeScaleParameters(const CMotionSpline& spline, float duration,
                                                              float distance,
                                                              rstl::vector< SLinearScalingSegment >& segments);
  void SetPlayerActorAlpha(CStateManagerGameLogicMP1& logic);
  void PlayAnimation();
  float GetMoveOutofIntoAlpha() const;
  void OnActivatedSignal(CStateManager& mgr);
  void SolveFourSegmentValue1Time1(float scale, float value2, float duration, float& value1, float& time1) const;
  static void OnScriptEvent(void* data, const CAnimScriptNotify& notify);

private:
  enum EState { kS_Inactive, kS_MoveOut, kS_Animating, kS_MoveIn }; // guesses

  const SLdrAnimatedCameraMP1& mData;
  rstl::intrusive_ptr< NGame::SObjectInfo > mObjectInfo; // where the character is
  rstl::ncrc_ptr< CChar > mCharacter;                    // the animation is its
  int mWorldRootNode;
  int mRootNode;
  int mFovValue; // the animation can have a field of view
  CTransform4f mPlayTransform;
  EState mState;
  float mStateTime;
  CVector3f mPlayerEye;
  TUniqueId mCinematicCameraId;
  rstl::single_ptr< ISlot > mActivatedSlot;
  bool mAreaInitialized;
  CTransform4f mPreviousTransform;
  int mFrame; // of the state
  bool mConnectedMoveIn; // from here to mConnectedMoveOutDuration what the cinematic cameras say
  float mConnectedMoveInDuration;
  bool mConnectedMoveOut;
  float mConnectedMoveOutDuration;
  CTransform4f mFirstTransform; // of the animation's first two frames
  CTransform4f mSecondTransform;
  float mFirstFov;
  float mSecondFov;
  CVector3f mFirstTarget;
  CVector3f mSecondTarget;
  float mTotalDuration;
  float mAnimationDuration;
  CMotionSpline mMoveOutPath;
  CMotionSpline mMoveOutTargetPath;
  CMotionSpline mMoveInPath;
  CMotionSpline mMoveInTargetPath;
  rstl::vector< SLinearScalingSegment > mMoveOutScaling;
  rstl::vector< SLinearScalingSegment > mMoveOutTargetScaling;
  rstl::vector< SLinearScalingSegment > mMoveInScaling;
  rstl::vector< SLinearScalingSegment > mMoveInTargetScaling;
  rstl::vector< TUniqueId > mConnectedPlayerActorIds;
  rstl::vector< TUniqueId > mPreventRenderIds;
  rstl::vector< TUniqueId > mCinematicActorIds;
  TUniqueId mStartedActorId;

  friend struct SAnimatedCameraMP1Layout;
};
CHECK_SIZEOF(CAnimatedCameraMP1, 0x780);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SAnimatedCameraMP1Layout {
  CHECK_OFFSETOF(CAnimatedCameraMP1, mPlayTransform, 0x2bc);
  CHECK_OFFSETOF(CAnimatedCameraMP1, mActivatedSlot, 0x308);
  CHECK_OFFSETOF(CAnimatedCameraMP1, mFrame, 0x344);
  CHECK_OFFSETOF(CAnimatedCameraMP1, mFirstTransform, 0x358);
  CHECK_OFFSETOF(CAnimatedCameraMP1, mSecondTarget, 0x3cc);
  CHECK_OFFSETOF(CAnimatedCameraMP1, mMoveOutPath, 0x3e0);
  CHECK_OFFSETOF(CAnimatedCameraMP1, mMoveInTargetPath, 0x638);
  CHECK_OFFSETOF(CAnimatedCameraMP1, mStartedActorId, 0x770);
};
#pragma clang diagnostic pop
