#pragma once

#include "MetroidPrime/ScriptLoader/SLdrDebugMenuDataMenu.hpp"
#include "MetroidPrime/Typedefs/DebugMenuData/IDebugMenuData.hpp"

class CDebugMenuDataMenu : public IDebugMenuData {
public:
  CDebugMenuDataMenu(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CDebugMenuDataMenu() override;

  TYPEDEF_CLASS(DebugMenuDataMenu);

  void FillDebugDefaultData(const rstl::string& parent, rstl::vector< CDebugMenuItem* >& items) const override;

private:
  const SLdrDebugMenuDataMenu& GetData() const { return static_cast< const SLdrDebugMenuDataMenu& >(*mProperties); }
};
CHECK_SIZEOF(CDebugMenuDataMenu, 0x18);
