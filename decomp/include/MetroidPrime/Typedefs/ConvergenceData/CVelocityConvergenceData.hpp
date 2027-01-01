#pragma once

#include "MetroidPrime/ScriptLoader/SLdrVelocityConvergenceData.hpp"
#include "MetroidPrime/Typedefs/ConvergenceData/IConvergenceData.hpp"

class CVelocityConvergenceData : public IConvergenceData {
public:
  CVelocityConvergenceData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CVelocityConvergenceData() override;

  TYPEDEF_CLASS(VelocityConvergenceData);

  CConvergence* CreateConvergence() const override;

private:
  const SLdrVelocityConvergenceData& GetData() const {
    return static_cast< const SLdrVelocityConvergenceData& >(*mProperties);
  }
};
CHECK_SIZEOF(CVelocityConvergenceData, 0x18);
