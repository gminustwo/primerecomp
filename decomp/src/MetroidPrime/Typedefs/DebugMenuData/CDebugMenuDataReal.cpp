#include "MetroidPrime/Typedefs/DebugMenuData/CDebugMenuDataReal.hpp"

#include "MetroidPrime/CGameGlobalObjects.hpp"
#include "MetroidPrime/NScriptingDefaults.hpp"

CDebugMenuDataReal::CDebugMenuDataReal(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IDebugMenuData(properties) {}

CDebugMenuDataReal::~CDebugMenuDataReal() {}

TYPEDEF_CLASS_SOURCE(DebugMenuDataReal, 0xb1d91b9f)
TYPEDEF_CLASS_BUILDS(DebugMenuDataReal, DebugMenuData)

void CDebugMenuDataReal::FillDebugDefaultData(const rstl::string& parent,
                                              rstl::vector< CDebugMenuItem* >& items) const {
  const rstl::string name = parent.empty() ? GetData().mName : parent + "/" + GetData().mName;
  CGameGlobalObjects::ScriptingDefaultsDataManager().InsertRealDefault(name, GetData().mDefault);
}
