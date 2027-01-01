#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/Cameras/CCameraShaker.hpp"
#include "MetroidPrime/Cameras/NCameraData.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CStateManager;

// All shakes of the cameras. There are two sets of them; one at a time counts.
class CCameraShakerManager {
public:
  enum EAccumulatorStrategy { // names are guesses
    kAS_Sum,
    kAS_Strongest,
  };
  struct SShakerAccumulator {
    EAccumulatorStrategy mStrategy;
    rstl::reserved_vector< CCameraShaker, 8 > mShakers;
    CVector3f mTranslation;
    CVector2f mRotation;
    float mRumble;
    float mAttenuation; // of all of them together, and never set back

    SShakerAccumulator();
    ~SShakerAccumulator();
  };

  virtual ~CCameraShakerManager() {}

  void Update(CStateManager& mgr, float dt);
  void Reset();
  void EnableCameraShaking(bool enable);
  // The new shake's id, or -1.
  int AddCameraShaker(CStateManager& mgr, const CCameraShakerData& data, uint accumulator);
  void RemoveCameraShaker(int id);
  void SetAccumulatorStrategy(uint accumulator, EAccumulatorStrategy strategy);
  void SetCurrentAccumulatorIndex(uint accumulator);
  CVector3f GetCurrentAccumulatorTranslation() const;
  CVector2f GetCurrentAccumulatorRotation() const;

  // A jolt of the whole picture, for hits. It does nothing: its amplitude is 0.
  void AddScreenShake(CStateManager& mgr, const CVector3f& position, NCameraData::EScreenShakeDirection direction,
                      float amplitude, float duration);
  void AddScreenShake(CStateManager& mgr, const CVector3f& position, const CVector3f& direction);
  CVector3f GetScreenShakeTranslation() const;
  float GetScreenShakeAmplitude() const;

  rstl::single_ptr< ISlot > ConnectLatestCameraShakeCallback(
      TFunctorR< void, CStateManager&, const CVector3f&, const CVector2f&, const float > callback);

private:
  // The names here are guesses.
  struct SScreenShake {
    float mTime = -1.f; // below 0 there is none
    float mDuration = 0.2f;
    float mAmplitude = 0.2f;
    int mFrame = -1; // 0 to 3, over and over
    CVector3f mDirection = CVector3f::skForwardVector;

    inline void Start(float amplitude, float duration, const CVector3f& direction) {
      mTime = 0.f;
      mDuration = duration;
      mAmplitude = amplitude;
      mFrame = 0;
      mDirection = direction;
    }
  };

  void StartShakeSFX(CCameraShaker& shaker);
  inline bool IsScreenShakeWeakerThan(float amplitude) const {
    const float current =
        mScreenShake.mTime > 0.f ? mScreenShake.mAmplitude * CCameraShakerManager::GetScreenShakeAmplitude() : 0.f;
    return mScreenShake.mTime < 0.f || current < amplitude;
  }

  rstl::reserved_vector< SShakerAccumulator, 2 > mAccumulators{2};
  uint mCurrentAccumulator = 0;
  int mNextId = 0;
  float mRumbleTime = 0.f;
  TUniqueId mRumbleEmitterId = kInvalidUniqueId;
  TUniqueId mRumbleSenderId = kInvalidUniqueId;
  bool mEnabled = true;
  bool mRumblePending = false;
  bool mRumbleStarted = false;
  SScreenShake mScreenShake;
  TSignalR< void, CStateManager&, const CVector3f&, const CVector2f&, const float > mLatestShakeSignal;

  friend struct SCameraShakerManagerLayout;
};
CHECK_SIZEOF(CCameraShakerManager::SShakerAccumulator, 0x1230);
CHECK_SIZEOF(CCameraShakerManager, 0x24d0);

struct SCameraShakerManagerLayout {
  CHECK_OFFSETOF(CCameraShakerManager, mCurrentAccumulator, 0x2470);
  CHECK_OFFSETOF(CCameraShakerManager, mEnabled, 0x2484);
  CHECK_OFFSETOF(CCameraShakerManager, mScreenShake, 0x2488);
  CHECK_OFFSETOF(CCameraShakerManager, mLatestShakeSignal, 0x24a8);
};
