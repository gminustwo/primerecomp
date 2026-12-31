#include "MetroidPrime/CPlayerState.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Streams/CInputBitStream.hpp"
#include "Kyoto/Streams/COutputBitStream.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/CInventoryInitializerGOC.hpp"
#include "MetroidPrime/Components/CPlayerInventoryEffectsGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrInventoryInitializer.hpp"

CPlayerState::SInventoryItem::SInventoryItem()
: mCount(0.f)
, mDefault(0.f)
, mCommitted(0.f)
, mCapacity(0.f)
, mMaxCapacity(0.f)
, mPersistenceLevel(NPlayerState::kPL_Always) {}

CPlayerState::CInventory::CInventory() : mFromStream(false), mInitialized(false) {}

CPlayerState::CInventory::CInventory(CInputBitStream& in, uint version)
: mFromStream(true), mInitialized(false) {
  ResetFromStream(in, version);
}

CPlayerState::CInventory::~CInventory() {}

void CPlayerState::CInventory::ResetFromStream(CInputBitStream& in, uint) {
  CInputStream& stream = in.Stream();
  const uint count = stream.ReadUint32();
  for (uint i = 0; i < count; ++i) {
    const CDataEnumValue type(stream.ReadUint32());
    SInventoryItem item;
    item.mCommitted = stream.ReadReal32();
    item.mCapacity = stream.ReadReal32();
    SetCount(type, item, item.mCommitted, kSEC_No);
    mItems.insert_or_assign(type, item);
  }
  mReset.Send();
}

bool CPlayerState::CInventory::Initialize(const CInventoryInitializerGOC& items) {
  if (mInitialized) {
    return true;
  }
  const TSLdrVector< SLdrInventoryItemSettings >& settings = items.GetSettings().x8_;
  for (TSLdrVector< SLdrInventoryItemSettings >::const_iterator it = settings.begin(), last = settings.end();
       it != last; ++it) {
    SInventoryItem item;
    item.mMaxCapacity = float(int(it->xc_));
    item.mPersistenceLevel = NPlayerState::kPL_Always;
    // What came from a saved game keeps nothing but the default.
    if (!mFromStream ||
        rstl::binary_find(mItems.keys().begin(), mItems.keys().end(), it->x0_, rstl::less< CDataEnumValue >()) ==
            mItems.keys().end()) {
      item.mCount = float(int(it->x4_));
      item.mCommitted = float(int(it->x4_));
      item.mCapacity = float(int(it->x8_));
    }
    item.mDefault = float(int(it->x4_));
    mItems.insert_or_assign(it->x0_, item);
  }
  mInitialized = !mItems.empty();
  return mInitialized;
}

void CPlayerState::CInventory::SetInventory(const CInventory& other) {
  mItems = other.mItems;
  mReset.Send();
}

void CPlayerState::CInventory::PutTo(COutputBitStream& out) const {
  COutputStream& stream = out.Stream();
  uint count = 0;
  for (ulong i = 0; i < ulong(long(mItems.size())); ++i) {
    const NPlayerState::EPersistenceLevel level = mItems.values()[i].mPersistenceLevel;
    if (level == NPlayerState::kPL_Save || level == NPlayerState::kPL_Always) {
      ++count;
    }
  }
  stream.WriteUint32(count);
  for (ulong i = 0; i < ulong(long(mItems.size())); ++i) {
    const SInventoryItem& item = mItems.values()[i];
    if (item.mPersistenceLevel == NPlayerState::kPL_Save || item.mPersistenceLevel == NPlayerState::kPL_Always) {
      stream.WriteUint32(mItems.keys()[i].GetId());
      stream.WriteReal32(item.mCommitted);
      stream.WriteReal32(item.mCapacity);
    }
  }
}

void CPlayerState::CInventory::SetCount(const CDataEnumValue& item, int count) { SetCount(item, float(count)); }

void CPlayerState::CInventory::SetCount(const CDataEnumValue& type, SInventoryItem& item, float count,
                                        EShouldEmitChangedSignal emit) {
  const float before = item.mCount;
  if (before != count) {
    item.mCount = CMath::Clamp(0.f, count, item.mCapacity);
    if (emit == kSEC_Yes && before != item.mCount) {
      mCountChanged.Send(type, item.mCount, before);
    }
  }
}

void CPlayerState::CInventory::SetCount(const CDataEnumValue& type, float count) {
  if (SInventoryItem* const item = mItems.find_sorted(type)) {
    SetCount(type, *item, count, kSEC_Yes);
  }
}

void CPlayerState::CInventory::SetCapacity(const CDataEnumValue& type, float capacity) {
  if (SInventoryItem* const item = mItems.find_sorted(type)) {
    SetCapacity(type, *item, capacity, kSEC_Yes);
  }
}

void CPlayerState::CInventory::SetCapacity(const CDataEnumValue& type, SInventoryItem& item, float capacity,
                                           EShouldEmitChangedSignal emit) {
  const float before = item.mCapacity;
  if (before != capacity) {
    item.mCapacity = CMath::Clamp(0.f, capacity, item.mMaxCapacity);
    if (emit == kSEC_Yes && before != item.mCapacity) {
      mCapacityChanged.Send(type, item.mCapacity, before);
    }
  }
}

void CPlayerState::CInventory::FillToMaxCapacity() {
  for (ulong i = 0; i < ulong(long(mItems.size())); ++i) {
    const CDataEnumValue& type = mItems.keys()[i];
    SInventoryItem& item = mItems.values()[i];
    SetCapacity(type, item, item.mMaxCapacity, kSEC_Yes);
    SetCount(type, item, item.mMaxCapacity, kSEC_Yes);
  }
}

void CPlayerState::CInventory::SetInventoryCountAndCapacity(const CDataEnumValue& type, float count) {
  if (SInventoryItem* const item = mItems.find_sorted(type)) {
    SetCapacity(type, *item, count, kSEC_Yes);
    SetCount(type, *item, count, kSEC_Yes);
  }
}

// True when there is more or less of it afterwards.
bool CPlayerState::CInventory::TryToModifyToCount(const CDataEnumValue& type, float change) {
  if (SInventoryItem* const item = mItems.find_sorted(type)) {
    const float before = item->mCount;
    item->mCount = CMath::Clamp(0.f, before + change, item->mCapacity);
    if (before != item->mCount) {
      mCountChanged.Send(type, item->mCount, before);
      return true;
    }
  }
  return false;
}

void CPlayerState::CInventory::RemoveAllForItem(const CDataEnumValue& type) {
  if (SInventoryItem* const item = mItems.find_sorted(type)) {
    const float before = item->mCount;
    if (before != 0.f) {
      item->mCount = 0.f;
      mCountChanged.Send(type, 0.f, before);
    }
  }
}

float CPlayerState::CInventory::GetCountReal32(const CDataEnumValue& type) const {
  const SInventoryItem* const item = mItems.find_sorted(type);
  return item != nullptr ? item->mCount : 0.f;
}

float CPlayerState::CInventory::GetSaveCountReal32(const CDataEnumValue& type) const {
  const SInventoryItem* const item = mItems.find_sorted(type);
  return item != nullptr ? item->mCommitted : 0.f;
}

float CPlayerState::CInventory::GetCapacityReal32(const CDataEnumValue& type) const {
  const SInventoryItem* const item = mItems.find_sorted(type);
  return item != nullptr ? item->mCapacity : 0.f;
}

float CPlayerState::CInventory::GetMaxCapacityReal32(const CDataEnumValue& type) const {
  const SInventoryItem* const item = mItems.find_sorted(type);
  return item != nullptr ? item->mMaxCapacity : 0.f;
}

bool CPlayerState::CInventory::HasItem(const CDataEnumValue& type) const {
  if (!type.IsValid()) {
    return false;
  }
  const SInventoryItem* const item = mItems.find_sorted(type);
  return item != nullptr && item->mCount > 0.f;
}

bool CPlayerState::CInventory::HasCommittedInventoryItem(const CDataEnumValue& type) const {
  if (!type.IsValid()) {
    return false;
  }
  const SInventoryItem* const item = mItems.find_sorted(type);
  return item != nullptr && item->mCommitted > 0.f;
}

bool CPlayerState::CInventory::AtCapacity(const CDataEnumValue& type) const {
  const SInventoryItem* const item = mItems.find_sorted(type);
  return item != nullptr && item->mCount >= item->mCapacity;
}

void CPlayerState::CInventory::Reset(NPlayerState::EPersistenceLevel level, EOnlyResetItemsByPersistence only) {
  for (ulong i = 0; i < ulong(long(mItems.size())); ++i) {
    SInventoryItem& item = mItems.values()[i];
    if (item.mPersistenceLevel <= level) {
      item.mCommitted = item.mDefault;
    } else if (only != kORI_No) {
      continue;
    }
    SetCount(mItems.keys()[i], item, item.mCommitted, kSEC_No);
  }
  mReset.Send();
}

void CPlayerState::CInventory::Commit(NPlayerState::EPersistenceLevel level) {
  for (rstl::vector< SInventoryItem >::iterator it = mItems.values().begin(); it != mItems.values().end(); ++it) {
    if (it->mPersistenceLevel >= NPlayerState::kPL_Checkpoint && it->mPersistenceLevel <= level) {
      it->mCommitted = it->mCount;
    }
  }
}

void CPlayerState::CInventory::Restore(NPlayerState::EPersistenceLevel level) {
  for (ulong i = 0; i < ulong(long(mItems.size())); ++i) {
    SInventoryItem& item = mItems.values()[i];
    if (item.mPersistenceLevel <= level) {
      SetCount(mItems.keys()[i], item, item.mCommitted, kSEC_No);
    }
  }
  mReset.Send();
}

float CPlayerState::CInventory::GetInventoryDefault(const CDataEnumValue& type) {
  const SInventoryItem* const item = mItems.find_sorted(type);
  return item != nullptr ? item->mDefault : 0.f;
}

NPlayerState::EPersistenceLevel CPlayerState::CInventory::GetPersistLevel(const CDataEnumValue& type) {
  const SInventoryItem* const item = mItems.find_sorted(type);
  return item != nullptr ? item->mPersistenceLevel : NPlayerState::kPL_Unknown0;
}

CPlayerState::CPlayerState(const CGameState&) {}

CPlayerState::CPlayerState(const CGameState&, CInputBitStream& in, uint version) : mInventory(in, version) {}

void CPlayerState::PutTo(COutputBitStream& out) const { mInventory.PutTo(out); }

void CPlayerState::InitializeInventory(const CInventoryInitializerGOC& items) { mInventory.Initialize(items); }

void CPlayerState::ResetInventory(NPlayerState::EPersistenceLevel level, EOnlyResetItemsByPersistence only) {
  mInventory.Reset(level, only);
}

void CPlayerState::CommitInventory(NPlayerState::EPersistenceLevel level) { mInventory.Commit(level); }

void CPlayerState::RestoreInventory(NPlayerState::EPersistenceLevel level) { mInventory.Restore(level); }

void CPlayerState::ApplyGameOverChanges(const CGameState&, EGameOverChoice) {
  mInventory.Reset(NPlayerState::kPL_Checkpoint, kORI_Yes);
  mInventory.Restore(NPlayerState::kPL_Save);
  mInventory.Commit(NPlayerState::kPL_Always);
}

void CPlayerState::SetInventoryCount(const CDataEnumValue& item, int count) { mInventory.SetCount(item, float(count)); }

void CPlayerState::SetInventoryCount(const CDataEnumValue& item, float count) { mInventory.SetCount(item, count); }

void CPlayerState::SetInventory(const CInventory& inventory) { mInventory.SetInventory(inventory); }

void CPlayerState::ResetFromStream(CInputBitStream& in, uint version) { mInventory.ResetFromStream(in, version); }

float CPlayerState::GetClampedInventoryCount(const CDataEnumValue& item, float count) const {
  return CMath::Clamp(0.f, count, mInventory.GetCapacityReal32(item));
}

void CPlayerState::SetInventoryCapacity(const CDataEnumValue& item, int capacity) {
  mInventory.SetCapacity(item, float(capacity));
}

void CPlayerState::SetInventoryCapacity(const CDataEnumValue& item, float capacity) {
  mInventory.SetCapacity(item, capacity);
}

void CPlayerState::SetInventoryCountAndCapacity(const CDataEnumValue& item, int count) {
  mInventory.SetInventoryCountAndCapacity(item, float(count));
}

void CPlayerState::SetInventoryCountAndCapacity(const CDataEnumValue& item, float count) {
  mInventory.SetInventoryCountAndCapacity(item, count);
}

void CPlayerState::AddToInventory(CStateManager& mgr, const CDataEnumValue& item, int count,
                                  NPlayerState::EPlayAcquiredEffects effects, const CTransform4f& xf) {
  AddToInventory(mgr, item, float(count), effects, xf);
}

void CPlayerState::AddToInventory(CStateManager& mgr, const CDataEnumValue& item, float count,
                                  NPlayerState::EPlayAcquiredEffects effects, const CTransform4f& xf) {
  if (!mInventory.TryToModifyToCount(item, count)) {
    return;
  }
  if (effects == NPlayerState::kPAE_Always ||
      (effects == NPlayerState::kPAE_BelowCapacity && !mInventory.AtCapacity(item))) {
    if (const CEntityGOC* const player = mgr.GameData()->GetPlayer()) {
      const TUniqueId id =
          player->GetFirstComponentByInterfaceType(mgr.GetObjectManager(), EComponentInterfaceType(0xc338fd04));
      if (CPlayerInventoryEffectsGOC* const shown =
              CPlayerInventoryEffectsGOC::CastToPtr(mgr.ObjectManager().ComponentById(id))) {
        shown->PlayEffectsForAcquiredItemType(mgr, item, xf);
      }
    }
  }
}

int CPlayerState::GetInventoryCountInt32(const CDataEnumValue& item) const {
  return int(__builtin_floorf(mInventory.GetCountReal32(item) + 0.5f));
}

float CPlayerState::GetInventoryCountReal32(const CDataEnumValue& item) const { return mInventory.GetCountReal32(item); }

int CPlayerState::GetCommittedCountInt32(const CDataEnumValue& item) const {
  return int(__builtin_floorf(mInventory.GetSaveCountReal32(item) + 0.5f));
}

float CPlayerState::GetCommittedCountReal32(const CDataEnumValue& item) const {
  return mInventory.GetSaveCountReal32(item);
}

int CPlayerState::GetInventoryCapacityInt32(const CDataEnumValue& item) const {
  return int(__builtin_floorf(mInventory.GetCapacityReal32(item) + 0.5f));
}

float CPlayerState::GetInventoryCapacityReal32(const CDataEnumValue& item) const {
  return mInventory.GetCapacityReal32(item);
}

int CPlayerState::GetInventoryMaxCapacityInt32(const CDataEnumValue& item) const {
  return int(__builtin_floorf(mInventory.GetMaxCapacityReal32(item) + 0.5f));
}

float CPlayerState::GetInventoryMaxCapacityReal32(const CDataEnumValue& item) const {
  return mInventory.GetMaxCapacityReal32(item);
}

bool CPlayerState::HasInventoryItem(const CDataEnumValue& item) const { return mInventory.HasItem(item); }

bool CPlayerState::HasCommittedInventoryItem(const CDataEnumValue& item) const {
  return mInventory.HasCommittedInventoryItem(item);
}

void CPlayerState::RemoveFromInventory(const CDataEnumValue& item, int count) {
  RemoveFromInventory(item, float(count));
}

void CPlayerState::RemoveFromInventory(const CDataEnumValue& item, float count) {
  mInventory.TryToModifyToCount(item, -count);
}

void CPlayerState::RemoveAllFromInventory(const CDataEnumValue& item) { mInventory.RemoveAllForItem(item); }

rstl::single_ptr< ISlot > CPlayerState::ConnectPlayerDamagedSignal(
    const TFunctorR< void, CStateManager&, const TUniqueId >& callback) {
  return mPlayerDamaged.Connect(callback);
}

void CPlayerState::NotifyPlayerDamaged(CStateManager& mgr, TUniqueId attacker) { mPlayerDamaged.Send(mgr, attacker); }
