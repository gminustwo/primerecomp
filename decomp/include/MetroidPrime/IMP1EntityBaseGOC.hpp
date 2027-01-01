#pragma once

#include "MetroidPrime/CGameObjectComponent.hpp"
#include "rstl/intrusive_list_hook.hpp"
#include "types.h"

class CEntityMP1;

// The component that carries one of the GameCube game's entities into Remastered's object
// system, and translates its script messages and states both ways.
class IMP1EntityBaseGOC : public CGameObjectComponent {
public:
  IMP1EntityBaseGOC(SGOComponentInfo& info);
  ~IMP1EntityBaseGOC() override;
  EComponentInterfaceType GetInterfaceType() const override;
  void* TypesMatch(int type) const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  virtual NScriptMsg::EScriptAction TranslateScriptMessageToAction(EScriptObjectMessage msg,
                                                                   bool b) const;
  virtual EScriptObjectMessage TranslateScriptActionToMessage(NScriptMsg::EScriptAction action,
                                                              bool b) const;
  virtual NScriptMsg::EScriptEvent TranslateScriptStateToEvent(EScriptObjectState state) const;
  virtual EScriptObjectState TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const;
  virtual bool CanTranslateScriptStateToEvent(EScriptObjectState state) const;

  CEntityMP1* EntityMP1();
  const CEntityMP1* GetEntityMP1() const;
  void SetEntityMP1(CEntityMP1* entity);
  void TranslateAndAcceptScriptMessage(const CScriptMsg& msg, CStateManager& mgr);
  void TranslateAndSendScriptMessages(EScriptObjectState state, CStateManager& mgr,
                                      EScriptObjectMessage msg);
  void TranslateAndSendScriptMessagesForConnection(const SConnection& connection,
                                                   CStateManager& mgr, EScriptObjectMessage msg);
  void PrePhysicsUpdate(CStateManager& mgr, float dt);
  void PostPhysicsUpdate(CStateManager& mgr, float dt);
  void TransformChanged(const CEntityGOC& entity);

  // Copies of the entity's own flags, kept where the lists of components can see them. Set
  // directly by the entity; the names are guesses.
  CEntityMP1* mEntityMP1;
  uchar mIsAi : 1;
  uchar mIsCamera : 1;
  uchar mCanTouch : 1; // it wants Touch calls and is active
  uchar mInSortedLists : 1;
  uchar mBoundsWithoutRender : 1;
  uchar mEntityActive : 1;
  uchar mRenderActive : 1;
  uchar x48_7 : 1;

  // The lists of the objects name them, and the names are the game's.
  typedef rstl::intrusive_list_hook< IMP1EntityBaseGOC, 0, true > THook;
  THook mLinkEntityMP1;
  THook mLinkActorMP1;
  THook mLinkPhysicsActorMP1;
  THook mLinkGameCameraMP1;
  THook mLinkListeningAiMP1;
  THook mLinkAiWaypointMP1;
  THook mLinkPlatformAndDoorMP1;
  THook mLinkDockMP1;
  THook mLinkGrapplePointMP1;
  THook mLinkRoomAcousticsMP1;
  THook mLinkTriggerMP1;
};
CHECK_SIZEOF(IMP1EntityBaseGOC, 0x100);
