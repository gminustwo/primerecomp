#pragma once

#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/NCreaturePasDefs.hpp"
#include "MetroidPrime/NCreatureUtils.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "types.h"

struct SLdrIntActionPayload;
class CAnimationControllerGOC;
class CAnimationControllerProxy;
class CFSMProperties;
class CFiniteStateMachineInstance;

class CCreatureHecklerBehaviorGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreatureHecklerBehaviorGOC);

  CCreatureHecklerBehaviorGOC(SGOComponentInfo& info);
  inline ~CCreatureHecklerBehaviorGOC() override {}
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetScriptedHeckleAnimation(CStateManager& mgr, const CScriptMsg& msg,
                                           const SLdrIntActionPayload& payload);
  void OnAction_PlayScriptedHeckleAnimation(CStateManager& mgr, const CScriptMsg& msg);

  bool SetupRequiredComponents(const CStateManager& mgr);
  void ConnectFunctors(CStateManager& mgr);
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  void SetScriptedHeckleAnimation(NCreaturePasDefs::EScriptedHeckleAnimation animation);
  void RequestScriptedHeckle(CStateManager& mgr);
  bool ShouldHeckle(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ShouldScriptedHeckle(CStateManager& mgr, const CFSMProperties& properties) const;
  void ClearRequestedScriptedHeckle(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void Heckle(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  void Heckler(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  void ResetRandomDelay(CStateManager& mgr);
  const CAnimationControllerGOC* GetAnimationControllerComponent(const CStateManager& mgr) const;
  CAnimationControllerProxy* GetAnimationControllerProxy(const CStateManager& mgr) const;

  inline int GetScriptedAnimation() const { return mScriptedAnimation; } // the name is a guess

private:
  TUniqueId mAnimationControllerId;
  float mDelay;
  int mScriptedAnimation;
  bool mHeckling;
  bool mScriptedRequested;
};
CHECK_SIZEOF(CCreatureHecklerBehaviorGOC, 0x80);
