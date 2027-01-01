#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CConvergence.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/Cameras/CCameraShakeDataMP1.hpp"
#include "MetroidPrime/ScriptTypes.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/list.hpp"
#include "rstl/pair.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CBallCameraMP1;
class CFinalInput;
class CFirstPersonCameraMP1;
class CGameCamera;
class CGameCameraMP1;
class CInterpolationCameraMP1;
class CScriptCameraHintMP1;
class CScriptWaterMP1;
class CStateManager;

// Which camera shows the game. The names are the GameCube game's where it has the field.
class CCameraManagerMP1 {
public:
  // How the GameCube game's horizontal angles become vertical ones: it divided some by its aspect ratio itself.
  // The names are guesses.
  enum EMP1FovType { kFT_Default, kFT_Converted };

  explicit CCameraManagerMP1(TUniqueId id);
  ~CCameraManagerMP1();

  static float GetDefaultThirdPersonVerticalFOV();
  static float GetDefaultFirstPersonVerticalFOV();
  static float GetDefaultFirstPersonNearClipDistance();
  static float GetDefaultFirstPersonFarClipDistance();
  static float GetDefaultAspectRatio();
  float GetDefaultNearClipDistance() const;
  float GetDefaultFarClipDistance() const;
  float GetDefaultVerticalFOVForCurrentCameraType() const;

  bool IsInFPCamera() const;
  bool IsInBallCamera() const;
  bool IsInCinematicCamera() const;
  rstl::single_ptr< ISlot > ConnectCinematicStartedCallback(TFunctorR< void, CStateManager& > callback);
  rstl::single_ptr< ISlot > ConnectCinematicEndedCallback(TFunctorR< void, CStateManager& > callback);
  bool IsInAnimatedCinematicCamera() const;
  bool IsInInterpolationCamera() const;
  inline void SetInterpolationCamera(CInterpolationCameraMP1* camera) { mInterpolationCamera = camera; }
  bool IsInDebugCamera() const;

  void CreateCameras(CStateManager& mgr);
  void InitializeFromLooseData(const char* name);
  CGameCamera* ConstructDefaultCamera(CStateManager& mgr);
  void SetCurrentCamera(TUniqueId id);
  void SetDefaultCamera(CStateManager& mgr);
  void UpdateCameras(float dt, CStateManager& mgr);
  void ResetCameras(CStateManager& mgr);
  void Render(const CStateManager& mgr) const;
  TUniqueId GetCurrentCameraId() const;
  TUniqueId GetCurrentCinematicCameraId() const;
  TUniqueId GetCurrentAnimatedOrCinematicCameraId() const;
  CGameCameraMP1& CurrentCamera(CStateManager& mgr) const;
  CGameCameraMP1& GetCurrentCamera(const CStateManager& mgr) const;
  CGameCameraMP1* GetCurrentCinematicCamera(const CStateManager& mgr) const;
  CGameCameraMP1* GetCurrentAnimatedOrCinematicCamera(const CStateManager& mgr) const;
  CTransform4f GetCurrentCameraTransform(const CStateManager& mgr) const;
  CVector3f GetGlobalCameraTranslation(const CStateManager& mgr) const;

  inline const CQuaternion& GetShakeRotation() const { return mShakeRotation; }
  inline const CVector3f& GetShakeOffset() const { return mShakeOffset; }

  void Update(float dt, CStateManager& mgr);
  void Input(const CFinalInput& input, CStateManager& mgr);
  void UpdateAudioListener(CStateManager& mgr);
  void UpdateScreenShake(float dt, CStateManager& mgr);
  void UpdateFilters(float dt, CStateManager& mgr);
  void UpdateCameraHints(CStateManager& mgr);

  bool GetInsideFluid(const CStateManager& mgr) const;
  void SetInsideFluid(CStateManager& mgr, bool inside, TUniqueId fluidId);
  float GetWaterFarDistance(const CStateManager& mgr, const CScriptWaterMP1& water) const;
  void SetWaterFogScale(float target, float speed);

  void AddCinemaCamera(TUniqueId id, CStateManager& mgr);
  void RemoveCinemaCamera(TUniqueId id, CStateManager& mgr);
  void AddAnimatedCamera(TUniqueId id, CStateManager& mgr);
  void RemoveAnimatedCamera(TUniqueId id, CStateManager& mgr);
  void StartCinematics(CStateManager& mgr);
  void StopCinematics(CStateManager& mgr);
  void CinematicCut(CStateManager& mgr);
  void CancelInterpolation(CStateManager& mgr, TUniqueId id);
  void StartInterpolation(const CTransform4f& xf, TUniqueId id, CVector3f x, bool b, float a,
                          float c, float d, CStateManager& mgr);

  CCameraShakeDataMP1* CameraShaker(int id);
  int AddCameraShaker(CStateManager& mgr, const CCameraShakeDataMP1& data, bool sfx, bool rumble);
  void RemoveCameraShaker(int id);
  void RemoveAllCameraShakers();

  void UseCameraHint(const CScriptCameraHintMP1* hint, CStateManager& mgr);
  void AddCameraHint(TUniqueId id, CStateManager& mgr);
  void DeleteCameraHint(TUniqueId id, CStateManager& mgr);
  void ReallyRemoveCameraHint(TUniqueId id, CStateManager& mgr);
  void NoCameraHintsLeft(CStateManager& mgr);
  void ResetCameraHint(CStateManager& mgr);
  const CScriptCameraHintMP1* GetCameraHint(const CStateManager& mgr) const;
  bool GetOverridingCameraHintActive(CStateManager& mgr) const;
  bool GetCameraHintActive(CStateManager& mgr) const;
  void SetPathCameraId(TUniqueId id, CStateManager& mgr);
  void SetSpindleCameraId(TUniqueId id, CStateManager& mgr);
  TUniqueId GetPathCameraId() const;
  TUniqueId GetSpindleCameraId() const;

  // How much of the first-person view's sway is left while the camera looks up or down.
  float GetFirstPersonPitchFactor() const;
  float GetCinematicFov() const;
  float ConvertMP1HorizontalFovToRS14VerticalFov(float fov, EMP1FovType type) const;
  void SetNearClipDistanceOverride(float distance);
  void SetFarClipDistanceOverride(float distance);
  void UpdateCinematicSignals(CStateManager& mgr);
  bool EnableCinematicMorphballShadow(const CStateManager& mgr) const;

  // The game inlines these.
  inline CFirstPersonCameraMP1* GetFirstPersonCamera() const { return mFirstPersonCamera; }
  inline void SetFirstPersonCamera(CFirstPersonCameraMP1* camera) { mFirstPersonCamera = camera; }
  inline CBallCameraMP1* GetBallCamera() const { return mBallCamera; }
  inline void SetBallCamera(CBallCameraMP1* camera) { mBallCamera = camera; } // the name is a guess
  inline void ClearFreeCamera() { x90_ = nullptr; } // guess
  inline uint GetUpdateCount() const { return mUpdateCount; }
  inline float GetCurrentCameraFov() const { return mCurrentCameraFov; }
  inline void SetCurrentCameraId(TUniqueId id) { mCurrentCamera = id; }

private:
  static float sFirstPersonFOV;
  static float sNearPlane;
  static float sFarPlane;
  static float sAspectRatio;

  // The last of the animated cameras goes before the last of the cutscenes' own.
  inline const TUniqueId& CurrentCameraId() const {
    return !mAnimatedCameras.empty()    ? mAnimatedCameras.back()
           : !mCinematicCameras.empty() ? mCinematicCameras.back()
                                        : mCurrentCamera;
  }

  TUniqueId mCurrentCamera;
  rstl::vector< TUniqueId > mCinematicCameras;
  rstl::vector< TUniqueId > mAnimatedCameras;
  rstl::list< CCameraShakeDataMP1 > mShakers;
  int mLastShakerId;
  CVector3f mPointShakeOffset;       // guesses, down to the frame: the shakes that wander
  CVector3f mDirectionalShakeOffset; // and those that swing along one direction
  CVector3f mShakeOffset;
  int mShakeFrame;
  TUniqueId mFluidId;
  CFirstPersonCameraMP1* mFirstPersonCamera;
  CBallCameraMP1* mBallCamera;
  void* x90_;
  CInterpolationCameraMP1* mInterpolationCamera;
  float mFogDensityFactor;
  float mFogDensitySpeed;
  float mFogDensityFactorTarget;
  bool mPendingRumble : 1;
  bool mRumbling : 1;
  bool mInWater : 1;
  TUniqueId mSpindleCameraId;
  TUniqueId mPathCameraId;
  TUniqueId mCameraHintId;
  int mHintPriority;
  rstl::reserved_vector< rstl::pair< int, TUniqueId >, 64 > mCameraHints;
  rstl::reserved_vector< TUniqueId, 64 > mInactiveCameraHints;
  rstl::reserved_vector< TUniqueId, 64 > mActiveCameraHints;
  bool x4cc_24_ : 1;
  bool x4cc_25_ : 1;
  float mCinematicFov;
  float mCurrentCameraFov;
  float mNearClipDistanceOverride;
  float mFarClipDistanceOverride;
  CSpringConvergence mShakePitch; // in degrees; guesses, like the next two
  CSpringConvergence mShakeYaw;
  CQuaternion mShakeRotation;
  TSignalR< void, CStateManager& > mCinematicStarted;
  TSignalR< void, CStateManager& > mCinematicEnded;
  bool mWasInCinematic; // guess
  uint mUpdateCount; // guess

  friend struct SCameraManagerMP1Layout;
};
CHECK_SIZEOF(CCameraManagerMP1, 0x5a8);

struct SCameraManagerMP1Layout {
  CHECK_OFFSETOF(CCameraManagerMP1, mPointShakeOffset, 0x54);
  CHECK_OFFSETOF(CCameraManagerMP1, mFirstPersonCamera, 0x80);
  CHECK_OFFSETOF(CCameraManagerMP1, mSpindleCameraId, 0xb0);
  CHECK_OFFSETOF(CCameraManagerMP1, mInactiveCameraHints, 0x2c4);
  CHECK_OFFSETOF(CCameraManagerMP1, mShakeYaw, 0x510);
  CHECK_OFFSETOF(CCameraManagerMP1, mCinematicEnded, 0x578);
  CHECK_OFFSETOF(CCameraManagerMP1, mUpdateCount, 0x5a4);
};
