#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IAnimationGridParamProviderGOC.hpp"
#include "types.h"

class CVector2f;

class CTimerAnimationGridParamProviderGOC : public IAnimationGridParamProviderGOC {
public:
  COMPONENT_CASTS(CTimerAnimationGridParamProviderGOC);

  CTimerAnimationGridParamProviderGOC(SGOComponentInfo& info);
  ~CTimerAnimationGridParamProviderGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void UpdateAnimationGridParameters(CStateManager& mgr, float dt, CVector2f& parameters) override;

private:
  TUniqueId mTimerId;
};
CHECK_SIZEOF(CTimerAnimationGridParamProviderGOC, 0x80);
