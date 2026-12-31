#pragma once

#include "Kyoto/Math/CAbsAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/Cameras/CCameraBehavior.hpp"
#include "MetroidPrime/Cameras/NCameraData.hpp"
#include "MetroidPrime/Cameras/NCameraInterpolation.hpp"
#include "MetroidPrime/Cameras/SCameraState.hpp"
#include "MetroidPrime/Player/EPlayerIndex.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCameraFlags.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CFinalInput;
class CPathControlGOC;
class ICameraTargetGOC;

// A camera of the engine's own: a state and the behaviors that change it every frame.
class CGameCamera : public CEntityGOC {
public:
  static CGameCamera* CastToPtr(CGameObjectComponent& component);
  static CGameCamera* CastToPtr(CGameObjectComponent* component);
  static const CGameCamera* CastToConstPtr(const CGameObjectComponent& component);
  static const CGameCamera* CastToConstPtr(const CGameObjectComponent* component);

  typedef rstl::vector< rstl::ncrc_ptr< CCameraBehavior > > TBehaviors;

  // What of the audio listener's object counts; the names are guesses.
  enum EAudioListenerMode : int {
    kALM_None,
    kALM_Transform,
    kALM_Position, // where its area's block of the level puts it, seen from the camera
  };

  CGameCamera(SGOComponentInfo& info, const SCameraState& state, const SLdrCameraFlags& flags,
              TUniqueId cameraHint, const TBehaviors& behaviors,
              const NCameraInterpolation::SInterpolationData& interpolateTo,
              const NCameraInterpolation::SInterpolationData& interpolateFrom,
              NPlayerState::EPlayerIndex player);
  ~CGameCamera() override;
  void* TypesMatch(int type) const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  virtual TUniqueId GetDestinationCameraId() const; // where an interpolation goes

  void ProcessInput(CStateManager& mgr, const CFinalInput& input);
  void Think(CStateManager& mgr, float dt);
  void UpdateCameraState(const SCameraState& state);
  void Reset(CStateManager& mgr);
  void ResetFrom(CStateManager& mgr, const CGameCamera& from);
  void Cleanup(CStateManager& mgr);
  void TeleportCamera(const CTransform4f& xf);
  void SetCameraPaths(const NCameraData::TCameraPaths& paths);
  TUniqueId GetCameraPathId(const CStateManager& mgr, NCameraData::ECameraPathType type) const;
  const CPathControlGOC* GetCameraPath(const CStateManager& mgr,
                                       NCameraData::ECameraPathType type) const;
  void SetCameraObjectIds(const NCameraData::TLinkedObjects& objects);
  TUniqueId GetCameraObjectId(NCameraData::ECameraLinkedObject object) const;
  TUniqueId GetWatchedObjectId() const;
  const ICameraTargetGOC* GetWatchedObject(const CStateManager& mgr) const;
  static const ICameraTargetGOC* GetWatchedObjectById(const CStateManager& mgr, TUniqueId id);
  bool IsWatchedObject(const CStateManager& mgr, TUniqueId id) const;
  void SetVerticalFOV(CAbsAngle fov);
  CAbsAngle GetVerticalFOV() const;
  float GetClipNear() const;
  float GetClipFar() const;
  CVector3f GetDesiredLookAtPosition() const;
  const ICameraTargetGOC* GetFirstPrimaryCameraTarget(const CStateManager& mgr) const;
  void GetPrimaryCameraTargets(const CStateManager& mgr,
                               rstl::vector< const ICameraTargetGOC* >& targets) const;
  void GetSecondaryCameraTargets(const CStateManager& mgr,
                                 rstl::vector< const ICameraTargetGOC* >& targets) const;
  const CCameraBehavior* GetCameraBehaviorByType(NCameraData::ECameraBehaviorType type) const;

  static CTransform4f ConvertFromWorldToHUDSpace(const CStateManager& mgr, const CTransform4f& xf);
  static rstl::optional_object< CVector3f >
  ClipWorldSpacePointToHUDSpacePlane(const CStateManager& mgr, const CVector3f& point,
                                     CTransform4f& xf);

  // The game inlines these; the names are guesses.
  inline const SPlacement& GetPlacement() const { return Placement(); }
  inline const SCameraState& GetState() const { return mState; }
  inline const SCameraState& GetPreviousState() const { return mPreviousState; }
  inline const SCameraState& GetInitialState() const { return mInitialState; }
  inline const SLdrCameraFlags& GetFlags() const { return mFlags; }
  inline TUniqueId GetCameraHintId() const { return mCameraHintId; }
  inline void Finish() { mShouldFinish = true; }
  inline void RequestReset() { mState.mNeedsReset = true; }
  inline NPlayerState::EPlayerIndex GetPlayerIndex() const { return mPlayer; }
  inline const TBehaviors& GetBehaviors() const { return mBehaviors; }
  inline TUniqueId GetAudioListenerId() const { return mAudioListenerId; }
  inline void SetAudioListener(TUniqueId id, EAudioListenerMode mode) {
    mAudioListenerId = id;
    mAudioListenerMode = mode;
  }
  inline EAudioListenerMode GetAudioListenerMode() const { return mAudioListenerMode; }
  inline const NCameraInterpolation::SInterpolationData& GetInterpolationTo() const {
    return mInterpolateTo;
  }
  inline const NCameraInterpolation::SInterpolationData& GetInterpolationFrom() const {
    return mInterpolateFrom;
  }

  static const float skParallelCosine;

protected:
  TUniqueId mCameraHintId;
  TUniqueId mAudioListenerId; // the ears are there, if it exists
  EAudioListenerMode mAudioListenerMode;
  TBehaviors mBehaviors;
  NPlayerState::EPlayerIndex mPlayer;
  SLdrCameraFlags mFlags;
  SCameraState mInitialState;
  SCameraState mPreviousState;
  SCameraState mState;
  bool mShouldFinish; // with the next frame
  NCameraData::TCameraPaths mPaths;
  NCameraData::TLinkedObjects mLinkedObjects;
  NCameraInterpolation::SInterpolationData mInterpolateTo;
  NCameraInterpolation::SInterpolationData mInterpolateFrom;

  friend struct SGameCameraLayout;
};
CHECK_SIZEOF(CGameCamera, 0x780);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SGameCameraLayout {
  CHECK_OFFSETOF(CGameCamera, mCameraHintId, 0x2dc);
  CHECK_OFFSETOF(CGameCamera, mBehaviors, 0x2e8);
  CHECK_OFFSETOF(CGameCamera, mFlags, 0x2fc);
  CHECK_OFFSETOF(CGameCamera, mInitialState, 0x300);
  CHECK_OFFSETOF(CGameCamera, mState, 0x3f8);
  CHECK_OFFSETOF(CGameCamera, mShouldFinish, 0x474);
  CHECK_OFFSETOF(CGameCamera, mPaths, 0x478);
  CHECK_OFFSETOF(CGameCamera, mLinkedObjects, 0x4a4);
  CHECK_OFFSETOF(CGameCamera, mInterpolateTo, 0x4b0);
  CHECK_OFFSETOF(CGameCamera, mInterpolateFrom, 0x610);
};
#pragma clang diagnostic pop
