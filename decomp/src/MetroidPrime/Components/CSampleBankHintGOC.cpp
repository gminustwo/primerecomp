#include "MetroidPrime/Components/CSampleBankHintGOC.hpp"

#include "MetroidPrime/CMusicManager.hpp"
#include "MetroidPrime/CSampleBankHintManager.hpp"
#include "MetroidPrime/CStateManager.hpp"

COMPONENT_CASTS_SOURCE(CSampleBankHintGOC, 0xcf9e2373)

CSampleBankHintGOC::CSampleBankHintGOC(SGOComponentInfo& info)
: IGameHintGOC(info), mChannel(0), mBank(CObjectId::Invalid()), mRemoved(false), mVolume(1.f) {
  mChannel = GetData().mChannel;
  mBank = GetData().mBank;
}

CSampleBankHintGOC::~CSampleBankHintGOC() {}

COMPONENT_TYPE_SOURCE(CSampleBankHintGOC, 0xcf9e2373)

void CSampleBankHintGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

const SLdrGameHintData& CSampleBankHintGOC::GetHintData() const { return GetData().mGameHintData; }

void CSampleBankHintGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (IsReallyActive()) {
    mgr.MusicManager()->SampleBankHintManager(mChannel).AddScriptHint(GetUniqueId(), kInvalidUniqueId, mgr);
  }
}

void CSampleBankHintGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  CSampleBankHintManager& hints = mgr.MusicManager()->SampleBankHintManager(mChannel);
  if (active) {
    hints.AddScriptHint(GetUniqueId(), msg.GetOriginator().mId, mgr);
  } else {
    hints.DeleteScriptHint(GetUniqueId(), msg.GetOriginator().mId, mgr);
  }
}

void CSampleBankHintGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mgr.MusicManager()->SampleBankHintManager(mChannel).DeleteScriptHint(GetUniqueId(), msg.GetOriginator().mId, mgr);
}

void CSampleBankHintGOC::SetVolume(CStateManager& mgr, float volume) {
  if (mVolume == volume) {
    return;
  }
  mVolume = volume;
  CSampleBankHintManager& hints = mgr.MusicManager()->SampleBankHintManager(mChannel);
  if (hints.GetCurrentHintId() == GetUniqueId()) {
    hints.SetBankVolume(mVolume);
  }
}

void CSampleBankHintGOC::AddHint(CStateManager& mgr, TUniqueId sender) {
  if (IsReallyActive() && mRemoved) {
    mgr.MusicManager()->SampleBankHintManager(mChannel).AddScriptHint(GetUniqueId(), sender, mgr);
    mRemoved = false;
  }
}

void CSampleBankHintGOC::RemoveHint(CStateManager& mgr, TUniqueId sender) {
  if (IsReallyActive() && !mRemoved) {
    mgr.MusicManager()->SampleBankHintManager(mChannel).DeleteScriptHint(GetUniqueId(), sender, mgr);
    mRemoved = true;
  }
}

COMPONENT_CONSTRUCT(CSampleBankHintGOC)
COMPONENT_SIZE(CSampleBankHintGOC)
