#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/CContactResult.hpp"
#include "MetroidPrime/CRuleSetEvaluator.hpp"
#include "rstl/deque.hpp"
#include "types.h"

class CEntityGOC;
class CStateManager;

namespace NAnim {
enum EEventState : int; // 1: begins, 2: ends; a guess
}

namespace NRulesUtils {
// Which contact type an action stands for, unless others that go before it have run. The fields' names are guesses.
struct SActionResult {
  uint mName;
  EContactType mType;
  const SActionResult* mInstead;
  ulong mInsteadCount;
};

TContactTypes build_contact_flags(const rstl::vector< CRuleSetEvaluator::SActionResultPair >& actions,
                                  const SActionResult* results, ulong count);
// The damage with the kinds that the contact marks, and the originator if it has none yet.
CDamageInfo get_modified_damage_info(TContactTypes types, TUniqueId originator, const CDamageInfo& damage);
TUniqueId get_damage_originator_id(const CStateManager& mgr, const CEntityGOC* entity);
CVector3f calculate_knockback_direction_default(const CStateManager& mgr, const CEntityGOC* attacker,
                                                const CEntityGOC* target);
CVector3f calculate_knockback_direction(const CStateManager& mgr, const CEntityGOC* attacker,
                                        const CEntityGOC* target, const CDamageInfo& damage);
// Pushes a rule set of the entity's, or takes it off again; whether the index changed is a guess.
bool adjust_ruleset_index(const CEntityGOC& entity, NAnim::EEventState state, rstl::deque< uint >& indices, uint& index,
                          uint count);
} // namespace NRulesUtils
