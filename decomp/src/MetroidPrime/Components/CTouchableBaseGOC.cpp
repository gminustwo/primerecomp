#include "MetroidPrime/Components/CTouchableBaseGOC.hpp"

#include "Kyoto/CDataEnumValue.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCommonTouchData.hpp"

// The list of everything that can be touched. The name is a guess.
static const NGameObjectList::EGameObjectSmallList kTouchables = NGameObjectList::EGameObjectSmallList(1);

CTouchableBaseGOC::CTouchableBaseGOC(SGOComponentInfo& info, const SLdrCommonTouchData& data)
: ITouchableGOC(info), mSelfTouchTags(data.x0_), mTouchedByTagsOnOther(data.x68_) {}

CTouchableBaseGOC::~CTouchableBaseGOC() {}

void CTouchableBaseGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  ITouchableGOC::EntityLoaded(mgr, info);
  if (mgr.TouchManager() != nullptr) {
    EntityGOC()->GetArea()->GameObjectSmallList(kTouchables)->UpdateObjectInList(mgr.ObjectManager(), *this,
                                                                                NGameObjectList::EUpdate(0));
  } else {
    mgr.ObjectManager().DeleteComponentRequest(GetUniqueId());
  }
}

void CTouchableBaseGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  EntityGOC()->GetArea()->GameObjectSmallList(kTouchables)->UpdateObjectInList(mgr.ObjectManager(), *this,
                                                                              NGameObjectList::EUpdate(0));
}

void CTouchableBaseGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) { RemoveFromSmallLists(); }

void CTouchableBaseGOC::RemoveFromSmallLists() {
  EntityGOC()->GetArea()->GameObjectSmallList(kTouchables)->RemoveObject(*this);
}

const CDataEnumBitField& CTouchableBaseGOC::GetSelfTouchTags() const { return mSelfTouchTags; }

CDataEnumBitField& CTouchableBaseGOC::SelfTouchTags() { return mSelfTouchTags; }

const CDataEnumBitField& CTouchableBaseGOC::GetTouchedByTagsOnOther() const { return mTouchedByTagsOnOther; }

CDataEnumBitField& CTouchableBaseGOC::TouchedByTagsOnOther() { return mTouchedByTagsOnOther; }

bool CTouchableBaseGOC::IsTouchable(const CStateManager& mgr, const ITouchableGOC& other) const {
  return !IsIgnoringEntity(other.GetEntityUniqueId()) && !other.IsIgnoringEntity(GetEntityUniqueId()) &&
         other.GetSelfTouchTags().AnyMatchingSetBits(GetTouchedByTagsOnOther());
}

bool CTouchableBaseGOC::IsAlwaysToucher() const { return false; }

bool CTouchableBaseGOC::HasFilter(const CDataEnumValue& filter) const {
  return filter == CDataEnumValue::Invalid();
}

bool CTouchableBaseGOC::HasFilter(const CDataEnumBitField& filters) const { return false; }

bool CTouchableBaseGOC::IsIgnoringEntity(TUniqueId id) const { return false; }

void CTouchableBaseGOC::RemoveFromIgnoreList(TUniqueId id) const {}

rstl::optional_object< CDamageInfo > CTouchableBaseGOC::GetOptionalDamageInfo() const {
  return rstl::optional_object< CDamageInfo >();
}

float CTouchableBaseGOC::GetIgnoreEntityOnContactTime() const { return 0.f; }
