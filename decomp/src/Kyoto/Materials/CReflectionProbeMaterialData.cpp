#include "Kyoto/Materials/CReflectionProbeMaterialData.hpp"

SReflectionProbeDataPOD::SReflectionProbeDataPOD() : x0_(0.0f), x4_(0.0f), x8_(1.0f), xc_(1.0f) {}

CReflectionProbeMaterialData::CReflectionProbeMaterialData(
    EMaterialDataId id, const rstl::ncrc_ptr< CGraphicsTextureToken >& brdf,
    const SReflectionProbeDataPOD& params)
: CMaterialData(id, kMDT_CPLX), mBRDF(brdf), mParams(params) {}
