#pragma once

#include "MetroidPrime/ScriptLoader/SLdrIDebugMenuData.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"

class CDebugMenuItem;

// An entry of the debug menu that the game's data describes.
class IDebugMenuData : public ITypedefInterface {
public:
  IDebugMenuData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~IDebugMenuData() override;

  TYPEDEF_INTERFACE(DebugMenuData);

  virtual void FillDebugDefaultData(const rstl::string& parent, rstl::vector< CDebugMenuItem* >& items) const = 0;
};
CHECK_SIZEOF(IDebugMenuData, 0x18);
