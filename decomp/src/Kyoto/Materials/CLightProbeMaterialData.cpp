#include "Kyoto/Materials/CLightProbeMaterialData.hpp"

CLightProbeMaterialData::CLightProbeMaterialData(EMaterialDataId id) : CMaterialData(id, kMDT_CPLX), x20_(true) {}

CLightProbeMaterialData::CLightProbeMaterialData(EMaterialDataId id, const NLightProbe::SProbeNonlinear& probe)
: CMaterialData(id, kMDT_CPLX), mProbes(1, NLightProbe::build_probe_gpu(probe)), x20_(true) {}

CLightProbeMaterialData::~CLightProbeMaterialData() {}
