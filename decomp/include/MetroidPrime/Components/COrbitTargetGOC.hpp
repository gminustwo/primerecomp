#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/intrusive_list_hook.hpp"
#include "MetroidPrime/Typedefs/OrbitPositionControl/IOrbitPositionControl.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CAnimUserNotify;

// The names of the fields are guesses.
class COrbitTargetGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(COrbitTargetGOC);

  COrbitTargetGOC(SGOComponentInfo& info);
  ~COrbitTargetGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  void AddAnimationUserEventHandlers(CStateManager& mgr);
  void UpdateThinkHandle();
  rstl::single_ptr< ISlot > NotifyStartTargeting(CStateManager& mgr, const NScriptMsg::SOriginator& originator,
                                                 TFunctorR< void, CStateManager&, const int > onEnd);
  void RestartLockOnEffect(CStateManager& mgr);
  void NotifyEndTargeting(CStateManager& mgr, int reason);
  void EndLockOnEffect(CStateManager& mgr);
  int GetIndexHintFromPosition(const CStateManager& mgr, const CVector3f& position) const; // or -1
  void HandleDisableEvent(CStateManager& mgr, const CAnimUserNotify& notify);
  void HandleOverrideOrbitPosition(CStateManager& mgr, const CAnimUserNotify& notify);
  static COrbitTargetGOC* OrbitTargetFromEntityId(CStateManager& mgr, const TUniqueId& id);
  static const COrbitTargetGOC* GetOrbitTargetFromEntityId(const CStateManager& mgr, const TUniqueId& id);
  NScriptMsg::EScriptLink GetCameraMagnetScriptLink() const;
  CVector3f GetOrbitPosition(const CStateManager& mgr, int index) const;
  void NotifyIsParentOfActiveAimTarget();
  void NotifyIsNoLongerParentOfActiveAimTarget();

  // The game inlines it; the name is a guess.
  inline const COrbitTargetGOC* GetNextTarget() const { return mLinkTargetable.mNext; }

private:
  TFrameSignal::slot mThinkSlot;
  float mTimeOffScreen;
  int mActiveAimTargets; // that lead to it
  TUniqueId mTouchableId;
  rstl::auto_ptr< IOrbitPositionControl > mPositionControl;
  TSignalR< void, CStateManager&, const int > mEndTargetingSignal;
  float mLockOnTime;
  bool mLockOnEffect; // whether it is running

public: // the lists of the objects name it, and the name is the game's
  rstl::intrusive_list_hook< COrbitTargetGOC, 0, true > mLinkTargetable;

private:
  char xe0_[0x20];
};
CHECK_SIZEOF(COrbitTargetGOC, 0x100);
