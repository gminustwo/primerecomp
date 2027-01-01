#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CLooseDataObject.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CResourceFactory.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Input/CFinalInput.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/NCompileTimeCRC32.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CExplosionMP1.hpp"
#include "MetroidPrime/CFluidPlaneMP1.hpp"
#include "MetroidPrime/CRumbleManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/Behaviors/CMP1CameraBehavior.hpp"
#include "MetroidPrime/Cameras/CAnimatedCameraMP1.hpp"
#include "MetroidPrime/Cameras/CBallCameraMP1.hpp"
#include "MetroidPrime/Cameras/CCameraFilterMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Cameras/CCinematicCameraMP1.hpp"
#include "MetroidPrime/Cameras/CFirstPersonCameraMP1.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Cameras/CInterpolationCameraMP1.hpp"
#include "MetroidPrime/Cameras/CPathCameraMP1.hpp"
#include "MetroidPrime/Cameras/CSpindleCameraMP1.hpp"
#include "MetroidPrime/Cameras/NCameraData.hpp"
#include "MetroidPrime/Components/CBallCameraMP1GOC.hpp"
#include "MetroidPrime/Components/CFirstPersonCameraMP1GOC.hpp"
#include "MetroidPrime/Components/CInterpolationCameraMP1GOC.hpp"
#include "MetroidPrime/ScriptObjects/CEnergyBallMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/NBlendUtils.hpp"
#include "MetroidPrime/NGameArea.hpp"
#include "MetroidPrime/NMP1AudioSounds.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/Player/CPlayerGunMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/ScriptLoader/CScriptLoadContext.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLooseData_CameraOverrides_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMP1CameraBehaviorData.hpp"
#include "MetroidPrime/ScriptObjects/CScriptCameraHintMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaterMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/TMP1ObjectIterator.hpp"
#include "MetroidPrime/Tweaks/CTweakGameMP1.hpp"
#include "MetroidPrime/Weapons/CWeaponMP1.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/functional.hpp"

float CCameraManagerMP1::sFirstPersonFOV = 55.f;
float CCameraManagerMP1::sNearPlane = 0.2f;
float CCameraManagerMP1::sFarPlane = 750.f;
float CCameraManagerMP1::sAspectRatio = 1.42f;

static const float skThirdPersonFOV = 60.f;
static const float skLookAtEpsilon = 1.9073486e-06f;

static inline float Limit(float value, float limit) { return CMath::Clamp(-limit, value, limit); }

typedef rstl::pair< int, TUniqueId > THint;

CCameraManagerMP1::CCameraManagerMP1(TUniqueId id)
: mCurrentCamera(id)
, mLastShakerId(0)
, mPointShakeOffset(CVector3f::skZeroVector)
, mDirectionalShakeOffset(CVector3f::skZeroVector)
, mShakeOffset(CVector3f::skZeroVector)
, mShakeFrame(0)
, mFluidId(kInvalidUniqueId)
, mFirstPersonCamera(nullptr)
, mBallCamera(nullptr)
, x90_(nullptr)
, mInterpolationCamera(nullptr)
, mFogDensityFactor(1.f)
, mFogDensitySpeed(0.f)
, mFogDensityFactorTarget(1.f)
, mPendingRumble(false)
, mRumbling(false)
, mInWater(false)
, mSpindleCameraId(kInvalidUniqueId)
, mPathCameraId(kInvalidUniqueId)
, mCameraHintId(kInvalidUniqueId)
, mHintPriority(1000)
, x4cc_24_(false)
, x4cc_25_(false)
, mCinematicFov(skThirdPersonFOV)
, mCurrentCameraFov(skThirdPersonFOV)
, mNearClipDistanceOverride(0.f)
, mFarClipDistanceOverride(0.f)
, mShakePitch(0.f, 0.f, 100.f, 20.f, 1.f, 7.f, CSpringConvergence::kWP_No)
, mShakeYaw(0.f, 0.f, 100.f, 20.f, 1.f, 15.f, CSpringConvergence::kWP_No)
, mShakeRotation(CQuaternion::sNoRotation)
, mWasInCinematic(false)
, mUpdateCount(0) {}

CCameraManagerMP1::~CCameraManagerMP1() {}

float CCameraManagerMP1::GetDefaultThirdPersonVerticalFOV() { return skThirdPersonFOV; }

float CCameraManagerMP1::GetDefaultFirstPersonVerticalFOV() { return sFirstPersonFOV; }

float CCameraManagerMP1::GetDefaultNearClipDistance() const {
  return mNearClipDistanceOverride > 0.f ? mNearClipDistanceOverride : 0.2f;
}

float CCameraManagerMP1::GetDefaultFarClipDistance() const {
  return mFarClipDistanceOverride > 0.f ? mFarClipDistanceOverride : 750.f;
}

float CCameraManagerMP1::GetDefaultFirstPersonNearClipDistance() { return sNearPlane; }

float CCameraManagerMP1::GetDefaultFirstPersonFarClipDistance() { return sFarPlane; }

float CCameraManagerMP1::GetDefaultAspectRatio() { return sAspectRatio; }

float CCameraManagerMP1::GetDefaultVerticalFOVForCurrentCameraType() const {
  return IsInFPCamera() && !IsInCinematicCamera() ? GetDefaultFirstPersonVerticalFOV()
                                                  : GetDefaultThirdPersonVerticalFOV();
}

bool CCameraManagerMP1::IsInFPCamera() const { return mCurrentCamera == mFirstPersonCamera->GetUniqueId(); }

bool CCameraManagerMP1::IsInCinematicCamera() const {
  return !mCinematicCameras.empty() || !mAnimatedCameras.empty();
}

void CCameraManagerMP1::CreateCameras(CStateManager& mgr) {
  CPlayerMP1* const player = GameLogicMP1(mgr).GetPlayer();
  if (gpTweakGame != nullptr) {
    sFirstPersonFOV = gpTweakGame->GetFirstPersonFOV();
  }
  InitializeFromLooseData("CameraOverrides");
  sAspectRatio = mgr.DisplayManager()->GetAspectRatio();
  CTransform4f xf = CTransform4f::skIdentity;
  xf.SetTranslation(player->GetEyePosition());
  CFirstPersonCameraMP1GOC::CreateGlobalFirstPersonCameraGameObject(mgr, xf);
  player->SetCameraState(CPlayerMP1::kCS_FirstPerson, mgr);
  if (mFirstPersonCamera != nullptr) {
    mCurrentCamera = mFirstPersonCamera->GetUniqueId();
  }
  CBallCameraMP1GOC::CreateGlobalBallCameraGameObject(mgr, xf);
  CInterpolationCameraMP1GOC::CreateGlobalInterpolationCameraGameObject(mgr, xf);
  mInterpolationCamera->SetActive(false);
  mgr.DisplayManager()->CameraManager()->SetDefaultCamera(mgr, ConstructDefaultCamera(mgr));
}

static inline rstl::optional_object< TToken< CLooseDataObject > > GetFile(const CObjectTag& tag, IObjectStore& store) {
  if (tag.GetId() == gkInvalidAssetId) {
    return rstl::optional_object< TToken< CLooseDataObject > >();
  }
  return TToken< CLooseDataObject >(store.GetObj(tag));
}

void CCameraManagerMP1::InitializeFromLooseData(const char* name) {
  if (gpResourceFactoryImpl == nullptr) {
    return;
  }
  const CObjectTag* const tag = gpResourceFactoryImpl->GetResourceIdByName(name);
  if (tag == nullptr) {
    return;
  }
  // Aligned as in the game's stack frame.
  alignas(8) rstl::optional_object< TToken< CLooseDataObject > > file = GetFile(*tag, *gpResourceStore);
  if (!file.valid()) {
    return;
  }
  file->Lock();
  const rstl::auto_ptr< CInputStream > in = file->GetT()->GetInputStream();
  SLdrLooseData_CameraOverrides_MP1Typedef data;
  CScriptLoadContext context(nullptr, nullptr);
  SLdrLooseData_CameraOverrides_MP1Typedef::Load(data, *in, context);
  sNearPlane = data.x0_ >= 0.f ? data.x0_ : sNearPlane;
  sFarPlane = data.x4_ >= 0.f ? data.x4_ : sFarPlane;
}

void CCameraManagerMP1::SetCurrentCamera(TUniqueId id) { mCurrentCamera = id; }

void CCameraManagerMP1::SetDefaultCamera(CStateManager& mgr) {
  mgr.DisplayManager()->CameraManager()->SetDefaultCamera(mgr, ConstructDefaultCamera(mgr));
}

void CCameraManagerMP1::UpdateCameras(float dt, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  bool ballWasCurrent = true;
  for (TMP1ObjectIterator< TGameCameraMP1List > it(logic.GameObjectSmallList(kGOL_GameCamera));
       IMP1EntityBaseGOC* const object = it.Next();) {
    CGameCameraMP1* const camera = TCastToPtr< CGameCameraMP1 >(*object->EntityMP1());
    if (camera == nullptr) {
      continue;
    }
    if (mBallCamera != nullptr && camera->GetUniqueId() == mBallCamera->GetUniqueId() &&
        mBallCamera->ShouldShortCircuitThink(mgr)) {
      ballWasCurrent &= mBallCamera->GetUniqueId() == CurrentCameraId();
    }
    camera->Think(dt, mgr);
    camera->UpdateFOV(dt);
    if (camera->GetUniqueId() == mCurrentCamera) {
      mCurrentCameraFov = camera->GetFov();
    }
  }

  // The ball camera did nothing yet, but the others have made it the current one.
  if (!ballWasCurrent && mBallCamera != nullptr && mBallCamera->ShouldShortCircuitThink(mgr) &&
      mBallCamera->GetUniqueId() == CurrentCameraId()) {
    if (mPathCameraId != kInvalidUniqueId) {
      if (CPathCameraMP1* const path = TCastToPtr< CPathCameraMP1 >(logic.ObjectById(mPathCameraId))) {
        mBallCamera->UpdateLookAtPosition(dt, mgr);
        path->Think(dt, mgr);
      }
    }
    mBallCamera->Think(dt, mgr);
  }

  if (IsInCinematicCamera()) {
    bool found = false;
    if (!mAnimatedCameras.empty()) {
      if (const CGameCameraMP1* camera =
              TCastToConstPtr< CGameCameraMP1 >(logic.GetObjectById(mAnimatedCameras.back()))) {
        mCinematicFov = camera->GetFov();
        found = true;
      }
    }
    if (!mCinematicCameras.empty()) {
      const CGameCameraMP1* camera =
          TCastToConstPtr< CGameCameraMP1 >(logic.GetObjectById(mCinematicCameras.back()));
      if (!found && camera != nullptr) {
        mCinematicFov = camera->GetFov();
      }
    }
  }
}

TUniqueId CCameraManagerMP1::GetCurrentCameraId() const { return CurrentCameraId(); }

void CCameraManagerMP1::ResetCameras(CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CTransform4f xf = logic.GetPlayer()->CreateTransformFromMovementDirection();
  xf.SetTranslation(logic.GetPlayer()->GetEyePosition());
  for (TMP1ObjectIterator< TGameCameraMP1List > it(logic.GameObjectSmallList(kGOL_GameCamera));
       IMP1EntityBaseGOC* const object = it.Next();) {
    if (CGameCameraMP1* const camera = TCastToPtr< CGameCameraMP1 >(*object->EntityMP1())) {
      camera->Reset(xf, mgr);
    }
  }
}

void CCameraManagerMP1::Render(const CStateManager& mgr) const {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  for (TMP1ObjectIterator< TGameCameraMP1List > it(logic.GetGameObjectSmallList(kGOL_GameCamera));
       const IMP1EntityBaseGOC* const object = it.Next();) {
    TCastToConstPtr< CGameCameraMP1 >(*object->GetEntityMP1())->Render(mgr);
  }
}

TUniqueId CCameraManagerMP1::GetCurrentCinematicCameraId() const {
  return mCinematicCameras.empty() ? kInvalidUniqueId : mCinematicCameras.back();
}

CGameCameraMP1& CCameraManagerMP1::CurrentCamera(CStateManager& mgr) const {
  return *static_cast< CGameCameraMP1* >(GameLogicMP1(mgr).ObjectById(CurrentCameraId()));
}

CGameCameraMP1& CCameraManagerMP1::GetCurrentCamera(const CStateManager& mgr) const {
  return *const_cast< CGameCameraMP1* >(
      TCastToConstPtr< CGameCameraMP1 >(GameLogicMP1(mgr).GetObjectById(CurrentCameraId())));
}

CGameCameraMP1* CCameraManagerMP1::GetCurrentCinematicCamera(const CStateManager& mgr) const {
  return const_cast< CGameCameraMP1* >(
      TCastToConstPtr< CGameCameraMP1 >(GameLogicMP1(mgr).GetObjectById(GetCurrentCinematicCameraId())));
}

void CCameraManagerMP1::UpdateAudioListener(CStateManager& mgr) {}

void CCameraManagerMP1::UpdateScreenShake(float dt, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  mPointShakeOffset = CVector3f::skZeroVector;
  mDirectionalShakeOffset = CVector3f::skZeroVector;
  bool directional = false;
  float strength = 0.f;
  for (rstl::list< CCameraShakeDataMP1 >::iterator it = mShakers.begin(); it != mShakers.end();) {
    const rstl::list< CCameraShakeDataMP1 >::iterator current = it;
    ++it;
    current->Update(dt, mgr);
    if (current->Finished()) {
      mShakers.erase(current);
    } else if (!current->HasOverride()) {
      const CVector3f point = current->GeneratePoint();
      mPointShakeOffset += point;
      strength = CMath::FastMax(point.Magnitude(), strength);
    } else {
      if (current->IsSingleDirection()) {
        const CVector3f point = current->GeneratePoint();
        mDirectionalShakeOffset += point;
        strength = CMath::FastMax(point.Magnitude(), strength);
      } else {
        const CVector3f away =
            (logic.GetPlayer()->GetTranslation() - current->GetSfxPos()).AsNormalizedOrZero();
        const float magnitude = current->GetAttenuatedMagnitude();
        const CVector3f offset = away * magnitude;
        strength = CMath::FastMax(magnitude, strength);
        const CGameCameraMP1& camera = GetCurrentCamera(mgr);
        mDirectionalShakeOffset +=
            camera.GetTransform().GetInverse() * (offset + camera.GetTranslation());
      }
      directional = true;
    }
  }

  static const CDataEnumValue skShakeRumble(
      NCOMPILE_TIME_CRC32::crc32guid("fba10e7e-8d3b-4dd4-8bfb-2e95d788188d"));
  if (!mShakers.empty()) {
    if (mPendingRumble && !mRumbling) {
      mgr.RumbleManagers()->QueueRumbleEvent(mgr, CRumbleManager::kRET_Default, skShakeRumble, 1.f);
      mRumbling = true;
    }
    if (mRumbling) {
      mgr.RumbleManagers()->QueueRumbleEvent(mgr, CRumbleManager::kRET_Changed, skShakeRumble, strength);
    }
  } else if (mRumbling) {
    mPendingRumble = false;
    mRumbling = false;
    mgr.RumbleManagers()->QueueRumbleEvent(mgr, CRumbleManager::kRET_Stopped, skShakeRumble, 1.f);
  }

  mShakeFrame = directional ? (mShakeFrame + 1) % 6 : 0;
  const float swing = __builtin_fabsf(CMath::FastSinR(float(mShakeFrame) * 3.1415927f / 6.f));
  mShakeOffset = mDirectionalShakeOffset * swing + mPointShakeOffset;
  mShakePitch.Update(dt);
  mShakeYaw.Update(dt);
  mShakeRotation =
      CQuaternion::Multiply(CQuaternion::PitchRotation(CRelAngle::FromDegrees(-mShakePitch.CConvergence::GetValue())),
                            CQuaternion::YawRotation(CRelAngle::FromDegrees(mShakeYaw.CConvergence::GetValue())));
}

void CCameraManagerMP1::UpdateFilters(float dt, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (mFogDensitySpeed != 0.f) {
    mFogDensityFactor += mFogDensitySpeed * dt;
    if (mFogDensitySpeed > 0.f ? mFogDensityFactor > mFogDensityFactorTarget
                               : mFogDensityFactor < mFogDensityFactorTarget) {
      mFogDensityFactor = mFogDensityFactorTarget;
      mFogDensitySpeed = 0.f;
    }
  }

  NCameraFilterMP1::CCameraFilterPass& pass =
      logic.CameraFilterPass(CStateManagerGameLogicMP1::kCFS_Four);
  if (GetInsideFluid(mgr)) {
    if (const CScriptWaterMP1* water = TCastToConstPtr< CScriptWaterMP1 >(logic.GetObjectById(mFluidId))) {
      const CPlayerStateMP1::EPlayerVisorMP1 visor = logic.GetPlayerState()->GetActiveVisor(mgr);
      if (visor == CPlayerStateMP1::kPV_Thermal || visor == CPlayerStateMP1::kPV_XRay || !gpTweakGame->Get_x84()) {
        pass.DisableFilter(0.f);
      } else {
        pass.SetFilter(NCameraFilterMP1::CCameraFilterPass::kFT_Multiply,
                       NCameraFilterMP1::CCameraFilterPass::kFS_Fullscreen, 0.f, water->GetInsideFogColor(),
                       rstl::optional_object< CToken >(),
                       rstl::optional_object< NCameraFilterMP1::SRadialGradientColorData >());
      }
    }
    mInWater = true;
  } else if (mInWater) {
    pass.DisableFilter(0.f);
    mInWater = false;
  }
}

bool CCameraManagerMP1::GetInsideFluid(const CStateManager& mgr) const {
  return mgr.DisplayManager()->GetCameraManager()->IsInsideFluid();
}

float CCameraManagerMP1::GetWaterFarDistance(const CStateManager& mgr, const CScriptWaterMP1& water) const {
  const float density = 1.f - water.FluidPlane().GetAlpha();
  float distance;
  if (GameLogicMP1(mgr).GetPlayerState()->HasPowerUp(CPlayerStateMP1::kIT_GravitySuit)) {
    distance = gpTweakGame->GetGravityWaterFogDistanceBase() +
               density * gpTweakGame->GetGravityWaterFogDistanceRange();
  } else {
    distance = gpTweakGame->GetWaterFogDistanceBase() + density * gpTweakGame->GetWaterFogDistanceRange();
  }
  return distance * mFogDensityFactor;
}

void CCameraManagerMP1::SetWaterFogScale(float target, float speed) {
  mFogDensityFactorTarget = target;
  mFogDensitySpeed = mFogDensityFactor > target ? -speed : speed;
}

void CCameraManagerMP1::Update(float dt, CStateManager& mgr) {
  if (!(__builtin_fabsf(dt) < 0.00001f)) {
    ++mUpdateCount;
  }
  UpdateCameraHints(mgr);
  UpdateCameras(dt, mgr);
  UpdateAudioListener(mgr);
  UpdateScreenShake(dt, mgr);
  UpdateFilters(dt, mgr);
}

static inline CVector3f NormalizedOr(CVector3f v, const CActorMP1& instead) {
  if (v.IsNormalizable()) {
    v.Normalize();
  } else {
    v = instead.GetTransform().GetColumn(2);
  }
  return v;
}

void CCameraManagerMP1::UpdateCameraHints(CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  bool invalidRemoved = false;
  for (THint* it = mCameraHints.begin(); it != mCameraHints.end();) {
    if (TCastToPtr< CScriptCameraHintMP1 >(logic.ObjectById(it->second)) == nullptr) {
      it = mCameraHints.erase(it, it + 1);
      invalidRemoved = true;
    } else {
      ++it;
    }
  }

  bool inactiveRemoved = false;
  if (!mInactiveCameraHints.empty()) {
    for (TUniqueId* id = mInactiveCameraHints.begin(); id != mInactiveCameraHints.end(); ++id) {
      const TUniqueId hintId = *id;
      const CScriptCameraHintMP1* hint =
          TCastToConstPtr< CScriptCameraHintMP1 >(logic.GetObjectById(hintId));
      if (hint == nullptr || (hint->GetSenderCount() != 0 && !hint->GetInactive())) {
        continue;
      }
      for (THint* it = mCameraHints.begin(); it != mCameraHints.end(); ++it) {
        if (it->second == hintId) {
          mCameraHints.erase(it, it + 1);
          if (hintId == mCameraHintId) {
            SetPathCameraId(kInvalidUniqueId, mgr);
            SetSpindleCameraId(kInvalidUniqueId, mgr);
            inactiveRemoved = true;
          }
          break;
        }
      }
    }
    mInactiveCameraHints.clear();
  }

  bool activeAdded = false;
  if (!mActiveCameraHints.empty()) {
    for (TUniqueId* id = mActiveCameraHints.begin(); id != mActiveCameraHints.end(); ++id) {
      const TUniqueId hintId = *id;
      const CScriptCameraHintMP1* hint =
          TCastToConstPtr< CScriptCameraHintMP1 >(logic.GetObjectById(hintId));
      if (hint == nullptr) {
        continue;
      }
      bool present = false;
      for (THint* it = mCameraHints.begin(); it != mCameraHints.end(); ++it) {
        if (it->second == hintId) {
          present = true;
          break;
        }
      }
      if (!present) {
        mCameraHints.push_back(THint(hint->GetPriority(), hintId));
        activeAdded = true;
      }
    }
    mActiveCameraHints.clear();
  }

  if (!inactiveRemoved && !activeAdded && !invalidRemoved) {
    return;
  }
  rstl::sort(mCameraHints.begin(), mCameraHints.end(), rstl::pair_sorter_finder< THint, rstl::less< int > >());
  const CTransform4f cameraXf = mBallCamera->GetTransform();
  if ((inactiveRemoved || invalidRemoved) && mCameraHints.empty()) {
    NoCameraHintsLeft(mgr);
    return;
  }
  CScriptCameraHintMP1* best = nullptr;
  for (THint* it = mCameraHints.begin(); it != mCameraHints.end(); ++it) {
    best = TCastToPtr< CScriptCameraHintMP1 >(logic.ObjectById(it->second));
    if (best != nullptr) {
      break;
    }
  }
  if (best == nullptr) {
    NoCameraHintsLeft(mgr);
    return;
  }

  if ((best->GetOverrideFlags() & 0x80) != 0 && mCameraHints.size() > 1) {
    const CVector3f ballPos = logic.GetPlayer()->GetBallPosition();
    if ((best->GetOverrideFlags() & 0x100) != 0) {
      CVector3f cameraToBall = ballPos - cameraXf.GetTranslation();
      if (cameraToBall.IsNormalizable()) {
        cameraToBall.Normalize();
      } else {
        cameraToBall = cameraXf.GetColumn(2);
      }
      for (THint* it = mCameraHints.begin() + 1; it != mCameraHints.end(); ++it) {
        CScriptCameraHintMP1* const hint = TCastToPtr< CScriptCameraHintMP1 >(logic.ObjectById(it->second));
        if (hint == nullptr || (hint->GetOverrideFlags() & 0x80) == 0 ||
            hint->GetPriority() != best->GetPriority() || hint->GetAreaId() != best->GetAreaId()) {
          break;
        }
        const CVector3f bestToBall = NormalizedOr(ballPos - best->GetTranslation(), *best);
        const float bestDot = Limit(CVector3f::Dot(cameraToBall, bestToBall), 1.f);
        const CVector3f hintToBall = NormalizedOr(ballPos - hint->GetTranslation(), *hint);
        const float hintDot = Limit(CVector3f::Dot(cameraToBall, hintToBall), 1.f);
        if (hintDot > bestDot) {
          best = hint;
        }
      }
    } else if (const CActorMP1* actor =
                   TCastToConstPtr< CActorMP1 >(logic.GetObjectById(best->GetSenderId()))) {
      const CVector3f actorPos = actor->GetTranslation();
      const CVector3f ballToActor = actorPos - logic.GetPlayer()->GetBallPosition();
      const CVector3f direction = NormalizedOr(ballToActor, *best);
      for (THint* it = mCameraHints.begin() + 1; it != mCameraHints.end(); ++it) {
        CScriptCameraHintMP1* const hint = TCastToPtr< CScriptCameraHintMP1 >(logic.ObjectById(it->second));
        if (hint == nullptr || (hint->GetOverrideFlags() & 0x80) == 0 ||
            hint->GetPriority() != best->GetPriority() || hint->GetAreaId() != best->GetAreaId()) {
          break;
        }
        const CVector3f bestToActor = NormalizedOr(actorPos - best->GetTranslation(), *best);
        const float bestDot = Limit(CVector3f::Dot(bestToActor, direction), 1.f);
        const CVector3f hintDirection = NormalizedOr(ballToActor, *hint);
        const CVector3f hintToActor = NormalizedOr(actorPos - hint->GetTranslation(), *hint);
        const float hintDot = Limit(CVector3f::Dot(hintToActor, hintDirection), 1.f);
        if (hintDot > bestDot) {
          best = hint;
        }
      }
    }
    if (best->GetUniqueId() != mCameraHintId) {
      UseCameraHint(best, mgr);
    }
  } else if (mCameraHintId != best->GetUniqueId()) {
    if (best->GetBehaviorType() == CBallCameraMP1::kBCB_HintInitializePosition) {
      if ((best->GetOverrideFlags() & 0x20) != 0) {
        if (best->ShouldSnapLookAt()) {
          // The point in front of the camera next to Samus.
          const CVector3f playerPos = logic.GetPlayer()->GetTranslation();
          const CTransform4f& xf = GetCurrentCamera(mgr).GetTransform();
          const CVector3f forward = xf.GetColumn(2);
          const float distance = CMath::FastMax(CVector3f::Dot(playerPos - xf.GetTranslation(), forward), 0.f);
          mBallCamera->SnapLookAtPositions(xf.GetTranslation() + forward * distance);
        }
        mBallCamera->TeleportCamera(CTransform4f::LookAt(best->GetTranslation(), mBallCamera->GetLookPos(),
                                                         CVector3f::skUpVector, skLookAtEpsilon),
                                    mgr);
      }
      ReallyRemoveCameraHint(best->GetUniqueId(), mgr);
      if ((best->GetOverrideFlags() & 0x2000) != 0) {
        CinematicCut(mgr);
      }
    } else {
      UseCameraHint(best, mgr);
    }
  }
}

void CCameraManagerMP1::SetInsideFluid(CStateManager& mgr, bool inside, TUniqueId fluidId) {
  CCameraManager* const manager = mgr.DisplayManager()->CameraManager();
  if (inside) {
    manager->IncrementInsideFluidCount();
    mFluidId = fluidId;
  } else {
    manager->DecrementInsideFluidCount();
  }
}

void CCameraManagerMP1::Input(const CFinalInput& input, CStateManager& mgr) {
  for (TMP1ObjectIterator< TGameCameraMP1List > it(GameLogicMP1(mgr).GameObjectSmallList(kGOL_GameCamera));
       IMP1EntityBaseGOC* const object = it.Next();) {
    CGameCameraMP1* const camera = TCastToPtr< CGameCameraMP1 >(*object->EntityMP1());
    if (camera != nullptr && camera->GetControllerNumber() == input.GetControllerIndex()) {
      camera->ProcessInput(input, mgr);
    }
  }
}

void CCameraManagerMP1::AddCinemaCamera(TUniqueId id, CStateManager& mgr) {
  if (!IsInCinematicCamera()) {
    StartCinematics(mgr);
  }
  RemoveCinemaCamera(id, mgr);
  mCinematicCameras.reserve(mCinematicCameras.size() + 1);
  mCinematicCameras.push_back(id);
  if (CCinematicCameraMP1* const camera =
          TCastToPtr< CCinematicCameraMP1 >(GameLogicMP1(mgr).ObjectById(id))) {
    if ((camera->GetFlags() & CCinematicCameraMP1::kF_IntoPlayerEye) != 0) {
      const float duration = camera->GetDuration();
      const float delay = duration - 4.f;
      camera->InterpolateFOV(camera->GetFov(), sFirstPersonFOV, delay < 0.f ? duration : 4.f,
                             CMath::NeonMax(delay, 0.f));
    }
  }
}

void CCameraManagerMP1::StartCinematics(CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  logic.GetPlayer()->PlayerGun()->CancelFiring(mgr, *logic.GetPlayer());
  logic.GetPlayer()->BreakFrozenState(mgr);
  for (TMP1ObjectIterator< TEntityMP1List > it(logic.GameObjectSmallList(kGOL_All));
       IMP1EntityBaseGOC* const object = it.Next();) {
    CEntityMP1& entity = *object->EntityMP1();
    if (CExplosionMP1* const explosion = TCastToPtr< CExplosionMP1 >(entity)) {
      logic.DeleteObjectRequest(explosion->GetUniqueId());
      continue;
    }
    CWeaponMP1* const weapon = TCastToPtr< CWeaponMP1 >(entity);
    if (weapon != nullptr && weapon->GetActive() && !weapon->HasAttrib(CWeaponMP1::kPA_KeepInCinematic)) {
      const CPatternedMP1* const patterned =
          TCastToPtr< CPatternedMP1 >(logic.ObjectById(weapon->GetOwnerId()));
      const CPlayerMP1* const player = TCastToPtr< CPlayerMP1 >(logic.ObjectById(weapon->GetOwnerId()));
      if (patterned != nullptr || player != nullptr) {
        logic.DeleteObjectRequest(weapon->GetUniqueId());
      }
    } else if (CEnergyBallMP1* const ball = TCastToPtr< CEnergyBallMP1 >(entity)) {
      if (ball->GetActive()) {
        logic.DeleteObjectRequest(ball->GetUniqueId());
      }
    }
  }
}

void CCameraManagerMP1::RemoveCinemaCamera(TUniqueId id, CStateManager& mgr) {
  const rstl::vector< TUniqueId >::iterator it =
      rstl::find(mCinematicCameras.begin(), mCinematicCameras.end(), id);
  if (it != mCinematicCameras.end()) {
    mCinematicCameras.erase(it);
  }
}

void CCameraManagerMP1::StopCinematics(CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  while (CurrentCameraId() != mCurrentCamera) {
    if (CAnimatedCameraMP1* const animated =
            TCastToPtr< CAnimatedCameraMP1 >(logic.ObjectById(CurrentCameraId()))) {
      animated->WasDeactivated(mgr);
    } else if (CCinematicCameraMP1* const camera =
                   TCastToPtr< CCinematicCameraMP1 >(logic.ObjectById(CurrentCameraId()))) {
      camera->SetActive(false);
      camera->WasDeactivated(mgr);
    }
  }
  logic.GetPlayer()->UpdateCinematicState(mgr);
  mFirstPersonCamera->CancelCinematicOffset();
}

void CCameraManagerMP1::AddAnimatedCamera(TUniqueId id, CStateManager& mgr) {
  if (!IsInCinematicCamera()) {
    StartCinematics(mgr);
  }
  RemoveAnimatedCamera(id, mgr);
  mAnimatedCameras.reserve(mAnimatedCameras.size() + 1);
  mAnimatedCameras.push_back(id);
}

void CCameraManagerMP1::RemoveAnimatedCamera(TUniqueId id, CStateManager& mgr) {
  const rstl::vector< TUniqueId >::iterator it =
      rstl::find(mAnimatedCameras.begin(), mAnimatedCameras.end(), id);
  if (it != mAnimatedCameras.end()) {
    mAnimatedCameras.erase(it);
  }
}

CCameraShakeDataMP1* CCameraManagerMP1::CameraShaker(int id) {
  for (rstl::list< CCameraShakeDataMP1 >::iterator it = mShakers.begin(); it != mShakers.end(); ++it) {
    if (it->GetId() == id) {
      return &*it;
    }
  }
  return nullptr;
}

int CCameraManagerMP1::AddCameraShaker(CStateManager& mgr, const CCameraShakeDataMP1& data, bool sfx, bool rumble) {
  // Without the sound an animated camera has to go on longer than the shaking.
  if (!sfx && !mAnimatedCameras.empty()) {
    if (const CAnimatedCameraMP1* camera =
            TCastToConstPtr< CAnimatedCameraMP1 >(GameLogicMP1(mgr).GetObjectById(mAnimatedCameras.back()))) {
      const float remaining = camera->GetDurationRemaining();
      if (data.GetDuration() <= remaining) {
        return 0;
      }
    }
  }

  CCameraShakeDataMP1 shaker = data;
  shaker.SetId(++mLastShakerId);
  mShakers.push_back(shaker);

  if (data.HasRotation()) {
    const CTransform4f& xf = GetCurrentCamera(mgr).GetTransform();
    CVector3f direction = CVector3f::skZeroVector;
    float distance = 0.f;
    switch (data.GetRotationDirection()) {
    case NCameraShakeDataMP1::kROD_FromPosition: {
      const CVector3f delta = data.GetSfxPos() - xf.GetTranslation();
      direction.SetX(CVector3f::Dot(xf.GetColumn(0), delta));
      direction.SetZ(CVector3f::Dot(xf.GetColumn(2), delta));
      direction.NormalizeOrZero();
      distance = delta.Magnitude();
      break;
    }
    case NCameraShakeDataMP1::kROD_Forward:
      direction.SetZ(1.f);
      break;
    case NCameraShakeDataMP1::kROD_Backward:
      direction.SetZ(-1.f);
      break;
    case NCameraShakeDataMP1::kROD_Left:
      direction.SetX(-1.f);
      break;
    case NCameraShakeDataMP1::kROD_Right:
      direction.SetX(1.f);
      break;
    }
    const float speed = (1.f - NBlendUtils::LinearInterpolant(data.Get_x104(), distance, data.Get_x108())) *
                        data.Get_x100();
    const float pitch = mShakePitch.GetVelocity() - speed * direction.GetZ();
    const float yaw = mShakeYaw.GetVelocity() - speed * direction.GetX();
    CVector3f velocity(yaw, 0.f, pitch);
    if (velocity.Magnitude() > 1000.f) {
      velocity.Normalize();
      velocity *= 1000.f;
    }
    mShakePitch.SetVelocity(velocity.GetZ());
    mShakeYaw.SetVelocity(velocity.GetX());
  }

  if (rumble && !mPendingRumble) {
    mPendingRumble = true;
  }

  if (data.GetDuration() > 0.f && sfx) {
    const float amplitude = data.GetMaxAmplitude();
    const float severity = data.GetMaxSeverity();
    const float strength = severity > amplitude ? severity : amplitude;
    const int volume = int(CMath::Clamp(100.f, strength * 9.f + 100.f, 127.f));
    CAudioHandle handle;
    if ((data.GetFlags() & 1) != 0) {
      const CVector3f position = data.GetSfxPos();
      handle = NMP1AudioUtils::CSfxManager::AddEmitter(NMP1AudioSounds::SFXamb_x_rumble_lp_00_looped,
                                                       CTransform4f::Translate(position), volume, false,
                                                       true);
    } else {
      handle = NMP1AudioUtils::CSfxManager::SfxStart(NMP1AudioSounds::SFXamb_x_rumble_lp_00_looped, volume, 64,
                                                     false, 127, true, 0);
    }
    mShakers.back().SetSfx(handle);
  }
  return mLastShakerId;
}

void CCameraManagerMP1::RemoveCameraShaker(int id) {
  for (rstl::list< CCameraShakeDataMP1 >::iterator it = mShakers.begin(); it != mShakers.end(); ++it) {
    if (it->GetId() == id) {
      mShakers.erase(it);
      return;
    }
  }
}

void CCameraManagerMP1::RemoveAllCameraShakers() {
  for (rstl::list< CCameraShakeDataMP1 >::iterator it = mShakers.begin(), end = mShakers.end(); it != end;) {
    it = mShakers.erase(it);
  }
  mLastShakerId = 0;
}

CTransform4f CCameraManagerMP1::GetCurrentCameraTransform(const CStateManager& mgr) const {
  return GetCurrentCamera(mgr).GetTransform() * CTransform4f::Translate(mShakeOffset);
}

CVector3f CCameraManagerMP1::GetGlobalCameraTranslation(const CStateManager& mgr) const {
  return GetCurrentCamera(mgr).GetTransform().Rotate(mShakeOffset);
}

bool CCameraManagerMP1::IsInAnimatedCinematicCamera() const { return !mAnimatedCameras.empty(); }

bool CCameraManagerMP1::IsInBallCamera() const { return mCurrentCamera == mBallCamera->GetUniqueId(); }

bool CCameraManagerMP1::IsInInterpolationCamera() const { return mInterpolationCamera->GetActive(); }

bool CCameraManagerMP1::IsInDebugCamera() const { return false; }

void CCameraManagerMP1::CancelInterpolation(CStateManager& mgr, TUniqueId id) {
  if (mInterpolationCamera->GetActive()) {
    mInterpolationCamera->SetActive(false);
    mBallCamera->ResetFOV();
    mCurrentCamera = id;
  }
}

void CCameraManagerMP1::StartInterpolation(const CTransform4f& xf, TUniqueId id, CVector3f lookPos, bool sinusoidal,
                                           float maxTime, float positionSpeed, float rotationSpeed,
                                           CStateManager& mgr) {
  if (!IsInFPCamera()) {
    mInterpolationCamera->SetupInterpolation(xf, lookPos, id, sinusoidal, maxTime, positionSpeed, rotationSpeed,
                                             mgr);
    mCurrentCamera = mInterpolationCamera->GetUniqueId();
  }
}

void CCameraManagerMP1::CinematicCut(CStateManager& mgr) {
  if (IsInCinematicCamera()) {
    mBallCamera->TeleportCamera(GetCurrentAnimatedOrCinematicCamera(mgr)->GetTransform(), mgr);
    mBallCamera->InterpolateFOV(GetCurrentAnimatedOrCinematicCamera(mgr)->GetFov(), mBallCamera->GetFov(), 1.f,
                                0.f);
    StopCinematics(mgr);
    mCurrentCamera = mBallCamera->GetUniqueId();
  }
}

CGameCameraMP1* CCameraManagerMP1::GetCurrentAnimatedOrCinematicCamera(const CStateManager& mgr) const {
  return const_cast< CGameCameraMP1* >(TCastToConstPtr< CGameCameraMP1 >(
      GameLogicMP1(mgr).GetObjectById(GetCurrentAnimatedOrCinematicCameraId())));
}

void CCameraManagerMP1::UseCameraHint(const CScriptCameraHintMP1* hint, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (mBallCamera->GetState() == CBallCameraMP1::kBCS_ToBall) {
    mBallCamera->SetState(CBallCameraMP1::kBCS_Default, mgr);
    logic.GetPlayer()->SetCameraState(CPlayerMP1::kCS_Ball, mgr);
  }
  const CScriptCameraHintMP1* const oldHint =
      TCastToPtr< CScriptCameraHintMP1 >(logic.ObjectById(mCameraHintId));
  mCameraHintId = hint->GetUniqueId();
  mHintPriority = hint->GetPriority();
  const CTransform4f xf = GetCurrentCameraTransform(mgr);
  mBallCamera->OverrideCameraInfo(mgr);
  if ((hint->GetOverrideFlags() & 0x20) != 0) {
    mBallCamera->TeleportLookAtStuff(mgr);
  }
  switch (hint->GetBehaviorType()) {
  case CBallCameraMP1::kBCB_PathCameraDesiredPos:
  case CBallCameraMP1::kBCB_PathCamera:
    SetPathCameraId(hint->GetDelegatedCameraId(), mgr);
    break;
  case CBallCameraMP1::kBCB_SpindleCamera:
    SetSpindleCameraId(hint->GetDelegatedCameraId(), mgr);
    break;
  default:
    SetPathCameraId(kInvalidUniqueId, mgr);
    SetSpindleCameraId(kInvalidUniqueId, mgr);
    break;
  }
  if ((hint->GetOverrideFlags() & 0x2000) != 0) {
    CinematicCut(mgr);
  }
  mBallCamera->UpdateLookAtPosition(0.f, mgr);
  if ((hint->GetOverrideFlags() & 0x20) == 0 &&
      (hint->GetBehaviorType() != CBallCameraMP1::kBCB_Default ||
       (oldHint != nullptr && oldHint->GetBehaviorType() != CBallCameraMP1::kBCB_Default))) {
    StartInterpolation(xf, mBallCamera->GetUniqueId(), mBallCamera->GetLookPos(),
                       (hint->GetOverrideFlags() & 0x400) != 0, hint->GetInfo().mInterpolateTime,
                       hint->GetInfo().mClampVelRange, hint->GetInfo().mClampRotRange, mgr);
  }
}

void CCameraManagerMP1::SetPathCameraId(TUniqueId id, CStateManager& mgr) {
  mPathCameraId = id;
  if (CPathCameraMP1* const camera = TCastToPtr< CPathCameraMP1 >(GameLogicMP1(mgr).ObjectById(id))) {
    camera->Reset(GetCurrentCameraTransform(mgr), mgr);
    mBallCamera->TeleportCamera(camera->GetTransform(), mgr);
  }
}

void CCameraManagerMP1::SetSpindleCameraId(TUniqueId id, CStateManager& mgr) {
  mSpindleCameraId = id;
  if (CSpindleCameraMP1* const camera = TCastToPtr< CSpindleCameraMP1 >(GameLogicMP1(mgr).ObjectById(id))) {
    camera->Reset(GetCurrentCameraTransform(mgr), mgr);
    mBallCamera->TeleportCamera(camera->GetTransform(), mgr);
  }
}

void CCameraManagerMP1::NoCameraHintsLeft(CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CScriptCameraHintMP1* const hint =
      TCastToPtr< CScriptCameraHintMP1 >(logic.ObjectById(mCameraHintId));
  const CTransform4f cameraXf = mBallCamera->GetTransform();
  mCameraHintId = kInvalidUniqueId;
  mHintPriority = 1000;
  if (hint == nullptr) {
    return;
  }
  CVector3f cameraToPlayer = logic.GetPlayer()->GetTranslation() - cameraXf.GetTranslation();
  cameraToPlayer.SetY(0.f);
  if (cameraToPlayer.IsNormalizable()) {
    cameraToPlayer.Normalize();
  } else {
    cameraToPlayer = logic.GetPlayer()->GetMovementDirection();
  }
  mBallCamera->ResetToTweaks(mgr);
  mBallCamera->UpdateLookAtPosition(0.f, mgr);
  if (logic.GetPlayer()->GetMorphBallTransitionState() ||
      hint->GetBehaviorType() == CBallCameraMP1::kBCB_Default) {
    return;
  }
  if ((hint->GetOverrideFlags() & 0x1000) != 0) {
    mBallCamera->SetClampVelRange(hint->GetInfo().mClampVelRange);
    mBallCamera->SetClampVelTimer(hint->GetInfo().mClampVelTime);
  } else {
    mBallCamera->TeleportCamera(mBallCamera->FindDesiredTransform(cameraToPlayer, mgr), mgr);
    StartInterpolation(cameraXf, mBallCamera->GetUniqueId(), mBallCamera->GetLookPos(),
                       (hint->GetOverrideFlags() & 0x800) != 0, hint->GetInfo().mClampVelTime,
                       hint->GetInfo().mClampVelRange, hint->GetInfo().mClampRotRange, mgr);
  }
}

void CCameraManagerMP1::ReallyRemoveCameraHint(TUniqueId id, CStateManager& mgr) {
  CScriptCameraHintMP1* const hint =
      TCastToPtr< CScriptCameraHintMP1 >(GameLogicMP1(mgr).ObjectByIdEvenOutOfLookup(id));
  if (hint == nullptr) {
    return;
  }
  if (rstl::find(mInactiveCameraHints.begin(), mInactiveCameraHints.end(), id) == mInactiveCameraHints.end()) {
    hint->ClearSenders();
    hint->SetInactive(true);
    if (mInactiveCameraHints.size() != 64) {
      mInactiveCameraHints.push_back(id);
    }
  }
}

bool CCameraManagerMP1::GetOverridingCameraHintActive(CStateManager& mgr) const {
  if (GetCameraHintActive(mgr)) {
    switch (GameLogicMP1(mgr).GetCameraManager()->GetCameraHint(mgr)->GetBehaviorType()) {
    case CBallCameraMP1::kBCB_HintBallToCam:
    case CBallCameraMP1::kBCB_HintFixedPosition:
    case CBallCameraMP1::kBCB_HintFixedTransform:
    case CBallCameraMP1::kBCB_PathCamera:
    case CBallCameraMP1::kBCB_SpindleCamera:
      return true;
    default:
      break;
    }
  }
  return false;
}

bool CCameraManagerMP1::GetCameraHintActive(CStateManager& mgr) const {
  return !mCameraHints.empty() && mCameraHintId != kInvalidUniqueId &&
         GameLogicMP1(mgr).GetObjectById(mCameraHintId) != nullptr;
}

const CScriptCameraHintMP1* CCameraManagerMP1::GetCameraHint(const CStateManager& mgr) const {
  return TCastToConstPtr< CScriptCameraHintMP1 >(GameLogicMP1(mgr).GetObjectById(mCameraHintId));
}

void CCameraManagerMP1::AddCameraHint(TUniqueId id, CStateManager& mgr) {
  if (TCastToPtr< CScriptCameraHintMP1 >(GameLogicMP1(mgr).ObjectById(id)) == nullptr) {
    return;
  }
  if (rstl::find(mActiveCameraHints.begin(), mActiveCameraHints.end(), id) != mActiveCameraHints.end() ||
      mActiveCameraHints.size() == 64 || mCameraHints.size() == 64) {
    return;
  }
  mActiveCameraHints.push_back(id);
}

void CCameraManagerMP1::DeleteCameraHint(TUniqueId id, CStateManager& mgr) {
  const CScriptCameraHintMP1* const hint =
      TCastToPtr< CScriptCameraHintMP1 >(GameLogicMP1(mgr).ObjectById(id));
  const TUniqueId* const it = rstl::find(mInactiveCameraHints.begin(), mInactiveCameraHints.end(), id);
  if (it == mInactiveCameraHints.end() && hint != nullptr && mInactiveCameraHints.size() != 64) {
    mInactiveCameraHints.push_back(id);
  }
}

void CCameraManagerMP1::ResetCameraHint(CStateManager& mgr) {
  if (const CScriptCameraHintMP1* hint =
          TCastToPtr< CScriptCameraHintMP1 >(GameLogicMP1(mgr).ObjectById(mCameraHintId))) {
    if (hint->GetBehaviorType() == CBallCameraMP1::kBCB_HintInitializePosition) {
      if ((hint->GetOverrideFlags() & 0x20) != 0) {
        mBallCamera->TeleportCamera(hint->GetTransform(), mgr);
      }
      DeleteCameraHint(mCameraHintId, mgr);
    } else {
      UseCameraHint(hint, mgr);
    }
  }
}

TUniqueId CCameraManagerMP1::GetPathCameraId() const { return mPathCameraId; }

TUniqueId CCameraManagerMP1::GetSpindleCameraId() const { return mSpindleCameraId; }

float CCameraManagerMP1::GetFirstPersonPitchFactor() const {
  const float up =
      Limit(CVector3f::Dot(mFirstPersonCamera->GetTransform().GetColumn(2), CVector3f::skUpVector), 1.f);
  return 1.f - Limit(__builtin_fabsf(up) / 0.8660254f, 1.f);
}

float CCameraManagerMP1::GetCinematicFov() const { return mCinematicFov; }

float CCameraManagerMP1::ConvertMP1HorizontalFovToRS14VerticalFov(float fov, EMP1FovType type) const {
  float vertical = fov / 1.42f;
  if (type != kFT_Converted) {
    vertical /= 1.42f;
  }
  const float horizontal =
      NCameraData::convert_verticalFOV_to_horizontalFOV(CAbsAngle::FromDegrees(vertical), 1.42f).AsDegrees();
  return NCameraData::convert_horizontalFOV_to_verticalFOV(CAbsAngle::FromDegrees(horizontal), sAspectRatio)
      .AsDegrees();
}

void CCameraManagerMP1::SetNearClipDistanceOverride(float distance) {
  if (mNearClipDistanceOverride == distance) {
    return;
  }
  mNearClipDistanceOverride = distance;
  const float nearz = GetDefaultNearClipDistance();
  if (mFirstPersonCamera != nullptr) {
    mFirstPersonCamera->SetNearClipDistance(nearz);
  }
  if (mBallCamera != nullptr) {
    mBallCamera->SetNearClipDistance(nearz);
  }
  if (mInterpolationCamera != nullptr) {
    mInterpolationCamera->SetNearClipDistance(nearz);
  }
}

void CCameraManagerMP1::SetFarClipDistanceOverride(float distance) {
  if (mFarClipDistanceOverride == distance) {
    return;
  }
  mFarClipDistanceOverride = distance;
  const float farz = GetDefaultFarClipDistance();
  if (mFirstPersonCamera != nullptr) {
    mFirstPersonCamera->SetFarClipDistance(farz);
  }
  if (mBallCamera != nullptr) {
    mBallCamera->SetFarClipDistance(farz);
  }
  if (mInterpolationCamera != nullptr) {
    mInterpolationCamera->SetFarClipDistance(farz);
  }
}

CGameCamera* CCameraManagerMP1::ConstructDefaultCamera(CStateManager& mgr) {
  CGameCamera::TBehaviors behaviors(1);
  behaviors[0].reset(NEW CMP1CameraBehavior(SLdrMP1CameraBehaviorData()));
  const SCameraState state(kInvalidUniqueId,
                           CTransform4f::LookAt(CVector3f::skForwardVector * 10.f, CVector3f::skZeroVector,
                                                CVector3f::skUpVector, skLookAtEpsilon),
                           CAbsAngle::FromDegrees(sFirstPersonFOV), GetDefaultNearClipDistance(),
                           GetDefaultFarClipDistance());
  rstl::vector< SConnection, SScriptAllocator > connections;
  SScriptLinkList links;
  const TUniqueId id = mgr.ObjectManager().AllocateUniqueId();
  SGOComponentInfo info(id, kInvalidEditorId, NGameArea::GetGlobalAreaAssetId(mgr.GetType()),
                        SGOComponentInfo::kAOC_Yes, rstl::move(connections), rstl::move(links),
                        rstl::auto_ptr< const SGOComponentProperties >());
  CGameCamera* const camera =
      NEW CGameCamera(info, state, SLdrCameraFlags(), kInvalidUniqueId, behaviors,
                      NCameraInterpolation::SInterpolationData::CreateStandardInterpolation(),
                      NCameraInterpolation::SInterpolationData::CreateStandardInterpolation(),
                      NPlayerState::kPI_Invalid);
  mgr.ObjectManager().AddGlobalEntity(mgr, *camera);
  return camera;
}

TUniqueId CCameraManagerMP1::GetCurrentAnimatedOrCinematicCameraId() const {
  return !mAnimatedCameras.empty()    ? mAnimatedCameras.back()
         : !mCinematicCameras.empty() ? mCinematicCameras.back()
                                      : kInvalidUniqueId;
}

rstl::single_ptr< ISlot >
CCameraManagerMP1::ConnectCinematicStartedCallback(TFunctorR< void, CStateManager& > callback) {
  return mCinematicStarted.Connect(callback);
}

rstl::single_ptr< ISlot >
CCameraManagerMP1::ConnectCinematicEndedCallback(TFunctorR< void, CStateManager& > callback) {
  return mCinematicEnded.Connect(callback);
}

void CCameraManagerMP1::UpdateCinematicSignals(CStateManager& mgr) {
  if (mWasInCinematic) {
    if (!IsInCinematicCamera()) {
      mCinematicEnded.Send(mgr);
    }
  } else if (IsInCinematicCamera()) {
    mCinematicStarted.Send(mgr);
  }
  mWasInCinematic = IsInCinematicCamera();
}

bool CCameraManagerMP1::EnableCinematicMorphballShadow(const CStateManager& mgr) const {
  const CGameCameraMP1* const camera = GetCurrentAnimatedOrCinematicCamera(mgr);
  return camera != nullptr && camera->HasMorphballShadow();
}
