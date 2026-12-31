#pragma once

#include "Kyoto/Materials/CMaterialData.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "Kyoto/Math/CVector4i.hpp"
#include "rstl/vector.hpp"

// For sorting the lights into the view's clusters: in one or two groups at a time.
class CClusteredCullMaterialData : public CMaterialData {
public:
  enum EMode { kM_Raster };
  typedef rstl::vector< CVector4f > TVectors;

  CClusteredCullMaterialData(EMaterialDataId id, EMode mode);
  ~CClusteredCullMaterialData() override;

  inline EMode GetMode() const { return mMode; }
  inline int GetChannelCount() const { return mChannelCount; }
  inline const CVector4i& GetParams() const { return mParams; }
  inline void SetChannelCount(int count) { mChannelCount = count; }
  inline void SetParams(const CVector4i& params) { mParams = params; }
  inline void SetLightSpheres(int channel, TVectors&& spheres) { mLightSpheres[channel] = rstl::move(spheres); }
  inline void SetCullPlanesX(TVectors&& planes) { mCullPlanesX = rstl::move(planes); }
  inline void SetCullPlanesY(TVectors&& planes) { mCullPlanesY = rstl::move(planes); }
  inline void SetCullPlanesZ(TVectors&& planes) { mCullPlanesZ = rstl::move(planes); }
  inline const TVectors& GetLightSpheres(int channel) const { return mLightSpheres[channel]; }
  inline const TVectors& GetCullPlanesX() const { return mCullPlanesX; }
  inline const TVectors& GetCullPlanesY() const { return mCullPlanesY; }
  inline const TVectors& GetCullPlanesZ() const { return mCullPlanesZ; }

private:
  EMode mMode;
  int mChannelCount;
  CVector4i mParams;
  TVectors mLightSpheres[2];
  TVectors mCullPlanesX;
  TVectors mCullPlanesY;
  TVectors mCullPlanesZ;
};
CHECK_SIZEOF(CClusteredCullMaterialData, 0x78);
