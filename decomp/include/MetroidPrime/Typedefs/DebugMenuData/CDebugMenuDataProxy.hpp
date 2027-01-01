#pragma once

#include "MetroidPrime/ScriptLoader/SLdrDebugMenuDataProxy.hpp"
#include "MetroidPrime/Typedefs/DebugMenuData/IDebugMenuData.hpp"

class CDebugMenuDataProxy : public IDebugMenuData {
public:
  CDebugMenuDataProxy(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CDebugMenuDataProxy() override;

  TYPEDEF_CLASS(DebugMenuDataProxy);

  void FillDebugDefaultData(const rstl::string& parent, rstl::vector< CDebugMenuItem* >& items) const override;

private:
  const SLdrDebugMenuDataProxy& GetData() const { return static_cast< const SLdrDebugMenuDataProxy& >(*mProperties); }
};
CHECK_SIZEOF(CDebugMenuDataProxy, 0x18);
