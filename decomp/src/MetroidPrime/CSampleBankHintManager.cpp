#include "MetroidPrime/CSampleBankHintManager.hpp"

#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Audio/CAudioSampleBank.hpp"
#include "Kyoto/Audio/CAudioSampler.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameAreaMemoryManager.hpp"
#include "MetroidPrime/CGameGlobalObjects.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CSampleBankHintGOC.hpp"

static const char* const kChannelNames[] = {
    "Default Channel", "Channel 1",  "Channel 2",  "Channel 3",  "Channel 4",  "Channel 5",
    "Channel 6",       "Channel 7",  "Channel 8",  "Channel 9",  "Channel 10", "Channel 11",
    "Channel 12",      "Channel 13", "Channel 14", "Channel 15", "Channel 16",
};

CSampleBankHintManager::CSampleBankHintManager(uint channel)
: CGameHintManager(rstl::string_l(kChannelNames[channel])), mChannel(channel) {}

CSampleBankHintManager::CSampleBankHintManager()
: CGameHintManager(rstl::string_l(kChannelNames[0])), mChannel(0) {}

CSampleBankHintManager::~CSampleBankHintManager() {}

bool CSampleBankHintManager::UseHint(const CGameHint* hint, CStateManager& mgr) {
  CSampleBankHintGOC* const component =
      CSampleBankHintGOC::CastToPtr(mgr.ObjectManager().ComponentById(hint->GetHintId()));
  if (component == nullptr || !CGameHintManager::UseHint(hint, mgr)) {
    return false;
  }
  SetBank(component->GetBank(), component->EntityGOC()->GetAreaAssetId());
  SetBankVolume(component->GetVolume());
  return true;
}

void CSampleBankHintManager::SetBank(const CObjectId& bank, const CObjectId& area) {
  IAllocator* const allocator = CGameGlobalObjects::GameAreaMemoryManager().GetAllocatorForArea(area);
  const CObjectTag tag(CAudioSampleBank::ResType(), bank, area, allocator);
  CAudioManager::AudioSampler().SetChannelBank(mChannel, gpResourceStore->GetObj(tag));
}

void CSampleBankHintManager::SetBankVolume(float volume) {
  CAudioManager::AudioSampler().SetVolume(mChannel, volume);
}

void CSampleBankHintManager::OnNoHintsLeft(CStateManager&, IGameHintGOC*) {}

bool CSampleBankHintManager::CompareAndUseNewHint(const CGameHint* hint, CStateManager& mgr) {
  const bool different = mCurrentHintId != hint->GetHintId();
  if (different) {
    CSampleBankHintManager::UseHint(hint, mgr);
  }
  return different;
}

bool CSampleBankHintManager::GetOverridingSampleBankHintActive(const CStateManager& mgr) const {
  return IsHintActive(mgr) && GetCurrentHint(mgr) != nullptr;
}

void CSampleBankHintManager::OnHintAdded(IGameHintGOC*, CStateManager&) {}

void CSampleBankHintManager::OnHintRemoved(IGameHintGOC*, CStateManager&) {}

void CSampleBankHintManager::OnCurrentHintRemoved(IGameHintGOC*, CStateManager&) { ClearBank(); }

void CSampleBankHintManager::ClearBank() { CAudioManager::AudioSampler().ClearChannelBank(mChannel); }

void CSampleBankHintManager::OnHintInvalidated(CStateManager&, TUniqueId id) {
  if (id == mCurrentHintId) {
    ClearBank();
  }
}

const CSampleBankHintGOC* CSampleBankHintManager::GetCurrentSampleBankHint(const CStateManager& mgr) const {
  return CSampleBankHintGOC::CastToConstPtr(GetCurrentHint(mgr));
}
