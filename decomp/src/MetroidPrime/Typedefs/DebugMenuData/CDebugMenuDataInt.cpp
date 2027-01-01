#include "MetroidPrime/Typedefs/DebugMenuData/CDebugMenuDataInt.hpp"

#include "MetroidPrime/CGameGlobalObjects.hpp"
#include "MetroidPrime/NScriptingDefaults.hpp"

CDebugMenuDataInt::CDebugMenuDataInt(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IDebugMenuData(properties) {}

CDebugMenuDataInt::~CDebugMenuDataInt() {}

TYPEDEF_CLASS_SOURCE(DebugMenuDataInt, 0x2d75771c)
TYPEDEF_CLASS_BUILDS(DebugMenuDataInt, DebugMenuData)

void CDebugMenuDataInt::FillDebugDefaultData(const rstl::string& parent, rstl::vector< CDebugMenuItem* >& items) const {
  const rstl::string name = parent.empty() ? GetData().mName : parent + "/" + GetData().mName;
  CGameGlobalObjects::ScriptingDefaultsDataManager().InsertIntegerDefault(name, GetData().mDefault);
}
