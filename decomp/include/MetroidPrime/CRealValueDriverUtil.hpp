#pragma once

#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/EScriptLink.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGameObjectComponent;
class CStateManager;
namespace NScriptMsg {
struct SOriginator;
} // namespace NScriptMsg

// Gives the components it is linked to a number: a distance, a speed... Only declared here.
class CRealValueDriverUtil {
public:
  typedef rstl::vector< CDataEnumValue, SLdrAllocator > TTags;

  CRealValueDriverUtil();

  void ClearCachedEntries();
  void AddCacheEntriesByLink(const CStateManager& mgr, const CGameObjectComponent& owner, NScriptMsg::EScriptLink link);
  // Those with one of the tags, or all without tags.
  void ResetCachedEntries(CStateManager& mgr, CGameObjectComponent& owner, const TTags& tags);
  void SetUseExternalTimeOnCachedEntries(CStateManager& mgr, bool use, int index, const TTags& tags);
  void SetRealValueOnCachedEntries(CStateManager& mgr, float value, const NScriptMsg::SOriginator& originator,
                                   int index, const TTags& tags);

private:
  rstl::vector< TUniqueId > mEntries; // what is in them isn't known yet
  bool x10_;
};
CHECK_SIZEOF(CRealValueDriverUtil, 0x18);
