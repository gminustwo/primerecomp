#pragma once

#include "MetroidPrime/ScriptLoader/SLdrDebugMenuDataReal.hpp"
#include "MetroidPrime/Typedefs/DebugMenuData/IDebugMenuData.hpp"

class CDebugMenuDataReal : public IDebugMenuData {
public:
  CDebugMenuDataReal(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CDebugMenuDataReal() override;

  TYPEDEF_CLASS(DebugMenuDataReal);

  void FillDebugDefaultData(const rstl::string& parent, rstl::vector< CDebugMenuItem* >& items) const override;

private:
  const SLdrDebugMenuDataReal& GetData() const { return static_cast< const SLdrDebugMenuDataReal& >(*mProperties); }
};
CHECK_SIZEOF(CDebugMenuDataReal, 0x18);
