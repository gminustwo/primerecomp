#include "MetroidPrime/Typedefs/DebugMenuData/CDebugMenuDataMenu.hpp"

#include "MetroidPrime/CGameGlobalObjects.hpp"
#include "MetroidPrime/NScriptingDefaults.hpp"

CDebugMenuDataMenu::CDebugMenuDataMenu(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IDebugMenuData(properties) {}

CDebugMenuDataMenu::~CDebugMenuDataMenu() {}

TYPEDEF_CLASS_SOURCE(DebugMenuDataMenu, 0x80d8f0d7)
TYPEDEF_CLASS_BUILDS(DebugMenuDataMenu, DebugMenuData)

void CDebugMenuDataMenu::FillDebugDefaultData(const rstl::string& parent,
                                              rstl::vector< CDebugMenuItem* >& items) const {
  const rstl::string name = parent.empty() ? GetData().mName : parent + "/" + GetData().mName;
  CGameGlobalObjects::ScriptingDefaultsDataManager().InsertChildEntries(name, GetData().mEntries, items);
}
