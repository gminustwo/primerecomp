#pragma once

#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/NCreaturePasDefs.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAnimationControllerGOC;
class CFSMProperties;
class CFiniteStateMachineInstance;
class CRespawnGOC;

class CCreatureDespawnBehaviorGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreatureDespawnBehaviorGOC);

  static const NScriptMsg::EScriptEvent skSE_DespawnEnded;

  CCreatureDespawnBehaviorGOC(SGOComponentInfo& info);
  ~CCreatureDespawnBehaviorGOC() override; // inline in the game
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;

  void OnAction_Despawn(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  typedef TFunctorR< void, CStateManager& > TFinalizeDespawnCallback;
  void CacheComponentIds();
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  const bool IsTargetable() const;
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  bool ShouldStartDespawn(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ShouldPlayDespawnAnimation(CStateManager& mgr, const CFSMProperties& properties) const;
  void DespawnStarted(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void DespawnEnded(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void Despawn(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  void Despawned(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  CAnimationControllerGOC* AnimController(CStateManager& mgr) const;
  CRespawnGOC* RespawnGOC(CStateManager& mgr) const;
  const CRespawnGOC* GetRespawnGOC(CStateManager& mgr) const;
  void FinalizeDespawn(CStateManager& mgr);
  void ConnectFinalizeDespawn(const TFinalizeDespawnCallback& callback);
  void SetDespawnVariation(NCreaturePasDefs::EDespawnVariation arg);
  inline void Clear();

  // The game inlines it; the name is a guess.
  inline bool IsInDespawn() const { return mDespawning || mDespawned; }
  inline NCreaturePasDefs::EDespawnVariation GetDespawnVariation() const { return mVariation; }

  inline void SetShouldDespawn() { mShouldDespawn = true; } // the name is a guess

private:
  rstl::vector< TFinalizeDespawnCallback > mFinalizeDespawn;
  TUniqueId mAnimationControllerId;
  TUniqueId mRespawnId;
  uint x58_;
  NCreaturePasDefs::EDespawnVariation mVariation;
  bool mShouldDespawn;
  bool mDespawning;
  bool mDespawned;
  bool mHasComponents;
};
CHECK_SIZEOF(CCreatureDespawnBehaviorGOC, 0x80);
