#include "MetroidPrime/Cameras/CCameraShakerManager.hpp"

#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Audio/CAudioSoundEffect.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Cameras/CCameraHintManager.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Components/CAnimationMountRiderGOC.hpp"
#include "MetroidPrime/Components/CCameraHintGOC.hpp"
#include "MetroidPrime/Components/CRumbleEmitterGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCameraHint.hpp"
#include "rstl/algorithm.hpp"

static const EGOComponentType kMountRiderType = EGOComponentType(0x5453c979);

CCameraShakerManager::SShakerAccumulator::SShakerAccumulator()
: mStrategy(kAS_Sum)
, mTranslation(CVector3f::skZeroVector)
, mRotation(CVector2f::skZeroVector)
, mRumble(0.f)
, mAttenuation(0.f) {}

CCameraShakerManager::SShakerAccumulator::~SShakerAccumulator() {}

void CCameraShakerManager::StartShakeSFX(CCameraShaker& shaker) {
  const CCameraShakerData& data = shaker.GetData();
  if (data.GetSFXId() == gkInvalidAssetId || !(data.GetDuration() > 0.f)) {
    return;
  }
  if (data.Is(CCameraShakerData::kF_SoundWhileStrong) &&
      !(data.GetMaxShake() > CCameraShakerData::skMinimumShakerAmplitudeForAudio)) {
    return;
  }
  const float volume = data.Is(CCameraShakerData::kF_ScaleVolume)
                           ? CMath::Clamp(0.f, data.GetMaxShake() * 0.5f, 1.f) * 0.36f + 0.64f
                           : 1.f;
  NAudioManager::SSoundParameters parms;
  parms.mAreaAssetId = data.GetAreaAssetId();
  parms.mOwnerId = data.GetOwnerId().GetRaw();
  parms.x24_ = volume;
  if (!data.Is(CCameraShakerData::kF_SoundEverywhere)) {
    parms.mRoutingMode = NAudioManager::kRM_Unknown4;
    const CVector3f position = data.GetPosition();
    parms.mTransform = CTransform4f::Translate(position);
  }
  const TLockedToken< CAudioSoundEffect > sound(gpResourceStore->GetObj(
      CObjectTag(CAudioSoundEffect::ResType(), data.GetSFXId(), data.GetAreaAssetId(), nullptr)));
  shaker.SoundHandle() = sound->Play(parms);
}

int CCameraShakerManager::AddCameraShaker(CStateManager& mgr, const CCameraShakerData& data, uint accumulator) {
  if (accumulator >= 2) {
    return -1;
  }
  rstl::reserved_vector< CCameraShaker, 8 >& shakers = mAccumulators[accumulator].mShakers;
  if (shakers.size() == shakers.capacity() || !mEnabled) {
    return -1;
  }
  if (mgr.GetDisplayManager()->GetCameraManager()->IsInCinematicCamera() &&
      !data.Is(CCameraShakerData::kF_InCinematics)) {
    return -1;
  }
  if (data.Is(CCameraShakerData::kF_Positional) && CCameraShaker::GetAttenuation(mgr, data) <= 0.f) {
    return -1;
  }
  CCameraShakerData copy = CCameraShakerData::MakeCopy(data);
  if (data.Is(CCameraShakerData::kF_SoundWhileStrong)) {
    copy.CalculateSFXTimes();
  }
  CCameraShaker shaker(mNextId++, rstl::move(copy));
  if (data.Is(CCameraShakerData::kF_NoRumble)) {
    if (!mRumblePending) {
      mRumblePending = true;
      mRumbleEmitterId = kInvalidUniqueId;
      mRumbleTime = 0.5f;
    }
  } else if (data.GetRumbleEmitterId() != kInvalidUniqueId) {
    mRumblePending = true;
    mRumbleEmitterId = data.GetRumbleEmitterId();
    mRumbleSenderId = data.GetOwnerId();
  }
  shakers.emplace_back(rstl::move(shaker));
  return shakers.back().GetId();
}

void CCameraShakerManager::RemoveCameraShaker(int id) {
  for (SShakerAccumulator& accumulator : mAccumulators) {
    for (CCameraShaker& shaker : accumulator.mShakers) {
      if (shaker.GetId() == id) {
        shaker.SoundHandle().Stop();
        shaker.SoundHandle().SetNull();
        rstl::erase_unordered(accumulator.mShakers, &shaker);
        break;
      }
    }
  }
}

void CCameraShakerManager::Reset() {
  for (SShakerAccumulator& accumulator : mAccumulators) {
    for (CCameraShaker& shaker : accumulator.mShakers) {
      shaker.SoundHandle().Stop();
      shaker.SoundHandle().SetNull();
    }
    accumulator.mShakers.clear();
  }
  mNextId = 0;
  mRumbleTime = 0.f;
  mEnabled = true;
}

void CCameraShakerManager::Update(CStateManager& mgr, float dt) {
  for (SShakerAccumulator& accumulator : mAccumulators) {
    accumulator.mTranslation = CVector3f::skZeroVector;
    accumulator.mRotation = CVector2f::skZeroVector;
    accumulator.mRumble = 0.f;
    rstl::reserved_vector< int, 8 > done;
    float strongest = 0.f;
    for (CCameraShaker& shaker : accumulator.mShakers) {
      const CCameraShakerData& data = shaker.GetData();
      shaker.AdvanceTime(dt);
      if (data.GetSFXId() != gkInvalidAssetId && !shaker.SoundHandle().IsPlaying() &&
          shaker.GetTime() >= data.GetSFXStartTime()) {
        StartShakeSFX(shaker);
      }
      if (shaker.GetTime() >= data.GetDuration()) {
        shaker.SoundHandle().Stop();
        shaker.SoundHandle().SetNull();
        done.push_back(int(&shaker - accumulator.mShakers.begin()));
        continue;
      }
      const CCameraShakerData::SShake shake = shaker.GenerateShake(mgr);
      const CVector3f& motion = shake.mMotion;
      if (accumulator.mStrategy == kAS_Strongest) {
        const float flat = motion.GetX() * motion.GetX() + motion.GetY() * motion.GetY();
        const float strength = CMath::FastMax(CMath::FastMax(motion.GetZ() * motion.GetZ() + flat, flat),
                                              shake.mRumble * shake.mRumble);
        if (strength > strongest) {
          strongest = strength;
          if (data.Is(CCameraShakerData::kF_Rotation)) {
            accumulator.mTranslation = CVector3f::skZeroVector;
            accumulator.mRotation = CVector2f(motion.GetX(), motion.GetY());
          } else {
            accumulator.mTranslation = motion;
            accumulator.mRotation = CVector2f::skZeroVector;
          }
          accumulator.mRumble = shake.mRumble;
        }
      } else {
        if (data.Is(CCameraShakerData::kF_Rotation)) {
          accumulator.mRotation = CVector2f(motion.GetX() + accumulator.mRotation.GetX(),
                                            motion.GetY() + accumulator.mRotation.GetY());
        } else {
          accumulator.mTranslation = motion + accumulator.mTranslation;
        }
        accumulator.mRumble = shake.mRumble + accumulator.mRumble;
      }
      accumulator.mAttenuation += data.Is(CCameraShakerData::kF_AddAttenuation) ? shaker.GetAttenuation(mgr) : 1.f;
    }
    for (int i = done.size() - 1; i >= 0; --i) {
      rstl::erase_unordered(accumulator.mShakers, accumulator.mShakers.begin() + done[i]);
    }

    const CCameraManager* const cameras = mgr.GetDisplayManager()->GetCameraManager();
    const CCameraHintManager& hints = cameras->HintManager();
    if (hints.IsHintActive(mgr) && !hints.GetCurrentCameraHint(mgr)->GetData().x3fd_ &&
        !cameras->IsInCinematicCamera()) {
      accumulator.mTranslation = CVector3f::skZeroVector;
      accumulator.mRotation = CVector2f::skZeroVector;
    }
  }

  const SShakerAccumulator& current = mAccumulators[mCurrentAccumulator];
  mLatestShakeSignal.Send(mgr, current.mTranslation, current.mRotation, current.mRumble);
  if (!mAccumulators[mCurrentAccumulator].mShakers.empty() && !mRumbleStarted && mRumblePending) {
    if (mRumbleEmitterId != kInvalidUniqueId) {
      CRumbleEmitterGOC* const emitter =
          CRumbleEmitterGOC::CastToPtr(mgr.ObjectManager().ComponentById(mRumbleEmitterId));
      if (emitter != nullptr) {
        CGameArea* const area = emitter->EntityGOC()->GetArea();
        area->QueueScriptMsg(CScriptMsg::Create(CRumbleEmitterGOC::GetStartRumbleOneShotAction(), mRumbleSenderId,
                                                emitter->GetUniqueId(), rstl::rc_ptr< const SLdrActionPayload >(),
                                                NScriptMsg::skNoEvent));
      }
    }
    mRumbleStarted = true;
  }
  if (mRumbleTime > 0.f) {
    mRumbleTime -= dt;
  } else if (mRumbleStarted) {
    mRumblePending = false;
    mRumbleStarted = false;
  }
  if (mScreenShake.mTime >= 0.f) {
    mScreenShake.mTime += dt;
    mScreenShake.mFrame = mScreenShake.mFrame == 3 ? 0 : mScreenShake.mFrame + 1;
    if (mScreenShake.mTime >= mScreenShake.mDuration) {
      mScreenShake.mTime = -1.f;
      mScreenShake.mFrame = -1;
    }
  }
}

static inline CVector3f ClampTranslation(const CVector3f& v) {
  return CVector3f(CMath::Clamp(-1.f, v.GetX(), 1.f), CMath::Clamp(-1.f, v.GetY(), 1.f),
                   CMath::Clamp(-1.f, v.GetZ(), 0.25f));
}

// The second set gives way to the first one when nothing shakes there.
CVector3f CCameraShakerManager::GetCurrentAccumulatorTranslation() const {
  const CVector3f screen = CCameraShakerManager::GetScreenShakeTranslation();
  const SShakerAccumulator& current = mAccumulators[mCurrentAccumulator];
  const CVector3f result = ClampTranslation(screen + current.mTranslation);
  if (mCurrentAccumulator == 1 && __builtin_fabsf(result.GetX()) < 0.00001f &&
      __builtin_fabsf(result.GetY()) < 0.00001f && __builtin_fabsf(result.GetZ()) < 0.00001f &&
      __builtin_fabsf(current.mRumble) < 0.00001f) {
    return ClampTranslation(screen + mAccumulators[0].mTranslation);
  }
  return result;
}

CVector3f CCameraShakerManager::GetScreenShakeTranslation() const {
  if (mScreenShake.mTime > 0.f && (mScreenShake.mFrame == 0 || mScreenShake.mFrame == 1)) {
    return mScreenShake.mDirection * (mScreenShake.mAmplitude * CCameraShakerManager::GetScreenShakeAmplitude());
  }
  return CVector3f::skZeroVector;
}

CVector2f CCameraShakerManager::GetCurrentAccumulatorRotation() const {
  const CVector2f& rotation = mAccumulators[mCurrentAccumulator].mRotation;
  return CVector2f(CMath::Clamp(-5.f, rotation.GetX(), 5.f), CMath::Clamp(-5.f, rotation.GetY(), 5.f));
}

void CCameraShakerManager::EnableCameraShaking(bool enable) {
  if (mEnabled != enable) {
    if (!enable) {
      Reset();
    }
    mEnabled = enable;
  }
}

rstl::single_ptr< ISlot > CCameraShakerManager::ConnectLatestCameraShakeCallback(
    TFunctorR< void, CStateManager&, const CVector3f&, const CVector2f&, const float > callback) {
  return mLatestShakeSignal.Connect(callback);
}

static inline CVector3f ToCamera(const CGameCamera& camera, const CVector3f& v) {
  const CTransform4f& xf = camera.GetState().mTransform;
  return CVector3f(CVector3f::Dot(v, xf.GetColumn(0)), CVector3f::Dot(v, xf.GetColumn(1)),
                   CVector3f::Dot(v, xf.GetColumn(2)));
}

// Toward or away from what the player aims with: itself, or what it rides.
void CCameraShakerManager::AddScreenShake(CStateManager& mgr, const CVector3f& position,
                                          NCameraData::EScreenShakeDirection direction, float amplitude,
                                          float duration) {
  if (!mEnabled || !IsScreenShakeWeakerThan(amplitude)) {
    return;
  }
  const CEntityGOC* const player = mgr.GameData()->GetPlayer();
  if (player == nullptr) {
    return;
  }
  TUniqueId id = player->GetUniqueId();
  const TUniqueId riderId = player->GetFirstComponentByComponentType(kMountRiderType);
  if (riderId != kInvalidUniqueId) {
    const CAnimationMountRiderGOC* const rider =
        static_cast< const CAnimationMountRiderGOC* >(mgr.ObjectManager().ComponentById(riderId));
    if (rider != nullptr && rider->GetMountId() != kInvalidUniqueId) {
      id = rider->GetMountId();
    }
  }
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(id);
  const CEntityGOC* entity = component != nullptr ? component->EntityGOC() : nullptr;
  if (entity == nullptr) {
    entity = player;
  }
  const CVector3f offset = position - NEntityUtils::CalculateAimTargetPosition(mgr, *entity, -1, 0.f);
  const CVector3f way =
      (offset * (direction == NCameraData::kSSD_TowardPosition ? 1.f : -1.f)).AsNormalizedOrZero();
  const CGameCamera* const camera = mgr.GetDisplayManager()->GetCameraManager()->GetCurrentCamera(mgr);
  mScreenShake.Start(amplitude, duration, ToCamera(*camera, way));
}

float CCameraShakerManager::GetScreenShakeAmplitude() const { return 0.f; }

void CCameraShakerManager::AddScreenShake(CStateManager& mgr, const CVector3f& position,
                                          const CVector3f& direction) {
  if (!mEnabled || !IsScreenShakeWeakerThan(0.3f)) {
    return;
  }
  const CEntityGOC* const player = mgr.GameData()->GetPlayer();
  if (player == nullptr) {
    return;
  }
  const CPhysicsObject* const physics = NEntityUtils::GetPhysicsObject(mgr, *player);
  if (physics == nullptr) {
    return;
  }
  const float distance = (position - physics->GetTransformedCollisionBounds().GetCenterPoint()).Magnitude();
  const float strength = distance <= 4.f ? 1.f : 1.f - CMath::Clamp(0.f, (distance - 4.f) * 0.125f, 1.f);
  const CVector3f way = (-direction).AsNormalizedOrZero();
  const CGameCamera* const camera = mgr.GetDisplayManager()->GetCameraManager()->GetCurrentCamera(mgr);
  mScreenShake.Start(0.3f, 0.27f, ToCamera(*camera, way) * strength);
}

void CCameraShakerManager::SetAccumulatorStrategy(uint accumulator, EAccumulatorStrategy strategy) {
  if (accumulator < 2) {
    mAccumulators[accumulator].mStrategy = strategy;
  }
}

void CCameraShakerManager::SetCurrentAccumulatorIndex(uint accumulator) {
  if (accumulator < 2) {
    mCurrentAccumulator = accumulator;
  }
}
