#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CScriptHUDBillboardEffectMP1GOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CScriptHUDBillboardEffectMP1GOC);

  CScriptHUDBillboardEffectMP1GOC(SGOComponentInfo& info);
  ~CScriptHUDBillboardEffectMP1GOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_StartGlobalEffect(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StopStatic(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StartStatic(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StopGlobalEffect(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Start(CStateManager& mgr, const CScriptMsg& msg);

  void StartEffect(CStateManager& mgr);
  void StopEffect(CStateManager& mgr);
  void CreateEffect(CStateManager& mgr);
  void StartStatic(CStateManager& mgr);
  void StopStatic(CStateManager& mgr);

private:
  TUniqueId mEffectId;
  bool mIsGlobal; // counted with the others of its kind
};
CHECK_SIZEOF(CScriptHUDBillboardEffectMP1GOC, 0x80);
