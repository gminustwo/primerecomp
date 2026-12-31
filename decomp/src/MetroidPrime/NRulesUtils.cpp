#include "MetroidPrime/NRulesUtils.hpp"

#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/IProjectileGOC.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/NProjectile.hpp"
#include "rstl/algorithm.hpp"

namespace NRulesUtils {

TContactTypes build_contact_flags(const rstl::vector< CRuleSetEvaluator::SActionResultPair >& actions,
                                  const SActionResult* results, ulong count) {
  ulong types = 1;
  if (results != nullptr) {
    for (uint i = 0; i < count; ++i) {
      const auto it =
          rstl::binary_find(actions.begin(), actions.end(), results[i].mName, CRuleSetEvaluator::SNameLess());
      if (it == actions.end() || !it->mRun) {
        continue;
      }
      ulong instead = 0;
      if (results[i].mInstead != nullptr && results[i].mInsteadCount != 0) {
        instead = build_contact_flags(actions, results[i].mInstead, results[i].mInsteadCount).GetBits();
      }
      types |= instead != 0 ? instead : 1ul << results[i].mType;
    }
  }
  return TContactTypes(types);
}

TUniqueId get_damage_originator_id(const CStateManager& mgr, const CEntityGOC* entity) {
  return entity != nullptr ? entity->GetUniqueId() : kInvalidUniqueId;
}

CDamageInfo get_modified_damage_info(TContactTypes types, TUniqueId originator, const CDamageInfo& damage) {
  CDamageInfo result(damage);
  result.AddSourceFlags(uint(types.GetBits() >> 16) & 3);
  if (result.GetOriginatorId() == kInvalidUniqueId) {
    result.SetOriginatorId(originator);
  }
  return result;
}

CVector3f calculate_knockback_direction_default(const CStateManager& mgr, const CEntityGOC* attacker,
                                                const CEntityGOC* target) {
  if (attacker != nullptr) {
    if (target == nullptr) {
      return attacker->Placement().mTransform.GetColumn(2);
    }
    const CVector3f direction = target->Placement().mTranslation - attacker->Placement().mTranslation;
    if (direction.IsNormalizable()) {
      return direction.AsNormalized();
    }
  } else if (target != nullptr) {
    return -target->Placement().mTransform.GetColumn(2);
  }
  return mgr.GetDisplayManager()->GetCurrentCameraTransform(mgr).GetColumn(2);
}

CVector3f calculate_knockback_direction(const CStateManager& mgr, const CEntityGOC* attacker, const CEntityGOC* target,
                                        const CDamageInfo& damage) {
  CVector3f result(CVector3f::skZeroVector);
  switch (damage.GetOverrideKnockbackCalculation()) {
  case 0:
    result = calculate_knockback_direction_default(mgr, attacker, target);
    break;
  case 1: // as the attacker is turned
    if (attacker != nullptr) {
      result = attacker->Placement().mTransform.Rotate(damage.GetKnockbackDirection());
    } else if (target != nullptr) {
      result = -target->Placement().mTransform.GetColumn(2);
    } else {
      result = mgr.GetDisplayManager()->GetCurrentCameraTransform(mgr).GetColumn(2);
    }
    break;
  case 2: // as the target is turned
    if (target != nullptr) {
      result = target->Placement().mTransform.Rotate(damage.GetKnockbackDirection());
    } else if (attacker != nullptr) {
      result = attacker->Placement().mTransform.GetColumn(2);
    } else {
      result = mgr.GetDisplayManager()->GetCurrentCameraTransform(mgr).GetColumn(2);
    }
    break;
  case 3:
    result = damage.GetKnockbackDirection();
    break;
  case 4: // away from who shot it
    if (attacker != nullptr) {
      if (const IProjectileGOC* const projectile = NEntityUtils::GetProjectileGOC(mgr, *attacker)) {
        const CGameObjectComponent* const component =
            mgr.GetObjectManager().GetComponentById(projectile->GetOriginatorEntityId());
        const CEntityGOC* const originator = component != nullptr ? component->EntityGOC() : nullptr;
        if (originator != nullptr) {
          result = calculate_knockback_direction_default(mgr, originator, target);
        }
      }
    }
    break;
  case 5: // to the side of its flight
    if (attacker != nullptr && target != nullptr) {
      CVector3f velocity = NProjectile::GetTargetVelocity(mgr, *attacker);
      velocity.SetY(0.f);
      if (!close_enough(velocity, CVector3f::skZeroVector, 0.0001f)) {
        const CVector3f side = CVector3f::Cross(velocity, CVector3f::skUpVector).AsNormalizedOrZero();
        CVector3f between = target->Placement().mTranslation - attacker->Placement().mTranslation;
        between.SetY(0.f);
        result = side * (CVector3f::Dot(between, side) >= 0.f ? 1.f : -1.f);
      }
      if (close_enough(result, CVector3f::skZeroVector, 0.0001f)) {
        result = calculate_knockback_direction_default(mgr, attacker, target);
      }
    }
    break;
  }
  return result;
}

bool adjust_ruleset_index(const CEntityGOC& entity, NAnim::EEventState state, rstl::deque< uint >& indices, uint& index,
                          uint count) {
  if (index + 1 > count) {
    return false;
  }
  rstl::deque< uint >::iterator it = indices.begin();
  const rstl::deque< uint >::iterator end = indices.end();
  for (; it != end; ++it) {
    if (*it == index) {
      break;
    }
  }
  if (int(state) == 2) {
    if (indices.empty()) {
      index = 0;
    } else if (it == indices.begin()) {
      indices.erase(it);
      index = indices.empty() ? 0 : indices.front();
    } else {
      if (it != end) {
        indices.erase(it);
      }
      return false;
    }
  } else if (int(state) == 1) {
    if (it != end) {
      indices.erase(it);
    }
    indices.push_front(index);
  }
  return true;
}

} // namespace NRulesUtils
