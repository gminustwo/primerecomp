#pragma once

#include "MetroidPrime/ScriptLoader/SLdrDebugMenuDataBool.hpp"
#include "MetroidPrime/Typedefs/DebugMenuData/IDebugMenuData.hpp"

class CDebugMenuDataBool : public IDebugMenuData {
public:
  CDebugMenuDataBool(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CDebugMenuDataBool() override;

  TYPEDEF_CLASS(DebugMenuDataBool);

  void FillDebugDefaultData(const rstl::string& parent, rstl::vector< CDebugMenuItem* >& items) const override;

private:
  const SLdrDebugMenuDataBool& GetData() const { return static_cast< const SLdrDebugMenuDataBool& >(*mProperties); }
};
CHECK_SIZEOF(CDebugMenuDataBool, 0x18);
