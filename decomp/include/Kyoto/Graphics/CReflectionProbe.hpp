#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Materials/CMaterialTextureTokenData.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"

// What the surroundings look like from one place, for the shiny things near it.
class CReflectionProbe {
public:
  CReflectionProbe(rstl::optional_object< CMaterialTextureTokenData >&& cubeMap, const CVector3f& capturePosition,
                   int priority, const CAABox& bounds, float padding, float intensity, float intensityMin,
                   float intensityMax, const CObjectId& id);

  bool IsReflectionProbeReady() const;
  bool IsReflectionCubeMapReady() const;
  CMaterialTextureData* ReflectionCubeMapMtrlDataPtr();
  const CMaterialTextureData* GetReflectionCubeMapMtrlDataPtr() const;
  rstl::ncrc_ptr< CGraphicsTextureToken >& ResolveReflectionCubeMapMipTextureViewPtr(uchar mipLevel);
  void BuildReflectionCubeMapMipTextureViewPtrs();

  const CVector3f& GetCapturePosition() const;
  int GetInfluencePriority() const;
  const CAABox& GetInfluenceBounds() const;
  const CAABox& GetInfluenceBoundsPadded() const;
  float CalculatePaddedInfluenceBlend(const CVector3f& position) const; // 1 inside the bounds, 0 outside the padded ones
  float GetProbeIntensity() const;
  float GetProbeIntensityMin() const;
  float GetProbeIntensityMax() const;
  const CObjectId& GetReflectionProbeId() const;

  void SetCapturePosition(const CVector3f& position);
  void SetProbeIntensity(float intensity);
  void SetProbeIntensityMin(float intensity);
  void SetProbeIntensityMax(float intensity);
  void SetProbeCubeMapMtrlData(CMaterialTextureTokenData&& cubeMap);

private:
  rstl::optional_object< CMaterialTextureTokenData > mCubeMap;
  CMaterialTextureData* mCubeMapPtr; // the one above, or none
  rstl::reserved_vector< rstl::ncrc_ptr< CGraphicsTextureToken >, 10 > mMipTextureViews;
  CVector3f mCapturePosition;
  int mInfluencePriority;
  CAABox mInfluenceBounds;
  CAABox mInfluenceBoundsPadded;
  int x158_;
  float mIntensity;
  float mIntensityMin;
  float mIntensityMax;
  CObjectId mId;
};
CHECK_SIZEOF(CReflectionProbe, 0x178);
