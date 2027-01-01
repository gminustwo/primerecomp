#include "MetroidPrime/Typedefs/CameraDataInput/CControllerCameraDataInput.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/TOptionalToken.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/NEntityUtils.hpp"

// The names of these two are guesses.
static inline void stop_sound(CAudioHandle& handle) {
  if (handle.IsValid()) {
    handle.Stop();
    handle.SetNull();
  }
}

static inline void play_sound(const CGameCamera& camera, const CAudioSoundEffect& sound,
                              CAudioHandle& handle, float volume) {
  if (!handle.IsValid() || !handle.IsPlaying()) {
    handle = NEntityUtils::Play2DSound(camera, sound, 1.f);
  }
  handle.SetVolume(volume);
}

CControllerCameraDataInput::CControllerCameraDataInput(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICameraDataInput(properties)
, mValue(GetData().mInitialValue) {}

CControllerCameraDataInput::~CControllerCameraDataInput() {}

void CControllerCameraDataInput::Initialize(const CStateManager& mgr, const CGameCamera& camera) {
  const CObjectId* area = &camera.GetAreaAssetId();
  const CGameObjectComponent* hint =
      mgr.GetObjectManager().GetComponentById(camera.GetCameraHintId());
  if (hint != nullptr && hint->EntityGOC() != nullptr) {
    area = &hint->EntityGOC()->GetAreaAssetId();
  }
  mIncreaseSound = TOptionalToken< CAudioSoundEffect >::GetObjLocked(
      *gpResourceStore, GetData().mIncreaseSound, *area);
  mDecreaseSound = TOptionalToken< CAudioSoundEffect >::GetObjLocked(
      *gpResourceStore, GetData().mDecreaseSound, *area);
}

float CControllerCameraDataInput::ResetValue(const CStateManager& mgr, const CGameCamera& camera,
                                             const SCameraState& state) {
  mValue = GetData().mInitialValue;
  stop_sound(mIncreaseSoundHandle);
  stop_sound(mDecreaseSoundHandle);
  return GetValue();
}

float CControllerCameraDataInput::ComputeValue(const CStateManager& mgr, const CGameCamera& camera,
                                               const SCameraState& state, float dt) {
  const float last = mValue;
  float input = 0.f;
  float increase = 0.f;
  float decrease = 0.f;
  if (uint(camera.GetPlayerIndex() + 1) < 2) {
    const float analog = mgr.GetCommandFrame().GetAnalogInput(
        GetData().mCommand, mgr.GetFinalInput(), CCommandFrame::kFM_Filtered);
    input += analog;
    increase = analog > 0.f ? analog : 0.f;
    decrease = -analog > 0.f ? -analog : 0.f;
  }
  const SLdrControllerCameraDataInput& data = GetData();
  const float value = mValue + CMath::Clamp(-1.f, input, 1.f) * dt * data.mSpeed;
  if (data.mWrap) {
    mValue = value;
    while (mValue > 1.f) {
      mValue -= 2.f;
    }
    while (mValue < -1.f) {
      mValue += 2.f;
    }
  } else {
    mValue = CMath::Clamp(-1.f, value, 1.f);
  }

  bool playIncrease = false;
  bool playDecrease = false;
  float volume = 0.f;
  if (mValue != last) {
    const bool hasIncrease = data.mIncreaseSound != gkInvalidAssetId;
    if (hasIncrease && data.mIncreaseSound == data.mDecreaseSound) {
      playIncrease = true;
      volume = increase > decrease ? increase : decrease;
    } else if (value > last && hasIncrease) {
      playIncrease = true;
      volume = increase;
    } else if (value < last && data.mDecreaseSound != gkInvalidAssetId) {
      playDecrease = true;
      volume = decrease;
    }
    volume = CMath::Clamp(0.f, volume, 1.f);
  }
  if (playIncrease) {
    if (mIncreaseSound.valid()) {
      play_sound(camera, ***mIncreaseSound, mIncreaseSoundHandle, volume);
    }
  } else {
    stop_sound(mIncreaseSoundHandle);
  }
  if (playDecrease) {
    if (mDecreaseSound.valid()) {
      play_sound(camera, ***mDecreaseSound, mDecreaseSoundHandle, volume);
    }
  } else {
    stop_sound(mDecreaseSoundHandle);
  }
  return GetValue();
}

float CControllerCameraDataInput::GetValue() const { return mValue; }

void CControllerCameraDataInput::Cleanup(const CStateManager& mgr) {
  stop_sound(mIncreaseSoundHandle);
  stop_sound(mDecreaseSoundHandle);
}

TYPEDEF_CLASS_SOURCE(ControllerCameraDataInput, 0xc79ba739)
TYPEDEF_CLASS_BUILDS(ControllerCameraDataInput, CameraDataInput)
