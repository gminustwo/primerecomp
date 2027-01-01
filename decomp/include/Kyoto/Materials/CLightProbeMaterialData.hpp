#pragma once

#include "Kyoto/Graphics/NLightProbe.hpp"
#include "Kyoto/Materials/CMaterialData.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// The light around the thing that is drawn, for the shader. The names of the fields are guesses.
class CLightProbeMaterialData : public CMaterialData {
public:
  CLightProbeMaterialData(EMaterialDataId id);
  CLightProbeMaterialData(EMaterialDataId id, const NLightProbe::SProbeNonlinear& probe);
  ~CLightProbeMaterialData() override;

private:
  rstl::vector< NLightProbe::SProbeNonlinearGPU > mProbes;
  bool x20_;
};
CHECK_SIZEOF(CLightProbeMaterialData, 0x28);
