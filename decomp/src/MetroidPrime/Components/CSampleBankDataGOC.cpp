#include "MetroidPrime/Components/CSampleBankDataGOC.hpp"

#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Audio/CAudioSampleBank.hpp"
#include "Kyoto/Audio/CAudioSampler.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameAreaMemoryManager.hpp"
#include "MetroidPrime/CGameGlobalObjects.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSampleBankData.hpp"

COMPONENT_CASTS_SOURCE(CSampleBankDataGOC, 0x8be6648a)

CSampleBankDataGOC::CSampleBankDataGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mBankId(CObjectId::Invalid())
, mBankTag(CObjectTag::Invalid())
, mChannel(0)
, mInstalled(false) {
  mChannel = Properties< SLdrSampleBankData >().x18_;
  mBankId = Properties< SLdrSampleBankData >().x8_;
}

CSampleBankDataGOC::~CSampleBankDataGOC() {}

COMPONENT_TYPE_SOURCE(CSampleBankDataGOC, 0x8be6648a)

COMPONENT_INTERFACE_SOURCE(CSampleBankDataGOC, 0x8be6648a)

void CSampleBankDataGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CSampleBankDataGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) { RemoveBank(); }

void CSampleBankDataGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  CreateSampleBankTag();
}

void CSampleBankDataGOC::CreateSampleBankTag() {
  const CObjectId& areaId = EntityGOC()->GetAreaAssetId();
  IAllocator* allocator = CGameGlobalObjects::GameAreaMemoryManager().GetAllocatorForArea(areaId);
  mBankTag = CObjectTag(CAudioSampleBank::ResType(), mBankId, areaId, allocator);
}

void CSampleBankDataGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  EnsureBankInstallation();
}

void CSampleBankDataGOC::EnsureBankInstallation() {
  if (IsReallyActive()) {
    InstallBank();
  } else {
    RemoveBank();
  }
}

void CSampleBankDataGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) { EnsureBankInstallation(); }

void CSampleBankDataGOC::RemoveBank() {
  if (mInstalled) {
    CAudioManager::AudioSampler().RemoveChannelBank(mChannel, mBankTag);
    mInstalled = false;
  }
}

void CSampleBankDataGOC::InstallBank() {
  if (!mInstalled && mBankId != CObjectId::Invalid()) {
    CAudioManager::AudioSampler().AddChannelBank(mChannel, mBankTag, *gpResourceStore);
    mInstalled = true;
  }
}

COMPONENT_CONSTRUCT(CSampleBankDataGOC)
COMPONENT_SIZE(CSampleBankDataGOC)
