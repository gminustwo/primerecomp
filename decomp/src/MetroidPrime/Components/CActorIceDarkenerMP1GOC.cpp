#include "MetroidPrime/Components/CActorIceDarkenerMP1GOC.hpp"

#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/GameObjectSmallListsMP1.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorIceDarkenerMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"

COMPONENT_CASTS_SOURCE(CActorIceDarkenerMP1GOC, 0x427c6c50)

CActorIceDarkenerMP1GOC::CActorIceDarkenerMP1GOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CActorIceDarkenerMP1GOC::Think) {}

CActorIceDarkenerMP1GOC::~CActorIceDarkenerMP1GOC() {}

COMPONENT_TYPE_SOURCE(CActorIceDarkenerMP1GOC, 0x427c6c50)

COMPONENT_INTERFACE_SOURCE(CActorIceDarkenerMP1GOC, 0x427c6c50)

void CActorIceDarkenerMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0xe63b4292:
    OnAction_ApplyDarkeningFactor(mgr, msg);
    break;
  }
}

void CActorIceDarkenerMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CActorIceDarkenerMP1GOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(false);
}

void CActorIceDarkenerMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

void CActorIceDarkenerMP1GOC::ApplyIceDarkeningFactor(CStateManager& mgr) {
  typedef rstl::intrusive_list< TSmallListAccessor< IMP1EntityBaseGOC, &IMP1EntityBaseGOC::mLinkPhysicsActorMP1 > >
      TList;
  const TGameObjectSmallLists& lists = GameLogicMP1(mgr).GameObjectSmallList(kGOL_PhysicsActor);
  for (const rstl::ncrc_ptr< IGameObjectSmallList >& area : lists) {
    const TPhysicsActorMP1List* list = static_cast< const TPhysicsActorMP1List* >(area.get());
    if (list == nullptr) {
      continue;
    }
    for (IMP1EntityBaseGOC* it = list->GetObjects().first(); it != nullptr;) {
      IMP1EntityBaseGOC* const next = TList::next(*it);
      CPhysicsActorMP1* const actor = TCastToPtr< CPhysicsActorMP1 >(it->EntityMP1());
      if (actor != nullptr) {
        actor->SetIceDarkeningFactor(Properties< SLdrActorIceDarkenerMP1 >().x8_);
      }
      it = next;
    }
  }
}

void CActorIceDarkenerMP1GOC::OnAction_ApplyDarkeningFactor(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    ApplyIceDarkeningFactor(mgr);
  }
}

void CActorIceDarkenerMP1GOC::Think(CStateManager& mgr, float dt) {
  ApplyIceDarkeningFactor(mgr);
  mThinkSlot.SetActive(false);
}

void CActorIceDarkenerMP1GOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (IsReallyActive() && Properties< SLdrActorIceDarkenerMP1 >().xc_) {
    mThinkSlot.SetActive(true);
  }
}

COMPONENT_CONSTRUCT(CActorIceDarkenerMP1GOC)
COMPONENT_SIZE(CActorIceDarkenerMP1GOC)
