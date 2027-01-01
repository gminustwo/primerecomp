#include "MetroidPrime/Cameras/CCameraShaker.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"

CCameraShaker::CCameraShaker(int id, CCameraShakerData&& data)
: mData(rstl::move(data)), mId(id), mTime(0.f), mSoundHandle(CAudioHandle::NullHandle()) {}

CCameraShakerData::SShake CCameraShaker::GenerateShake(CStateManager& mgr) const {
  CCameraShakerData::SShake shake = mData.EvaluateShake(mTime);
  if (mData.Is(CCameraShakerData::kF_Positional) && !(__builtin_fabsf(mData.GetRadius()) < 0.00001f)) {
    const float attenuation = GetAttenuation(mgr, mData);
    shake.mMotion = shake.mMotion * attenuation;
    shake.mRumble = shake.mRumble * attenuation;
  }
  return shake;
}

float CCameraShaker::GetAttenuation(CStateManager& mgr) const { return GetAttenuation(mgr, mData); }

float CCameraShaker::GetAttenuation(CStateManager& mgr, const CCameraShakerData& data) {
  const CEntityGOC* const player = mgr.GameData()->GetPlayer();
  if (player == nullptr) {
    return 0.f;
  }
  const float distance = (data.GetPosition() - player->Placement().mTranslation).Magnitude();
  return 1.f - CMath::Clamp(0.f, distance * FastReciprocalF(data.GetRadius()), 1.f);
}
