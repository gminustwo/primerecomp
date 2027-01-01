#pragma once

#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Materials/CMaterialData.hpp"
#include "rstl/ncrc_ptr.hpp"

struct SReflectionProbeDataPOD {
  SReflectionProbeDataPOD();

  float x0_;
  float x4_;
  float x8_;
  float xc_;
};
CHECK_SIZEOF(SReflectionProbeDataPOD, 0x10);

class CReflectionProbeMaterialData : public CMaterialData {
public:
  CReflectionProbeMaterialData(EMaterialDataId id,
                               const rstl::ncrc_ptr< CGraphicsTextureToken >& brdf,
                               const SReflectionProbeDataPOD& params);

  inline const CGraphicsTextureToken* GetBRDFTexture() const { return mBRDF.get(); }
  inline const SReflectionProbeDataPOD& GetParams() const { return mParams; }

private:
  rstl::ncrc_ptr< CGraphicsTextureToken > mBRDF;
  SReflectionProbeDataPOD mParams;
};
CHECK_SIZEOF(CReflectionProbeMaterialData, 0x30);
