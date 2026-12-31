#include "MetroidPrime/Typedefs/DebugMenuData/CDebugMenuDataProxy.hpp"

#include "MetroidPrime/CGameGlobalObjects.hpp"
#include "MetroidPrime/NScriptingDefaults.hpp"

CDebugMenuDataProxy::CDebugMenuDataProxy(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IDebugMenuData(properties) {}

CDebugMenuDataProxy::~CDebugMenuDataProxy() {}

TYPEDEF_CLASS_SOURCE(DebugMenuDataProxy, 0xd6c19911)
TYPEDEF_CLASS_BUILDS(DebugMenuDataProxy, DebugMenuData)

void CDebugMenuDataProxy::FillDebugDefaultData(const rstl::string& parent,
                                               rstl::vector< CDebugMenuItem* >& items) const {
  const rstl::string name = parent.empty() ? GetData().mName : parent + "/" + GetData().mName;
  CGameGlobalObjects::ScriptingDefaultsDataManager().InsertProxy(name, GetData().x20_, items);
}
