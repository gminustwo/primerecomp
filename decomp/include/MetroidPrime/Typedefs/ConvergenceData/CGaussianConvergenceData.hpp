#pragma once

#include "MetroidPrime/ScriptLoader/SLdrGaussianConvergenceData.hpp"
#include "MetroidPrime/Typedefs/ConvergenceData/IConvergenceData.hpp"

class CGaussianConvergenceData : public IConvergenceData {
public:
  CGaussianConvergenceData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CGaussianConvergenceData() override;

  TYPEDEF_CLASS(GaussianConvergenceData);

  CConvergence* CreateConvergence() const override;

private:
  const SLdrGaussianConvergenceData& GetData() const {
    return static_cast< const SLdrGaussianConvergenceData& >(*mProperties);
  }
};
CHECK_SIZEOF(CGaussianConvergenceData, 0x18);
