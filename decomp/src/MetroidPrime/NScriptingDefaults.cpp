#include "MetroidPrime/NScriptingDefaults.hpp"

#include "Kyoto/CCRC32.hpp"
#include "MetroidPrime/Typedefs/DebugMenuData/IDebugMenuData.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/reserve_more.hpp"

namespace NScriptingDefaults {
// The game inlines these four; the names are guesses.
static inline CDataEnumValue IdOf(const rstl::string& name) {
  return CDataEnumValue(CCRC32::CalculateOnString(name.data(), 0xffffffff));
}
static inline CDataEnumValue IdOf(uint id) { return CDataEnumValue(id, CObjectId::Invalid()); }

template < typename T >
static inline T Find(const rstl::key_value_vector< CDataEnumValue, T >& values, const CDataEnumValue& id) {
  const T* value = values.find_sorted(id);
  return value ? *value : T(0);
}

template < typename T >
static inline void Insert(rstl::key_value_vector< CDataEnumValue, T >& values, const CDataEnumValue& id, const T& value) {
  if (T* found = values.find_sorted(id)) {
    *found = value;
  } else {
    rstl::reserve_more(values, 1);
    values.insert_sorted(id, value);
  }
}

bool CDataManager::GetBooleanDefault(const rstl::string& name) const { return Find(mBooleans, IdOf(name)); }
bool CDataManager::GetBooleanDefault(const CDataEnumValue& id) const { return Find(mBooleans, id); }
bool CDataManager::GetBooleanDefault(uint id) const { return Find(mBooleans, IdOf(id)); }
int CDataManager::GetIntegerDefault(const rstl::string& name) const { return Find(mIntegers, IdOf(name)); }
int CDataManager::GetIntegerDefault(const CDataEnumValue& id) const { return Find(mIntegers, id); }
int CDataManager::GetIntegerDefault(uint id) const { return Find(mIntegers, IdOf(id)); }
float CDataManager::GetRealDefault(const rstl::string& name) const { return Find(mReals, IdOf(name)); }
float CDataManager::GetRealDefault(const CDataEnumValue& id) const { return Find(mReals, id); }
float CDataManager::GetRealDefault(uint id) const { return Find(mReals, IdOf(id)); }

void CDataManager::InsertEntries(const TSLdrVector< rstl::rc_ptr< SLdrIDebugMenuData > >& entries,
                                 rstl::vector< CDebugMenuItem* >& items) {
  mInsertingEntries = true;
  InsertChildEntries(rstl::string_l(""), entries, items);
  ResolveProxies(items);
}

void CDataManager::InsertChildEntries(const rstl::string& name,
                                      const TSLdrVector< rstl::rc_ptr< SLdrIDebugMenuData > >& entries,
                                      rstl::vector< CDebugMenuItem* >& items) {
  for (const rstl::rc_ptr< SLdrIDebugMenuData >& entry : entries) {
    if (entry) {
      const rstl::auto_ptr< IDebugMenuData > data = IDebugMenuData::BuildFromScriptData(entry);
      data->FillDebugDefaultData(name, items);
    }
  }
}

void CDataManager::ResolveProxies(rstl::vector< CDebugMenuItem* >& items) {
  mInsertingEntries = false;
  int attempts = mProxies.size();
  rstl::vector< SProxy > unresolved;
  while (!mProxies.empty()) {
    unresolved.clear();
    for (const SProxy& proxy : mProxies) {
      const bool* boolean = mBooleans.find_sorted(proxy.mTarget);
      const int* integer = mIntegers.find_sorted(proxy.mTarget);
      const float* real = mReals.find_sorted(proxy.mTarget);
      if (boolean) {
        InsertBooleanDefault(proxy.mId, *boolean);
      } else if (integer) {
        InsertBooleanDefault(proxy.mId, *integer != 0); // not an integer, in the game either
      } else if (real) {
        InsertRealDefault(proxy.mId, *real);
      } else {
        rstl::vector< SProxy >::const_iterator it = mProxies.begin();
        while (it != mProxies.end() && !(proxy.mTarget == it->mId)) {
          ++it;
        }
        if (attempts > 0 && it != mProxies.end()) { // it may come with another one
          unresolved.reserve(mProxies.size());
          unresolved.push_back(proxy);
        }
      }
    }
    mProxies.swap(unresolved);
    attempts = unresolved.size() > mProxies.size() ? rstl::min_val(attempts - 1, mProxies.size()) : 0;
  }
}

void CDataManager::InsertBooleanDefault(const rstl::string& name, bool value) { InsertBooleanDefault(IdOf(name), value); }
void CDataManager::InsertBooleanDefault(const CDataEnumValue& id, bool value) { Insert(mBooleans, id, value); }
void CDataManager::InsertBooleanDefault(uint id, bool value) { InsertBooleanDefault(IdOf(id), value); }
void CDataManager::InsertIntegerDefault(const rstl::string& name, int value) { InsertIntegerDefault(IdOf(name), value); }
void CDataManager::InsertIntegerDefault(const CDataEnumValue& id, int value) { Insert(mIntegers, id, value); }
void CDataManager::InsertIntegerDefault(uint id, int value) { InsertIntegerDefault(IdOf(id), value); }
void CDataManager::InsertRealDefault(const rstl::string& name, float value) { InsertRealDefault(IdOf(name), value); }
void CDataManager::InsertRealDefault(const CDataEnumValue& id, float value) { Insert(mReals, id, value); }
void CDataManager::InsertRealDefault(uint id, float value) { InsertRealDefault(IdOf(id), value); }

void CDataManager::InsertProxy(const rstl::string& name, const rstl::string& target,
                               rstl::vector< CDebugMenuItem* >& items) {
  InsertProxy(IdOf(name), IdOf(target), name, target, items);
}

void CDataManager::InsertProxy(const CDataEnumValue& id, const CDataEnumValue& target, const rstl::string& name,
                               const rstl::string& targetName, rstl::vector< CDebugMenuItem* >& items) {
  InsertProxyUnsafe(id, target, name, targetName);
  if (!mInsertingEntries) {
    ResolveProxies(items);
  }
}

void CDataManager::InsertProxyUnsafe(const CDataEnumValue& id, const CDataEnumValue& target, const rstl::string&,
                                     const rstl::string&) {
  rstl::reserve_more(mProxies, 1);
  const SProxy proxy = {id, target};
  mProxies.push_back(proxy);
}
} // namespace NScriptingDefaults
