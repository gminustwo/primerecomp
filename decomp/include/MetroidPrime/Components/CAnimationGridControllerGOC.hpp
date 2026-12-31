#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/Typedefs/AnimationGridDriver/IAnimationGridDriver.hpp"
#include "rstl/auto_ptr.hpp"
#include "types.h"

class CAnimUserNotify;
class CChar;

class CAnimationGridControllerGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CAnimationGridControllerGOC);

  CAnimationGridControllerGOC(SGOComponentInfo& info);
  ~CAnimationGridControllerGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_TrackTarget4(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ClearTrackedTarget(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_TrackTarget3(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_TrackTarget7(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StopUpdating(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_TrackTarget6(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_TrackTarget2(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_TrackTarget5(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ResetAnim(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_BeginUpdating(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_TrackTarget1(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_TrackTarget9(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_TrackTarget8(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  bool PlayAnimation(CStateManager& mgr);
  void OnAnimGridEvent(CStateManager& mgr, IAnimationGridDriver::ELogicEvent event);
  void UpdateLinkedCharacterIfNeeded(CStateManager& mgr);
  CChar* CharacterForComponent(TUniqueId id, CStateManager& mgr) const;
  static void OnUserEvent(void* data, const CAnimUserNotify& notify);
  void BeginUpdating(CStateManager& mgr);
  void StopUpdating(CStateManager& mgr);
  bool IsAnimationPlaying(CStateManager& mgr) const;
  // The first is 0; -1 for none.
  void TrackTarget(CStateManager& mgr, int target);

private:
  TFrameSignal::slot mThinkSlot;
  rstl::auto_ptr< IAnimationGridDriver > mDriver;
  TUniqueId mCharacterId;     // this component if a provider gives the parameters
  TUniqueId mParamProviderId;
  int mAnim;
  int mTarget;
  char xa0_[0x20]; // never used
};
CHECK_SIZEOF(CAnimationGridControllerGOC, 0xc0);
