#include "MetroidPrime/CRealValueDriverUtil.hpp"

#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CRealNumberGOC.hpp"
#include "MetroidPrime/Components/IMaterialVariableDriverGOC.hpp"
#include "MetroidPrime/Components/IRealValueResponderGOC.hpp"

// The interfaces' names are guesses.
static const EComponentInterfaceType kRealNumber = EComponentInterfaceType(0xd855b36e);
static const EComponentInterfaceType kRealValueResponder = EComponentInterfaceType(0xd0a9b682);
static const EComponentInterfaceType kMaterialVariableDriver = EComponentInterfaceType(0xe1684060);

// What a number can drive.
static const EComponentInterfaceType kDrivenInterfaces[] = {kRealNumber, kRealValueResponder, kMaterialVariableDriver};

template < typename T >
static inline T* CastToInterface(CGameObjectComponent* component, EComponentInterfaceType type) {
  return component->GetInterfaceType() == type ? static_cast< T* >(component) : nullptr;
}

static inline void Append(rstl::vector< TUniqueId >& to, const rstl::vector< TUniqueId >& ids) {
  const ulong count = ulong(long(ids.size()));
  const ulong needed = ulong(long(to.size())) + count;
  if (ulong(long(to.capacity())) < needed) {
    ulong capacity = ulong(long(to.capacity() * 2));
    if (capacity <= count) {
      capacity = count;
    }
    while (capacity < needed) {
      capacity *= 2;
    }
    to.reserve(capacity);
  }
  to.insert_into(to.end(), ulong(long(ids.size())), ids.begin());
}

CRealValueDriverUtil::CRealValueDriverUtil() : x10_(false) {}

void CRealValueDriverUtil::ClearCachedEntries() {
  mEntries.clear();
  x10_ = false;
}

void CRealValueDriverUtil::AddCacheEntriesByLink(const CStateManager& mgr, const CGameObjectComponent& owner,
                                                 NScriptMsg::EScriptLink link) {
  for (int i = 0; i < int(sizeof(kDrivenInterfaces) / sizeof(kDrivenInterfaces[0])); ++i) {
    rstl::vector< TUniqueId > linked;
    owner.FindLinkedComponents(mgr.GetObjectManager(), link, kDrivenInterfaces[i], linked);
    Append(mEntries, linked);
  }
  x10_ = true;
}

void CRealValueDriverUtil::ResetCachedEntries(CStateManager& mgr, CGameObjectComponent& owner, const TTags& tags) {
  for (int i = 0; i < mEntries.size(); ++i) {
    CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(mEntries[i]);
    if (component != nullptr && component->GetInterfaceType() == kRealValueResponder) {
      CastToInterface< IRealValueResponderGOC >(component, kRealValueResponder)->ResetRealValue(mgr, tags);
    }
  }
}

void CRealValueDriverUtil::SetUseExternalTimeOnCachedEntries(CStateManager& mgr, bool use, int index,
                                                             const TTags& tags) {
  for (int i = 0; i < mEntries.size(); ++i) {
    CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(mEntries[i]);
    if (component != nullptr && component->GetInterfaceType() == kRealValueResponder) {
      CastToInterface< IRealValueResponderGOC >(component, kRealValueResponder)
          ->SetExternallyDriven(mgr, IRealValueResponderGOC::EExternallyDriven(use), index, tags);
    }
  }
}

void CRealValueDriverUtil::SetRealValueOnCachedEntries(CStateManager& mgr, float value,
                                                       const NScriptMsg::SOriginator& originator, int index,
                                                       const TTags& tags) {
  for (int i = 0; i < mEntries.size(); ++i) {
    CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(mEntries[i]);
    if (component == nullptr) {
      continue;
    }
    switch (uint(component->GetInterfaceType())) {
    case 0xd0a9b682:
      CastToInterface< IRealValueResponderGOC >(component, kRealValueResponder)
          ->SetRealValue(mgr, value, originator, index, tags);
      break;
    case 0xe1684060:
      CastToInterface< IMaterialVariableDriverGOC >(component, kMaterialVariableDriver)->ApplyFloat(mgr, value);
      break;
    case 0xd855b36e:
      CRealNumberGOC::CastToPtr(component)->SetValue(mgr, value);
      break;
    }
  }
}
