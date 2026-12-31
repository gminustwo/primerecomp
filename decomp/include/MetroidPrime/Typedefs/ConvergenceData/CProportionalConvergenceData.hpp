#pragma once

#include "MetroidPrime/ScriptLoader/SLdrProportionalConvergenceData.hpp"
#include "MetroidPrime/Typedefs/ConvergenceData/IConvergenceData.hpp"

class CProportionalConvergenceData : public IConvergenceData {
public:
  CProportionalConvergenceData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CProportionalConvergenceData() override;

  TYPEDEF_CLASS(ProportionalConvergenceData);

  CConvergence* CreateConvergence() const override;

private:
  const SLdrProportionalConvergenceData& GetData() const {
    return static_cast< const SLdrProportionalConvergenceData& >(*mProperties);
  }
};
CHECK_SIZEOF(CProportionalConvergenceData, 0x18);
