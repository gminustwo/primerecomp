#include "MetroidPrime/CProceduralAnimManager.hpp"

#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CProceduralAnimationInfo.hpp"

static const float skDefaultReturnSpeed = 20.f; // the name is a guess

CProceduralAnimManager::CProceduralAnimManager()
: mOffset(CVector3f::skZeroVector), mState(kS_Idle), mReturnSpeed(skDefaultReturnSpeed) {}

void CProceduralAnimManager::Update(const CTransform4f& xf, CChar& character, const CProceduralAnimationInfo& info,
                                    float dt) {
  switch (info.GetMode()) {
  case CProceduralAnimationInfo::kM_None: {
    if (mState != kS_Active) {
      character.ResetCharToLocal();
      return;
    }
    const CVector3f delta = CVector3f::skZeroVector - mOffset;
    const float distance = delta.Magnitude();
    const float step = mReturnSpeed * dt;
    if (step < distance) {
      mOffset += step * delta * (1.f / distance);
    } else {
      mOffset = CVector3f::skZeroVector;
      mState = kS_Idle;
    }
    break;
  }
  case CProceduralAnimationInfo::kM_Clear:
    mOffset = CVector3f::skZeroVector;
    mReturnSpeed = skDefaultReturnSpeed;
    mState = kS_Active;
    return;
  case CProceduralAnimationInfo::kM_Snap:
    mOffset = info.GetOffset();
    mReturnSpeed = skDefaultReturnSpeed;
    mState = kS_Active;
    break;
  default: {
    const CVector3f delta = info.GetOffset() - mOffset;
    const float distance = delta.Magnitude();
    const float step = info.GetSpeed() * dt;
    if (step < distance) {
      mOffset += step * delta * (1.f / distance);
    } else {
      mOffset = info.GetOffset();
    }
    mReturnSpeed = info.GetReturnSpeed();
    mState = kS_Active;
    break;
  }
  }
  CTransform4f moved(xf);
  moved.AddTranslation(mOffset);
  character.SetCharToLocalForTarget(moved);
}
