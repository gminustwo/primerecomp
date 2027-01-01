#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

class CActorIceDarkenerMP1GOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CActorIceDarkenerMP1GOC);

  CActorIceDarkenerMP1GOC(SGOComponentInfo& info);
  ~CActorIceDarkenerMP1GOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_ApplyDarkeningFactor(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  void ApplyIceDarkeningFactor(CStateManager& mgr);

private:
  TFrameSignal::slot mThinkSlot;
};
CHECK_SIZEOF(CActorIceDarkenerMP1GOC, 0x80);
