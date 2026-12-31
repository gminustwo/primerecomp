#pragma once

#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "types.h"

class CAnimationControllerGOC;
class CCreatureTargetingGOC;
class CFSMProperties;
class CFiniteStateMachineInstance;

class CCreatureAmbushBehaviorGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreatureAmbushBehaviorGOC);

  CCreatureAmbushBehaviorGOC(SGOComponentInfo& info);
  ~CCreatureAmbushBehaviorGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_ForceAmbush(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ForceDormant(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ForceWatch(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  bool CacheRequiredComponents();
  void ConnectFunctors(CStateManager& mgr);
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  const CAnimationControllerGOC* GetAnimationControllerGOC(const CStateManager& mgr) const;
  const CCreatureTargetingGOC* GetCreatureTargetingGOC(const CStateManager& mgr) const;
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  bool ShouldAmbush(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ShouldWatch(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ShouldGoDormant(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ForcedIntoBehavior(CStateManager& mgr, const CFSMProperties& properties) const;
  void Update(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void Dormant(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  void Watch(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  void Ambush(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  void AmbushSubflow(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  inline void ClearForced();

public:
  inline bool IsDormant() const { return mDormant; } // the name is a guess

private:

private:
  TUniqueId mAnimationControllerId;
  TUniqueId mCreatureTargetingId;
  bool mForcedDormant;
  bool mForcedWatch;
  bool mForcedAmbush;
  bool mDormant;
};
CHECK_SIZEOF(CCreatureAmbushBehaviorGOC, 0x80);
