#include "Kyoto/Particles/NEvaluator.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Particles/CParticleExternalData.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "Kyoto/Particles/IElement.hpp"

namespace NEvaluator {

SAddVarAddress::SAddVarAddress()
: mPlace(0), mId(0), mType(0), mContext(0), mHasPlace(0), mHasId(0), x31_(0) {}

SAddVarAddress::SAddVarAddress(EVarContext context, EValueType type, int id)
: mPlace(0), mId(id), mType(type), mContext(context), mHasPlace(0), mHasId(1), x31_(0) {}

bool SAddVarAddress::MatchRef(const SAddVarAddress& other) const {
  return mType == other.mType && mContext == other.mContext && mHasId && other.mHasId &&
         mId == other.mId;
}

const SAddVarAddress& SAddVarAddress::Invalid() {
  static const SAddVarAddress sInvalid;
  return sInvalid;
}

void CVarContextTime::UpdateLifetimeTweenValues(int time) {
  float percent;
  if (mLifetime == 0x1000000) {
    mFraction = 0.f;
    percent = 0.f;
  } else {
    const float lifetime = mLifetime == 0 ? 1.f : mLifetimeReal;
    float fraction = float(time) * FastReciprocalF(lifetime);
    fraction = CMath::FastFSel(0.f - fraction, 0.f, fraction);
    fraction = CMath::FastFSel(fraction - 1.f, 1.f, fraction);
    mFraction = fraction;
    percent = fraction * 100.f;
  }
  mPercent = int(percent);
  mPercentRemainder = percent - float(mPercent);
}

int CVarContextTime::GetAnimTime(bool loop, int start, int end) const {
  const int last = end - 1;
  if (loop) {
    return mTime < last ? mTime : (mTime - start) % (last - start) + start;
  }
  return mTime < last ? mTime : last;
}

CVarContextSwooshTime::CVarContextSwooshTime()
: mNodeCount(0.f), mFirstNode(0), mPercent(0), mPercentRemainder(0.f) {}

void CVarContextSwooshTime::UpdateSwooshNodeLifetimeTweenValues(int node) {
  if (mNodeCount > 1.f) {
    const float percent = float(node - mFirstNode) / (mNodeCount - 1.f) * 100.f;
    mPercent = int(percent);
    mPercentRemainder = percent - float(mPercent);
  } else if (mNodeCount > 0.f) {
    mPercent = 0;
    mPercentRemainder = 0.f;
  }
}

CVarContext::CVarContext(CParticleGen* system, float* vars, const CParticleExternalData* external,
                         CRandom16& random)
: mSystem(system)
, mRandom(&random)
, mVars{vars, const_cast< float* >(reinterpret_cast< const float* >(external)), nullptr, nullptr,
        nullptr}
, mParticle(nullptr)
, mRenderData(nullptr)
, mParent(nullptr)
, mTimes{}
, mSwooshTime(nullptr)
, xa0_(false) {
  if (system != nullptr) {
    system->mVarContext = this;
    CParticleGen* const parent = system->GetParent();
    if (parent != nullptr && parent->IsCParticleGen()) {
      mParent = parent->mVarContext;
    }
  }
}

CVarContext::~CVarContext() {
  if (mSystem != nullptr) {
    mSystem->mVarContext = nullptr;
  }
}

const IParticleChar* CVarContext::GetAnimContext() const {
  const CParticleExternalData* const external = mSystem->mExternalData.get();
  return external != nullptr ? external->mAnimContext : nullptr;
}

const CActorInfoProxy* CVarContext::GetActorInfoProxy() const {
  const CParticleExternalData* const external = mSystem->mExternalData.get();
  return external != nullptr ? external->mActorInfoProxy : nullptr;
}

} // namespace NEvaluator

const float SUVTransform::skUvTransformDefaults[5] = {0.f, 0.f, 1.f, 1.f, 0.f};
const SUVTransform SUVTransform::skDefaultInstance = {0.f, 0.f, 1.f, 1.f, 0.f, true};

void SUVTransform::GetTransform(CTransform4f& xf) const {
  const CTransform4f toMiddle = CTransform4f::Translate(CVector3f(0.5f, 0.5f, 0.f));
  xf = toMiddle * CTransform4f::RotateZ(CRelAngle::FromDegrees(mRotation)) *
       CTransform4f::Translate(CVector3f(-0.5f, -0.5f, 0.f)) *
       CTransform4f::Scale(CVector3f(mScaleX, mScaleY, 1.f)) *
       CTransform4f::Translate(CVector3f(mOffsetX, mOffsetY, 0.f));
}

bool CActorInfoProxy::GetSurfaceInfo(const CVector3f& position, CVector3f& point,
                                     CVector3f& normal, bool flag) const {
  return mGetSurfaceInfo != nullptr && mGetSurfaceInfo(mOwner, position, point, normal, flag);
}

bool CActorInfoProxy::GetMIDIBeatInfo(signed char channel, float& time, bool& before) const {
  return mGetMIDIBeatInfo != nullptr && mGetMIDIBeatInfo(mOwner, channel, time, before);
}

bool CActorInfoProxy::GetWaterVolumeInfo(const CVector3f& position, CVector3f& surface,
                                         CColor4f16& color) const {
  return mGetWaterVolumeInfo != nullptr && mGetWaterVolumeInfo(mOwner, position, surface, color);
}

int CActorInfoProxy::GetStateManagerId(const NEvaluator::CVarContext& ctx) const {
  return mGetStateManagerId != nullptr ? mGetStateManagerId(mOwner) : 1;
}
