#pragma once

#include "MetroidPrime/ScriptLoader/SLdrSpringConvergenceData.hpp"
#include "MetroidPrime/Typedefs/ConvergenceData/IConvergenceData.hpp"

class CSpringConvergenceData : public IConvergenceData {
public:
  CSpringConvergenceData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CSpringConvergenceData() override;

  TYPEDEF_CLASS(SpringConvergenceData);

  CConvergence* CreateConvergence() const override;

private:
  const SLdrSpringConvergenceData& GetData() const {
    return static_cast< const SLdrSpringConvergenceData& >(*mProperties);
  }
};
CHECK_SIZEOF(CSpringConvergenceData, 0x18);
