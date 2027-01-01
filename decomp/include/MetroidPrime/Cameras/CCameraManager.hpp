#pragma once

#include "MetroidPrime/Player/EPlayerIndex.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/Cameras/NCameraData.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/functional.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CCameraAdditiveFOVGOC;
class CCameraHintManager;
class CCameraPointOfInterestGOC;
class CCameraPredictivePitchHintGOC;
class CCameraPredictiveYawHintGOC;
class CCameraShakerData;
class CCameraShakerManager;
class CCameraSystemHintManager;
class CCinematicCamera;
class CFinalInput;
class CGameCamera;
class CGameCameraSystem;
class CGameInstanceState;
class CInterpolationCamera;
class CStateManager;
class IAudioListenerUpdate;
class ICameraWaterState;
class IHUDCameraShakerManager;
class IHUDCameraShakerUser;
struct SCameraState;

namespace NCameraInterpolation {
struct SInterpolationData;
} // namespace NCameraInterpolation

// Which camera the game is seen through, and all that is asked of the cameras.
class CCameraManager {
public:
  enum EAllowInterpolation { // names are guesses
    kAI_No,
    kAI_Yes,
  };

  // Those that hold as long as the player is in a trigger; the last one counts.
  struct SScriptHint {
    TUniqueId mId;
    float mPriority;
  };

  CCameraManager();
  ~CCameraManager();

  void CreateCameras(CStateManager& mgr);
  void SetDefaultCamera(CStateManager& mgr, CGameCamera* camera);
  void SetDefaultCameraSystem(CStateManager& mgr, CGameCameraSystem* system);
  void UpdateGameInstanceState(CStateManager& mgr, CGameInstanceState& state);
  void InitializeState(CStateManager& mgr);
  void SetupForInitialFrame(CStateManager& mgr);
  void ResetForRespawn(CStateManager& mgr);
  void Update(CStateManager& mgr, float dt);
  void UpdateCinematicCameraRequest(CStateManager& mgr);
  void ProcessInput(CStateManager& mgr, const CFinalInput& input);
  void ProcessInputForCamera(CStateManager& mgr, const CFinalInput& input, CGameCamera& camera);
  bool AllowPause() const;

  // Which one it is.
  CGameCamera* CurrentCamera(CStateManager& mgr) const;
  const CGameCamera* GetCurrentCamera(const CStateManager& mgr) const;
  CGameCamera* CurrentCameraEvenDebug(const CStateManager& mgr) const;
  const CGameCamera* GetCurrentCameraEvenDebug(const CStateManager& mgr) const;
  const CGameCamera* GetCurrentNonCinematicCamera(const CStateManager& mgr) const;
  TUniqueId GetCurrentCameraId() const;
  inline bool IsSkippingCinematic() const { return mSkippedCinematicId != kInvalidUniqueId; } // the name is a guess
  CGameCamera& GameCamera(CStateManager& mgr);
  // No caller looks out for a missing one, unlike the current one's: so by reference, though that
  // is a guess.
  const CGameCamera& GetGameCamera(const CStateManager& mgr) const;
  TUniqueId GetGameCameraId() const;
  TUniqueId GetGameCameraCreatorId(const CStateManager& mgr) const;
  TUniqueId GetDefaultCameraId() const;
  bool IsInDefaultCamera() const;
  void StartGameCamera(TUniqueId id, CStateManager& mgr);
  void NotifyCurrentHintInvalidated();
  void ResetCurrentCameraAndInterpolate(CStateManager& mgr, rstl::optional_object< TUniqueId > hint);

  CGameCameraSystem* GameCameraSystem(CStateManager& mgr);
  const CGameCameraSystem* GetGameCameraSystem(const CStateManager& mgr) const;
  TUniqueId GetGameCameraSystemId() const;
  TUniqueId GetGameCameraSystemCreatorId(const CStateManager& mgr) const;
  TUniqueId GetDefaultCameraSystemId() const;
  bool IsInDefaultCameraSystem() const;
  void StartGameCameraSystem(TUniqueId id, CStateManager& mgr);
  void NotifyCurrentSystemHintInvalidated();

  bool IsInCinematicCamera() const;
  TUniqueId GetCinematicCameraId() const;
  void RequestCinematicCamera(const CStateManager& mgr, TUniqueId id);
  void CancelCinematicCamera(TUniqueId id);
  void SetScriptCinematicCameraId(CStateManager& mgr, TUniqueId id);

  bool IsInInterpolationCamera() const;
  // The game inlines this; the name is a guess.
  inline bool IsInterpolationCamera(const CGameCamera& camera) const {
    return reinterpret_cast< const CGameCamera* >(mInterpolationCamera) == &camera;
  }
  void CancelInterpolation(CStateManager& mgr);
  void RemoveInterpolationCamera(CStateManager& mgr);
  void StartTeleportFilterEffect();

  void SetCameraPaths(TUniqueId source, const NCameraData::TCameraPaths& paths);
  void ClearCameraPaths();
  TUniqueId GetCameraPathSourceId() const;
  TUniqueId GetCameraPathId(NCameraData::ECameraPathType type) const;

  void AddCameraTarget(TUniqueId id);
  void RemoveCameraTarget(TUniqueId id);
  bool IsActiveCameraTarget(TUniqueId id);
  const rstl::vector< TUniqueId >& GetCameraTargetList() const;

  void SetAudioListener(TUniqueId id, const CStateManager& mgr);
  void ClearAudioListener(TUniqueId id);
  void SetAudioListenerUpdate(rstl::single_ptr< IAudioListenerUpdate > update);
  const CTransform4f& GetAudioListenerTransform() const;
  void UpdateCameraPositionForAcousticBoundsFade(CStateManager& mgr);

  void SetCameraWaterStateObject(rstl::single_ptr< ICameraWaterState > state);
  rstl::single_ptr< ISlot > ConnectInsideFluidStateChangedCallback(
      const TFunctorR< void, CStateManager&, const bool >& callback);
  bool IsInsideFluid() const;
  void IncrementInsideFluidCount();
  void DecrementInsideFluidCount();
  void UpdateCameraFluidState(CStateManager& mgr);

  void AddScreenShake(CStateManager& mgr, const CVector3f& position, NCameraData::EScreenShakeDirection direction,
                      float amplitude, float duration);
  void AddScreenShake(CStateManager& mgr, const CVector3f& position, const CVector3f& amplitude);
  int AddCameraShaker(CStateManager& mgr, const CCameraShakerData& data, uint accumulator);
  void RemoveCameraShaker(int id);
  void EnableCameraShakes(bool enable);
  void StopCurrentCameraShakes();
  CVector3f GetShakeCurrentAccumulatorTranslation() const;
  CVector2f GetShakeCurrentAccumulatorRotation() const;
  IHUDCameraShakerUser& HUDCameraShakerUser();
  const IHUDCameraShakerUser& GetHUDCameraShakerUser() const;
  void SetHUDCameraShakerManager(rstl::single_ptr< IHUDCameraShakerManager > manager);

  void AddAdditiveFOV(const CCameraAdditiveFOVGOC& fov);
  const CRelAngle& GetAdditiveFOV() const;
  void AddPredictivePitchHint(const CCameraPredictivePitchHintGOC& hint);
  void RemovePredictivePitchHint(const CCameraPredictivePitchHintGOC& hint);
  const CCameraPredictivePitchHintGOC* GetPredictivePitchHint(const CStateManager& mgr) const;
  void AddPredictiveYawHint(const CCameraPredictiveYawHintGOC& hint);
  void RemovePredictiveYawHint(const CCameraPredictiveYawHintGOC& hint);
  const CCameraPredictiveYawHintGOC* GetPredictiveYawHint(const CStateManager& mgr) const;
  void AddPointOfInterest(const CCameraPointOfInterestGOC& point);
  void RemovePointOfInterest(const CCameraPointOfInterestGOC& point);
  const CCameraPointOfInterestGOC* GetPointOfInterest(const CStateManager& mgr) const;

  // The game inlines these; the names are guesses.
  inline const CVector3f& GetCameraDelta() const { return mCameraDelta; }
  inline CCameraHintManager& HintManager() const { return *mHintManager; }
  inline CCameraSystemHintManager& SystemHintManager() const { return *mSystemHintManager; }
  inline NPlayerState::EPlayerIndex GetPlayerIndex() const { return mPlayerIndex; }
  inline const CCinematicCamera* GetCinematicCamera() const { return mCinematicCamera; }
  inline TUniqueId GetAudioListenerId() const { return mAudioListenerId; }
  inline CCameraShakerManager& ShakerManager() const { return *mShakerManager; }

private:
  void ResetCameraTargets(CStateManager& mgr);
  void UpdateCameraTargets(CStateManager& mgr, float dt);
  void UpdateCameras(float dt, CStateManager& mgr);
  void UpdateCameraSystem(CStateManager& mgr, float dt, CGameCameraSystem& system);
  void UpdateCamera(CStateManager& mgr, float dt, CGameCamera& camera);
  void EndInterpolation(CStateManager& mgr);
  void UpdateAudioListener(float dt, CStateManager& mgr);
  void UpdateAdditiveFOV(CStateManager& mgr, float dt);
  void UpdateFilters(float dt, CStateManager& mgr);
  void UpdateCameraDelta(const CStateManager& mgr, const CVector3f& previous);
  void CheckForCinematicSkip(CStateManager& mgr, const CFinalInput& input);
  void UpdateCinematicSkip(CStateManager& mgr, float dt);
  void StartCinematicCamera(TUniqueId id, CStateManager& mgr);
  void SendCameraNotificationStates(CStateManager& mgr, TUniqueId from, TUniqueId to);
  void StopCinematicCamera(CStateManager& mgr, EAllowInterpolation interpolate);
  void SetupCinematicCamera(const CCinematicCamera& camera, CStateManager& mgr);
  void HandleInterpolationToNewCamera(CStateManager& mgr, const CGameCamera& from, CGameCamera& to,
                                      rstl::optional_object< TUniqueId > hint);
  void StartInterpolation(CStateManager& mgr, const CGameCamera& from, const SCameraState& state,
                          const CGameCamera& to, const NCameraInterpolation::SInterpolationData& data);

  // The names of the fields are guesses.
  rstl::single_ptr< ISlot > mInstanceStateSlot;
  TUniqueId mGameCameraId;
  TUniqueId mGameCameraSystemId;
  rstl::vector< TUniqueId > mCameraTargets;
  NCameraData::TCameraPaths mCameraPaths;
  TUniqueId mCameraPathSourceId;
  int x50_; // nothing sets it
  TUniqueId mRequestedCinematicId;
  TUniqueId mScriptCinematicId;
  TUniqueId mSkippedCinematicId;
  rstl::single_ptr< ISlot > mCinematicSkipSlot;
  float mCinematicTime;
  float mSkippableTime;
  float mCinematicSkipConfirmTime; // what is left of it
  bool mCinematicSkipped;
  CVector3f mCameraDelta;
  rstl::vector< TUniqueId > mAdditiveFOVs;
  rstl::vector< SScriptHint > mPredictivePitchHints;
  rstl::vector< SScriptHint > mPredictiveYawHints;
  rstl::vector< SScriptHint > mPointsOfInterest;
  CRelAngle mAdditiveFOV;
  CGameCamera* mDefaultCamera;
  CGameCameraSystem* mDefaultCameraSystem;
  CInterpolationCamera* mInterpolationCamera;
  CCinematicCamera* mCinematicCamera;
  rstl::single_ptr< CCameraHintManager > mHintManager;
  rstl::single_ptr< CCameraSystemHintManager > mSystemHintManager;
  rstl::single_ptr< CCameraShakerManager > mShakerManager;
  rstl::single_ptr< IAudioListenerUpdate > mAudioListenerUpdate;
  rstl::single_ptr< ICameraWaterState > mWaterState;
  float mTeleportFilterAlpha;
  TUniqueId mAudioListenerId;
  NPlayerState::EPlayerIndex mPlayerIndex;
  rstl::single_ptr< IHUDCameraShakerManager > mHUDCameraShakerManager;

  friend struct SCameraManagerLayout;
};
CHECK_SIZEOF(CCameraManager, 0x130);

struct SCameraManagerLayout {
  CHECK_OFFSETOF(CCameraManager, mCameraTargets, 0x10);
  CHECK_OFFSETOF(CCameraManager, mCameraPathSourceId, 0x4c);
  CHECK_OFFSETOF(CCameraManager, mCinematicSkipSlot, 0x60);
  CHECK_OFFSETOF(CCameraManager, mCameraDelta, 0x78);
  CHECK_OFFSETOF(CCameraManager, mAdditiveFOVs, 0x88);
  CHECK_OFFSETOF(CCameraManager, mAdditiveFOV, 0xc8);
  CHECK_OFFSETOF(CCameraManager, mInterpolationCamera, 0xe0);
  CHECK_OFFSETOF(CCameraManager, mAudioListenerUpdate, 0x108);
  CHECK_OFFSETOF(CCameraManager, mAudioListenerId, 0x11c);
  CHECK_OFFSETOF(CCameraManager, mHUDCameraShakerManager, 0x128);
};
