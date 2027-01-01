#pragma once

#include "MetroidPrime/ScriptLoader/SLdrPIDConvergenceData.hpp"
#include "MetroidPrime/Typedefs/ConvergenceData/IConvergenceData.hpp"

class CPIDConvergenceData : public IConvergenceData {
public:
  CPIDConvergenceData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CPIDConvergenceData() override;

  TYPEDEF_CLASS(PIDConvergenceData);

  CConvergence* CreateConvergence() const override;

private:
  const SLdrPIDConvergenceData& GetData() const { return static_cast< const SLdrPIDConvergenceData& >(*mProperties); }
};
CHECK_SIZEOF(CPIDConvergenceData, 0x18);
