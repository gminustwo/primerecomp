#include "Kyoto/Graphics/CReflectionProbe.hpp"

#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Math/CMath.hpp"

CReflectionProbe::CReflectionProbe(rstl::optional_object< CMaterialTextureTokenData >&& cubeMap,
                                   const CVector3f& capturePosition, int priority, const CAABox& bounds, float padding,
                                   float intensity, float intensityMin, float intensityMax, const CObjectId& id)
: mCubeMap(rstl::move(cubeMap))
, mCubeMapPtr(nullptr)
, mCapturePosition(capturePosition)
, mInfluencePriority(priority)
, mInfluenceBounds(bounds)
, mInfluenceBoundsPadded(bounds.MakePaddedAABox(CVector3f(padding, padding, padding)))
, x158_(0)
, mIntensity(intensity)
, mIntensityMin(intensityMin)
, mIntensityMax(intensityMax)
, mId(id) {
  if (mCubeMap.valid()) {
    mCubeMapPtr = &*mCubeMap;
  }
}

bool CReflectionProbe::IsReflectionProbeReady() const {
  return mCubeMapPtr != nullptr && mCubeMapPtr->IsReady() && mCubeMapPtr->GetTexture() != nullptr;
}

bool CReflectionProbe::IsReflectionCubeMapReady() const {
  return mCubeMapPtr != nullptr && mCubeMapPtr->IsReady() && mCubeMapPtr->GetTexture() != nullptr;
}

CMaterialTextureData* CReflectionProbe::ReflectionCubeMapMtrlDataPtr() { return mCubeMapPtr; }

const CMaterialTextureData* CReflectionProbe::GetReflectionCubeMapMtrlDataPtr() const { return mCubeMapPtr; }

rstl::ncrc_ptr< CGraphicsTextureToken >& CReflectionProbe::ResolveReflectionCubeMapMipTextureViewPtr(uchar mipLevel) {
  if (mMipTextureViews.empty()) {
    BuildReflectionCubeMapMipTextureViewPtrs();
  }
  return mMipTextureViews[mipLevel];
}

void CReflectionProbe::BuildReflectionCubeMapMipTextureViewPtrs() {
  if (mCubeMapPtr == nullptr || !mCubeMapPtr->IsReady() || mCubeMapPtr->GetTexture() == nullptr) {
    return;
  }
  mMipTextureViews.clear();
  const CGraphicsTextureToken& texture = *mCubeMapPtr->GetTexture();
  const uchar count = texture.GetMipLevelRange().mCount;
  for (uint i = 0; i < count; ++i) {
    mMipTextureViews.push_back(CGraphicsServerDevice::BuildTextureView(
        texture, kTT_2DArray, texture.GetDepthRange(), STextureViewMipLevelRange(uchar(i), 1)));
  }
}

const CVector3f& CReflectionProbe::GetCapturePosition() const { return mCapturePosition; }

int CReflectionProbe::GetInfluencePriority() const { return mInfluencePriority; }

const CAABox& CReflectionProbe::GetInfluenceBounds() const { return mInfluenceBounds; }

const CAABox& CReflectionProbe::GetInfluenceBoundsPadded() const { return mInfluenceBoundsPadded; }

// How far a coordinate is on its way from one border to the other, from 0 to 1.
static inline float PartOfWay(float value, float from, float to) {
  return CMath::Clamp(0.f, (value - from) / (to - from), 1.f);
}

float CReflectionProbe::CalculatePaddedInfluenceBlend(const CVector3f& position) const {
  const CVector3f& min = mInfluenceBounds.GetMinPoint();
  const CVector3f& max = mInfluenceBounds.GetMaxPoint();
  const CVector3f& paddedMin = mInfluenceBoundsPadded.GetMinPoint();
  const CVector3f& paddedMax = mInfluenceBoundsPadded.GetMaxPoint();
  const float above =
      CMath::FastMax(CMath::FastMax(PartOfWay(position.GetX(), max.GetX(), paddedMax.GetX()),
                                    PartOfWay(position.GetY(), max.GetY(), paddedMax.GetY())),
                     PartOfWay(position.GetZ(), max.GetZ(), paddedMax.GetZ()));
  const float below =
      CMath::FastMax(CMath::FastMax(PartOfWay(position.GetX(), min.GetX(), paddedMin.GetX()),
                                    PartOfWay(position.GetY(), min.GetY(), paddedMin.GetY())),
                     PartOfWay(position.GetZ(), min.GetZ(), paddedMin.GetZ()));
  return 1.f - CMath::FastMax(above, below);
}

float CReflectionProbe::GetProbeIntensity() const { return mIntensity; }

float CReflectionProbe::GetProbeIntensityMin() const { return mIntensityMin; }

float CReflectionProbe::GetProbeIntensityMax() const { return mIntensityMax; }

const CObjectId& CReflectionProbe::GetReflectionProbeId() const { return mId; }

void CReflectionProbe::SetCapturePosition(const CVector3f& position) { mCapturePosition = position; }

void CReflectionProbe::SetProbeIntensity(float intensity) { mIntensity = intensity; }

void CReflectionProbe::SetProbeIntensityMin(float intensity) { mIntensityMin = intensity; }

void CReflectionProbe::SetProbeIntensityMax(float intensity) { mIntensityMax = intensity; }

void CReflectionProbe::SetProbeCubeMapMtrlData(CMaterialTextureTokenData&& cubeMap) {
  mMipTextureViews.clear();
  mCubeMap = rstl::move(cubeMap);
  mCubeMapPtr = &*mCubeMap;
}
