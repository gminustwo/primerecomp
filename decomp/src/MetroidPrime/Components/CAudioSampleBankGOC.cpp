#include "MetroidPrime/Components/CAudioSampleBankGOC.hpp"

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameAreaMemoryManager.hpp"
#include "MetroidPrime/CGameGlobalObjects.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAudioSampleBank.hpp"

COMPONENT_CASTS_SOURCE(CAudioSampleBankGOC, 0x17982019)

CAudioSampleBankGOC::CAudioSampleBankGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

COMPONENT_TYPE_SOURCE(CAudioSampleBankGOC, 0x17982019)

COMPONENT_INTERFACE_SOURCE(CAudioSampleBankGOC, 0x17982019)

void CAudioSampleBankGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
}

void CAudioSampleBankGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CAudioSampleBankGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

CAudioSampleBankGOC::~CAudioSampleBankGOC() {}

void CAudioSampleBankGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mBank.clear();
}

void CAudioSampleBankGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  LoadResource();
}

void CAudioSampleBankGOC::LoadResource() {
  if (Properties< SLdrAudioSampleBank >().x8_ != CObjectId::Invalid()) {
    const uint type = gpResourceFactory->GetTypeById(Properties< SLdrAudioSampleBank >().x8_);
    const CObjectId& area = EntityGOC()->GetAreaAssetId();
    IAllocator* const allocator = CGameGlobalObjects::GameAreaMemoryManager().GetAllocatorForArea(area);
    mBank.assign(TLockedToken< IAudioSamplerBank >(
        gpResourceStore->GetObj(CObjectTag(type, Properties< SLdrAudioSampleBank >().x8_, area, allocator))));
  }
}

const IAudioSamplerBank* CAudioSampleBankGOC::GetBankResource() const {
  return IsReallyActive() && mBank.valid() ? **mBank : nullptr;
}

bool CAudioSampleBankGOC::HasPolyphonicBank() const { return mBank.valid() && (*mBank)->IsPolyphonic(); }

float CAudioSampleBankGOC::GetVolumeAdjustment() const { return AsReal(Properties< SLdrAudioSampleBank >().x18_); }

COMPONENT_CONSTRUCT(CAudioSampleBankGOC)
COMPONENT_SIZE(CAudioSampleBankGOC)
