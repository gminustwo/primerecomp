#include "MetroidPrime/Typedefs/PickupSelector/CPickupSelector_InventoryCheck.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"

CPickupSelector_InventoryCheck::CPickupSelector_InventoryCheck(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IPickupSelector(properties) {}

CPickupSelector_InventoryCheck::~CPickupSelector_InventoryCheck() {}

TYPEDEF_CLASS_SOURCE(PickupSelector_InventoryCheck, 0x27a1ca82)
TYPEDEF_CLASS_BUILDS(PickupSelector_InventoryCheck, PickupSelector)

void CPickupSelector_InventoryCheck::Initialize(CStateManager& mgr, const CEntityGOC& entity) {
  mLogic.reserve(GetData().mConditionChecks.size());
  for (const SLdrPickupConditionCheck& check : GetData().mConditionChecks) {
    SPickupLogic logic;
    logic.mTests.reserve(check.mTests.size());
    for (const SLdrRelayConditionalTest& test : check.mTests) {
      logic.mTests.push_back(CConditionalTest::BuildConditionalTest(test, entity));
    }
    logic.mProbabilities.reserve(check.mProbabilities.size());
    for (const SLdrPickupProbability& probability : check.mProbabilities) {
      logic.mProbabilities.push_back(
          rstl::pair< CDataEnumValue, float >(probability.mPickup, probability.mProbability));
    }
    mLogic.push_back(rstl::move(logic));
  }
  mCounters.reserve(GetData().mGroups.size()); // not the number of counters
  for (const SLdrPickupCounter& counter : GetData().mCounters) {
    mCounters.push_back(rstl::pair< CDataEnumValue, int >(counter.mPickup, counter.mCount));
  }
}

const CDataEnumValue& CPickupSelector_InventoryCheck::SelectPickup(CStateManager& mgr, CEntityGOC& entity) {
  if (entity.GetArea()->Random().Float() >= GetData().mProbability) {
    return CDataEnumValue::Invalid();
  }
  for (const SPickupLogic& logic : mLogic) {
    bool passes = true;
    for (const CConditionalTest& test : logic.mTests) {
      if (!test.TestIsEnabled()) {
        continue;
      }
      const bool result = test.PassesCondition(mgr, entity);
      switch (test.GetBooleanTest()) {
      case CConditionalTest::kBT_And:
        passes &= result;
        break;
      case CConditionalTest::kBT_Or:
        passes = (passes && &test != logic.mTests.begin().get_pointer()) || result;
        break;
      default:
        break;
      }
    }
    if (!passes) {
      continue;
    }
    const float choice = entity.GetArea()->Random().Float();
    float sum = 0.f;
    for (const rstl::pair< CDataEnumValue, float >& probability : logic.mProbabilities) {
      sum += probability.second;
      if (GetCurrentPickupAvailability(probability.first) > 0 && choice < sum) {
        return probability.first;
      }
    }
  }
  return CDataEnumValue::Invalid();
}

void CPickupSelector_InventoryCheck::OnPickupSpawned(CStateManager& mgr, CEntityGOC& entity,
                                                     const CDataEnumValue& pickup) {
  TakeFromPickupAvailability(pickup, 1);
}

void CPickupSelector_InventoryCheck::OnPickupDespawned(CStateManager& mgr, CEntityGOC& entity,
                                                       const CDataEnumValue& pickup) {
  AddToPickupAvailability(pickup, 1);
}

bool CPickupSelector_InventoryCheck::CanSpawnPickup(const CDataEnumValue& pickup) const {
  return GetCurrentPickupAvailability(pickup) > 0;
}

int CPickupSelector_InventoryCheck::GetCurrentPickupAvailability(const CDataEnumValue& pickup) const {
  const CDataEnumValue& group = GetPickupGroup(pickup);
  if (group.IsValid()) {
    for (const rstl::pair< CDataEnumValue, int >& counter : mCounters) {
      if (counter.first == group) {
        return counter.second;
      }
    }
  }
  return 0x7fffffff; // as many as you like
}

int CPickupSelector_InventoryCheck::GetMaxPickupAvailability(const CDataEnumValue& pickup) const {
  const CDataEnumValue& group = GetPickupGroup(pickup);
  if (group.IsValid()) {
    for (const SLdrPickupCounter& counter : GetData().mCounters) {
      if (counter.mPickup == group) {
        return counter.mCount;
      }
    }
  }
  return 0x7fffffff; // as many as you like
}

void CPickupSelector_InventoryCheck::TakeFromPickupAvailability(const CDataEnumValue& pickup, int count) {
  const CDataEnumValue& group = GetPickupGroup(pickup);
  if (!pickup.IsValid()) { // the group isn't looked at
    return;
  }
  for (rstl::pair< CDataEnumValue, int >& counter : mCounters) {
    if (counter.first == group) {
      counter.second = counter.second > count ? counter.second - count : 0;
      return;
    }
  }
}

void CPickupSelector_InventoryCheck::AddToPickupAvailability(const CDataEnumValue& pickup, int count) {
  const CDataEnumValue& group = GetPickupGroup(pickup);
  if (!group.IsValid()) {
    return;
  }
  for (rstl::pair< CDataEnumValue, int >& counter : mCounters) {
    if (counter.first == group) {
      const int used = GetMaxPickupAvailability(group) - counter.second;
      counter.second += used > count ? count : used;
      return;
    }
  }
}

const CDataEnumValue& CPickupSelector_InventoryCheck::GetPickupGroup(const CDataEnumValue& pickup) const {
  if (pickup.IsValid()) {
    for (const SLdrPickupGroup& group : GetData().mGroups) {
      if (group.mGroup == pickup || group.mPickups.IsBitSet(pickup)) {
        return group.mGroup;
      }
    }
  }
  return pickup; // it is its own
}
