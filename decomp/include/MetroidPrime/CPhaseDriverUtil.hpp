#pragma once

#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/EScriptLink.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGameObjectComponent;
class CStateManager;
namespace NScriptMsg {
struct SOriginator;
} // namespace NScriptMsg

// Moves the components a timer (or anything else that knows how far it has come) is linked to: sounds, lights, splines,
// animations... Only declared here.
class CPhaseDriverUtil {
public:
  typedef rstl::vector< CDataEnumValue, SLdrAllocator > TTags;
  // The names of the fields are guesses.
  struct SCachedEntity {
    TUniqueId mId;
    CDataEnumValue mTag; // from the link's data
  };

  CPhaseDriverUtil();

  void ClearCachedEntries();
  void AddCacheEntriesByLink(const CStateManager& mgr, const CGameObjectComponent& owner, NScriptMsg::EScriptLink link);
  // Those with one of the tags, or all without tags.
  void ResetCachedEntries(CStateManager& mgr, CGameObjectComponent& owner, const TTags& tags);
  inline bool HasCachedEntries() const { return !mEntries.empty(); }
  void SetUseExternalTimeOnCachedEntries(CStateManager& mgr, CGameObjectComponent& owner, bool use, int index,
                                         const TTags& tags);
  void SetPhaseOnCachedEntries(CStateManager& mgr, CGameObjectComponent& owner, float phase,
                               const NScriptMsg::SOriginator& originator, int index, const TTags& tags);

private:
  rstl::growable_reserved_vector< SCachedEntity, 5 > mEntries;
};
CHECK_SIZEOF(CPhaseDriverUtil, 0x50);
