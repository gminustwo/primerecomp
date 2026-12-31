#pragma once

#include "MetroidPrime/ScriptLoader/SLdrDebugMenuDataInt.hpp"
#include "MetroidPrime/Typedefs/DebugMenuData/IDebugMenuData.hpp"

class CDebugMenuDataInt : public IDebugMenuData {
public:
  CDebugMenuDataInt(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CDebugMenuDataInt() override;

  TYPEDEF_CLASS(DebugMenuDataInt);

  void FillDebugDefaultData(const rstl::string& parent, rstl::vector< CDebugMenuItem* >& items) const override;

private:
  const SLdrDebugMenuDataInt& GetData() const { return static_cast< const SLdrDebugMenuDataInt& >(*mProperties); }
};
CHECK_SIZEOF(CDebugMenuDataInt, 0x18);
