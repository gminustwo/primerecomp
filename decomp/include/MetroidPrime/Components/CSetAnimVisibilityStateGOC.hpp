#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CSetAnimVisibilityStateGOC : public CGameObjectComponent {
public:
  enum EAdjustmentType { kAT_Set, kAT_Clear }; // the names of the values are guesses
  struct SVisibilityStateIndex {
    inline SVisibilityStateIndex() : x0_(-1), x4_(-1) {}

    int x0_;
    int x4_;
  };

  COMPONENT_CASTS(CSetAnimVisibilityStateGOC);

  CSetAnimVisibilityStateGOC(SGOComponentInfo& info);
  ~CSetAnimVisibilityStateGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_ClearState05(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetState03(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ClearState04(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetState07(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ClearState00(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ClearState08(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetState06(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetState02(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ClearState07(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetState05(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ClearState03(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetState01(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ClearState06(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetState09(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ClearState02(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetState00(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetState08(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ClearState01(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetState04(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ClearState09(CStateManager& mgr, const CScriptMsg& msg);

  void AdjustState(CStateManager& mgr, const rstl::string& state, SVisibilityStateIndex& index, EAdjustmentType type);

private:
  TUniqueId mTargetId;
  SVisibilityStateIndex mIndices[10];
};
CHECK_SIZEOF(CSetAnimVisibilityStateGOC, 0xc0);
