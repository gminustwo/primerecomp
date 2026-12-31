#pragma once

#include "Kyoto/Input/CIIRFilter.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

// The last ten values, each with a weight. Nothing in the game makes one.
class CFIRFilter : public IFilter {
public:
  CFIRFilter(EFilterResponse response, uint numSteps, float stepSize);
  ~CFIRFilter() override;

  void SetResponse(EFilterResponse response) override;
  float Update(float value) override;
  float UpdateForceOutput(float value, float output) override;
  void ResetTo(float value) override;

private:
  rstl::reserved_vector< float, 10 > mWeights; // the name is a guess
};
CHECK_SIZEOF(CFIRFilter, 0x78);
