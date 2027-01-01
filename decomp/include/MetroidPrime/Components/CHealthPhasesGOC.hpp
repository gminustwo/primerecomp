#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/NCommonFunctors.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAnimUserNotify;
class CAnimationControllerGOC;
class CCreatureHealthGOC;
class CDamageResult;
class CFSMProperties;
class CFiniteStateMachineInstance;

namespace NCommonFunctors {
enum EChainResult : int;
}

namespace NResetObject {
class SResetContext;
}

// Splits a creature's health into phases: it has to lose the health of one phase before the next one begins.
class CHealthPhasesGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CHealthPhasesGOC);

  CHealthPhasesGOC(SGOComponentInfo& info);
  ~CHealthPhasesGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  inline int GetCurrentPhase() const { return mCurrentPhase; } // the name is a guess
  typedef TFunctorR< void, CStateManager&, const int > TPhaseAdvancedCallback;
  bool CacheRequiredComponents();
  void ConnectCreatureFunctors(CStateManager& mgr);
  void AddAnimationUserEventHandlers(CStateManager& mgr);
  void InitializeHealth(CStateManager& mgr);
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  const NCommonFunctors::EChainResult AdjustDamageResult(const CStateManager& mgr, CDamageResult& result);
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  bool ShouldAdvancePhase(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ShouldAdvancePhase(const CStateManager& mgr) const;
  void AdvancePhase(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void AdvanceHealthPhase(CStateManager& mgr);
  void ConnectPhaseAdvanced(const TPhaseAdvancedCallback& callback);
  const CCreatureHealthGOC* GetCreatureHealthComponent(const CStateManager& mgr) const;
  const CAnimationControllerGOC* GetAnimationControllerGOC(const CStateManager& mgr) const;
  float GetHealthRemainingInCurrentPhase(const CStateManager& mgr) const;
  void HandleSetHealthPhaseToDesired(CStateManager& mgr, const CAnimUserNotify& notify);

  inline float GetTotalHealth() const { return mTotalHealth; } // the name is a guess

private:
  TUniqueId mCreatureHealthId;
  TUniqueId mAnimationControllerId;
  rstl::vector< TPhaseAdvancedCallback > mPhaseAdvancedCallbacks;
  int mCurrentPhase; // from 1; the name is a guess
  float mTotalHealth;
};
CHECK_SIZEOF(CHealthPhasesGOC, 0x80);
