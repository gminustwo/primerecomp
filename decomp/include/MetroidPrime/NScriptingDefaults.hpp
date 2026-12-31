#pragma once

#include "Kyoto/CDataEnumValue.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "rstl/key_value_vector.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CDebugMenuItem;
struct SLdrIDebugMenuData;

// Values that the game's data gives names, for its debug menu.
namespace NScriptingDefaults {
class CDataManager {
public:
  bool GetBooleanDefault(const rstl::string& name) const;
  bool GetBooleanDefault(const CDataEnumValue& id) const;
  bool GetBooleanDefault(uint id) const;
  int GetIntegerDefault(const rstl::string& name) const;
  int GetIntegerDefault(const CDataEnumValue& id) const;
  int GetIntegerDefault(uint id) const;
  float GetRealDefault(const rstl::string& name) const;
  float GetRealDefault(const CDataEnumValue& id) const;
  float GetRealDefault(uint id) const;
  void InsertBooleanDefault(const rstl::string& name, bool value);
  void InsertBooleanDefault(const CDataEnumValue& id, bool value);
  void InsertBooleanDefault(uint id, bool value);
  void InsertIntegerDefault(const rstl::string& name, int value);
  void InsertIntegerDefault(const CDataEnumValue& id, int value);
  void InsertIntegerDefault(uint id, int value);
  void InsertRealDefault(const rstl::string& name, float value);
  void InsertRealDefault(const CDataEnumValue& id, float value);
  void InsertRealDefault(uint id, float value);
  void InsertProxy(const rstl::string& name, const rstl::string& target, rstl::vector< CDebugMenuItem* >& items);
  void InsertProxy(const CDataEnumValue& id, const CDataEnumValue& target, const rstl::string& name,
                   const rstl::string& targetName, rstl::vector< CDebugMenuItem* >& items);
  void InsertProxyUnsafe(const CDataEnumValue& id, const CDataEnumValue& target, const rstl::string& name,
                         const rstl::string& targetName);
  void ResolveProxies(rstl::vector< CDebugMenuItem* >& items);
  void InsertEntries(const TSLdrVector< rstl::rc_ptr< SLdrIDebugMenuData > >& entries,
                     rstl::vector< CDebugMenuItem* >& items);
  void InsertChildEntries(const rstl::string& name, const TSLdrVector< rstl::rc_ptr< SLdrIDebugMenuData > >& entries,
                          rstl::vector< CDebugMenuItem* >& items);

private:
  // One name for another's value. The names are guesses.
  struct SProxy {
    CDataEnumValue mId;
    CDataEnumValue mTarget;
  };

  rstl::key_value_vector< CDataEnumValue, bool > mBooleans;
  rstl::key_value_vector< CDataEnumValue, int > mIntegers;
  rstl::key_value_vector< CDataEnumValue, float > mReals;
  rstl::vector< SProxy > mProxies; // whose target wasn't there yet
  bool mInsertingEntries;          // proxies wait until all are there
};
CHECK_SIZEOF(CDataManager, 0x90);
} // namespace NScriptingDefaults
