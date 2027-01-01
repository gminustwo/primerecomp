#pragma once

#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/NCreaturePasDefs.hpp"
#include "MetroidPrime/NCreatureUtils.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "types.h"

namespace NCreaturePasDefs {
enum EScriptedOneShotAnimation : int; // 0 surely is none
}

struct SLdrIntActionPayload;
class CAnimationControllerGOC;
class CAnimationControllerProxy;
class CFSMProperties;
class CFiniteStateMachineInstance;

class CCreatureScriptedAnimationBehaviorGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreatureScriptedAnimationBehaviorGOC);

  CCreatureScriptedAnimationBehaviorGOC(SGOComponentInfo& info);
  ~CCreatureScriptedAnimationBehaviorGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_PlayScriptedOneShotAnim(CStateManager& mgr, const CScriptMsg& msg, const SLdrIntActionPayload& payload);

  void SetOneShotAnimation(NCreaturePasDefs::EScriptedOneShotAnimation animation);
  bool SetupRequiredComponents(const CStateManager& mgr);
  void ConnectFunctors(CStateManager& mgr);
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  void ClearOneShotAnimation();
  void ScriptedOneShotAnimation(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  bool ShouldPlayScriptedOneShotAnimation(CStateManager& mgr, const CFSMProperties& properties) const;
  void ClearScriptedOneShotAnimation(CStateManager& mgr, const CFSMProperties& properties, float dt);
  const CAnimationControllerGOC* GetAnimationControllerComponent(const CStateManager& mgr) const;
  CAnimationControllerProxy* GetAnimationControllerProxy(const CStateManager& mgr) const;

  inline int GetOneShotAnimation() const { return mOneShotAnimation; } // the name is a guess

private:
  TUniqueId mAnimationControllerId;
  int mOneShotAnimation;
};
CHECK_SIZEOF(CCreatureScriptedAnimationBehaviorGOC, 0x80);
