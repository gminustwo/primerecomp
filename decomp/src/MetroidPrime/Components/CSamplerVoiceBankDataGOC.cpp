#include "MetroidPrime/Components/CSamplerVoiceBankDataGOC.hpp"

#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Audio/CAudioSampler.hpp"
#include "Kyoto/Audio/CSamplerVoiceBank.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameAreaMemoryManager.hpp"
#include "MetroidPrime/CGameGlobalObjects.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSamplerVoiceBankData.hpp"

COMPONENT_CASTS_SOURCE(CSamplerVoiceBankDataGOC, 0x61ef47c6)

CSamplerVoiceBankDataGOC::CSamplerVoiceBankDataGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mBankId(CObjectId::Invalid())
, mBankTag(CObjectTag::Invalid())
, mChannel(0)
, mInstalled(false) {
  mChannel = Properties< SLdrSamplerVoiceBankData >().x18_;
  mBankId = Properties< SLdrSamplerVoiceBankData >().x8_;
}

CSamplerVoiceBankDataGOC::~CSamplerVoiceBankDataGOC() {}

COMPONENT_TYPE_SOURCE(CSamplerVoiceBankDataGOC, 0x61ef47c6)

COMPONENT_INTERFACE_SOURCE(CSamplerVoiceBankDataGOC, 0x61ef47c6)

void CSamplerVoiceBankDataGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  }
}

void CSamplerVoiceBankDataGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) { RemoveBank(); }

void CSamplerVoiceBankDataGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  CreateBankTag();
}

void CSamplerVoiceBankDataGOC::CreateBankTag() {
  const CObjectId& areaId = EntityGOC()->GetAreaAssetId();
  IAllocator* allocator = CGameGlobalObjects::GameAreaMemoryManager().GetAllocatorForArea(areaId);
  mBankTag = CObjectTag(CSamplerVoiceBank::ResType(), mBankId, areaId, allocator);
}

void CSamplerVoiceBankDataGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  EnsureBankInstallation();
}

void CSamplerVoiceBankDataGOC::EnsureBankInstallation() {
  if (IsReallyActive()) {
    InstallBank();
  } else {
    RemoveBank();
  }
}

void CSamplerVoiceBankDataGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) { EnsureBankInstallation(); }

void CSamplerVoiceBankDataGOC::RemoveBank() {
  if (mInstalled) {
    CAudioManager::AudioSampler().RemoveChannelBank(mChannel, mBankTag);
    mInstalled = false;
  }
}

void CSamplerVoiceBankDataGOC::InstallBank() {
  if (!mInstalled && mBankId != CObjectId::Invalid()) {
    CAudioManager::AudioSampler().AddChannelBank(mChannel, mBankTag, *gpResourceStore);
    mInstalled = true;
  }
}

COMPONENT_CONSTRUCT(CSamplerVoiceBankDataGOC)
COMPONENT_SIZE(CSamplerVoiceBankDataGOC)
