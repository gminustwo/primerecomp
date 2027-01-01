#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

struct SLdrIntActionPayload;

class CAnimatedSpriteGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CAnimatedSpriteGOC);

  CAnimatedSpriteGOC(SGOComponentInfo& info);
  ~CAnimatedSpriteGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StopAnimating(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StartAnimating(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_UpdateFromSource(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetFrame(CStateManager& mgr, const CScriptMsg& msg, const SLdrIntActionPayload& payload);

  void Think(CStateManager& mgr, float dt);
  void InitializeFromScriptData(CStateManager& mgr);
  void UpdateFromSource(CStateManager& mgr);
  void SetToFrame(int frame);
  void SetAutoAnimate(bool animate);
  void ModifyAndWrapCurrentFrame(int change);
  void QueueSetFrameAction(TUniqueId sender, int frame);

private:
  TFrameSignal::slot mThinkSlot;
  TUniqueId mRender; // the names are guesses
  int mFrame;
  int mFrameCount;
  float mFrameTime;
  float mTimeLeft;
  bool mAutoAnimate;
  TUniqueId mSource;
  char x9c_[0x24]; // never used
};
CHECK_SIZEOF(CAnimatedSpriteGOC, 0xc0);
