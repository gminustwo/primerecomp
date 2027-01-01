#include "MetroidPrime/CContactResultsManager.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CActorInteractionGOC.hpp"
#include "MetroidPrime/Components/CTakeDamageGOC.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/NDamageUtil.hpp"

CContactResultsManager::SRuleResults::SRuleResults(const CContactResult& first, TUniqueId firstId,
                                                   const CContactResult& second, TUniqueId secondId,
                                                   const CObjectId& ruleSet, int priority)
: mFirst(first)
, mSecond(second)
, mFirstId(firstId)
, mSecondId(secondId)
, mRuleSet(ruleSet)
, mRuleIndex(priority) {}

CContactResultsManager::SRuleResults::SRuleResults(const SRuleResults& other) = default;

CContactResultsManager::SRuleResults::SRuleResults(SRuleResults&& other) = default;

CContactResultsManager::CContactResultsManager(uint capacity) { mResults.reserve(capacity); }

void CContactResultsManager::Add(CStateManager& mgr, const SRuleResults& results) {
  if (!PrioritizeResults(results) && mResults.size() < mResults.capacity()) {
    mResults.push_back(results);
  }
}

bool CContactResultsManager::PrioritizeResults(const SRuleResults& results) {
  if (results.mSecond.IsNone()) {
    return false;
  }
  for (SRuleResults& it : mResults) {
    if (it.mSecondId == results.mSecondId && it.mFirstId == results.mFirstId && it.mRuleSet == results.mRuleSet) {
      if (results.mRuleIndex < it.mRuleIndex || (results.mRuleIndex != -1 && it.mRuleIndex == -1)) {
        it = results;
      }
      return true;
    }
  }
  return false;
}

void CContactResultsManager::ExecuteResults(CStateManager& mgr, TResultCallback callback) {
  CStateManagerObject& objects = mgr.ObjectManager();
  for (SRuleResults& results : mResults) {
    CEntityGOC* entity = nullptr;
    CActorInteractionGOC* interaction = nullptr;
    if (CGameObjectComponent* const component = objects.ComponentById(results.mFirstId)) {
      entity = component->EntityGOC();
      if (entity != nullptr) {
        interaction = CActorInteractionGOC::CastToPtr(objects.ComponentById(
            entity->GetFirstComponentByInterfaceType(objects, EComponentInterfaceType(kGOC_ActorInteraction))));
      }
    }
    if (CGameObjectComponent* const component = objects.ComponentById(results.mSecondId)) {
      CEntityGOC* const other = component->EntityGOC();
      if (other != nullptr && !results.mSecond.IsNone()) {
        if (CTakeDamageGOC* const damage = CTakeDamageGOC::CastToPtr(objects.ComponentById(
                other->GetFirstComponentByInterfaceType(objects, EComponentInterfaceType(kGOC_TakeDamage))))) {
          damage->ContactManager().ProcessContact(mgr, results.mSecond, results.mFirst);
          if (callback) {
            callback(mgr, results);
          }
        }
      }
    }
    if (!results.mFirst.IsNone()) {
      if (interaction != nullptr) {
        interaction->ProcessContact(mgr, results.mFirst, results.mSecond);
      } else if (entity != nullptr) {
        NDamageUtil::ApplyDamage(mgr, results.mSecondId, entity->GetUniqueId(), results.mFirst.mDamageInfo,
                                 NDamageUtil::TDamageCallback(), NDamageUtil::TIgnoreList());
      }
    }
  }
  mResults.clear();
}

void CContactResultsManager::Reset() { mResults.clear(); }
