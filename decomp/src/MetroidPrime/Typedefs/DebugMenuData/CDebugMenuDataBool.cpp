#include "MetroidPrime/Typedefs/DebugMenuData/CDebugMenuDataBool.hpp"

#include "MetroidPrime/CGameGlobalObjects.hpp"
#include "MetroidPrime/NScriptingDefaults.hpp"

CDebugMenuDataBool::CDebugMenuDataBool(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IDebugMenuData(properties) {}

CDebugMenuDataBool::~CDebugMenuDataBool() {}

TYPEDEF_CLASS_SOURCE(DebugMenuDataBool, 0x747f07e1)
TYPEDEF_CLASS_BUILDS(DebugMenuDataBool, DebugMenuData)

void CDebugMenuDataBool::FillDebugDefaultData(const rstl::string& parent,
                                              rstl::vector< CDebugMenuItem* >& items) const {
  const rstl::string name = parent.empty() ? GetData().mName : parent + "/" + GetData().mName;
  CGameGlobalObjects::ScriptingDefaultsDataManager().InsertBooleanDefault(name, GetData().mDefault);
}
