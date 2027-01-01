#pragma once

#include "Kyoto/CSortedFunctor.hpp"
#include "MetroidPrime/CAnimationControllerProxy.hpp"
#include "MetroidPrime/CAnimationMovementHandler.hpp"
#include "MetroidPrime/CAnimationUserEventRouter.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CProceduralAnimManager.hpp"
#include "MetroidPrime/CProceduralAnimationInfo.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/NAnimationController.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/CRenderMethodAnim.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAnimScriptNotify;
class CAnimUserNotify;
class CAnimationController;
class CFSMProperties;
class CFiniteStateMachineInstance;
class CQuaternion;
struct SLdrRealActionPayload;
struct SLdrSetAllowRenderPayload;
namespace NResetObject {
class SResetContext;
}

// An actor with a character whose animations a state machine chooses. The names of the fields, of the callbacks' types and of
// the enums' values are guesses.
class CAnimationControllerGOC : public CGameObjectComponent {
public:
  // Who comes first of those that are called.
  enum EAnimationRotationPriority { kARP_First };
  enum EAnimationDisplacementPriority { kADP_First };
  enum EUpdateProceduralAnimationPriority { kUPAP_First };
  enum EShouldRenderFlags { kSRF_No, kSRF_Yes };

  typedef TFunctorR< void, CStateManager&, const CQuaternion& > TRotationCallback;
  typedef TFunctorR< void, CStateManager&, const CVector3f& > TDisplacementCallback;
  typedef TFunctorR< const CProceduralAnimationInfo, CStateManager&, const float > TProceduralAnimationCallback;
  typedef TFunctorR< void, CStateManager&, const float > TFSMUpdateCompletedCallback;
  typedef TFunctorR< const NAnimationController::EAnimationFacing, const CStateManager& > TAnimationFacingCallback;
  typedef CAnimationController::TParameterDataRemapFunctor TAnimationRemapper;

  COMPONENT_CASTS(CAnimationControllerGOC);

  CAnimationControllerGOC(SGOComponentInfo& info);
  ~CAnimationControllerGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_RestoreDefaultTurnSpeed(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_FreezePlayback(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetTurnSpeed(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload);
  void OnAction_SetPlaybackRateModifier(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload);
  void OnAction_SetAllowRender(CStateManager& mgr, const CScriptMsg& msg, const SLdrSetAllowRenderPayload& payload);
  void OnAction_UnfreezePlayback(CStateManager& mgr, const CScriptMsg& msg);

  void AfterThink(CStateManager& mgr, float dt);
  void PostPhysicsUpdate(CStateManager& mgr, float dt);
  void Think(CStateManager& mgr, float dt);
  void UpdateRenderState(const CStateManager& mgr);

  // Called when an animation turns or moves the actor, in order of the priorities.
  void ConnectAnimationRotation(const TRotationCallback& callback, EAnimationRotationPriority priority);
  void ConnectAnimationDisplacement(const TDisplacementCallback& callback, EAnimationDisplacementPriority priority);
  // Asked every frame until one gives an offset.
  void ConnectUpdateProceduralAnimation(const TProceduralAnimationCallback& callback,
                                        EUpdateProceduralAnimationPriority priority);
  void ConnectAnimationFSMUpdateCompleted(const TFSMUpdateCompletedCallback& callback);
  void ConnectGetAnimationFacing(const TAnimationFacingCallback& callback);
  void SetAnimationRemapper(const TAnimationRemapper& remapper);

  CAnimationController& AnimationController();
  const CAnimationController& GetAnimationController() const;
  CChar* Character();
  const CChar* GetCharacter() const;
  void RestoreDefaultTurnSpeed();
  void SetPlaybackRateModifier(float modifier); // from 0 to 10
  float GetCurrentPlaybackRate() const;
  float GetBasePlaybackRate() const;
  void UseAlternateSkin(uint name);
  void RestoreDefaultSkin();

  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);

  inline CAnimationControllerProxy* GetProxy() const { return mProxy.get(); } // the name is a guess
  // The same goes for these.
  inline const CAnimationMovementHandler& GetMovementHandler() const { return mMovementHandler; }
  inline CAnimationMovementHandler& MovementHandler() { return mMovementHandler; }
  inline CAnimationUserEventRouter& UserEventRouter() { return mUserEventRouter; }
  inline CRenderMethodAnim* RenderMethod() const { return mRenderMethod.get(); } // the name is a guess
  inline void SetRestoreSkinOnReset(bool restore) { mRestoreSkinOnReset = restore; } // this one too

private:
  void AddAnimationUserEventHandlers();
  void SortPrioritizedFunctorLists();
  void SetFunctorsActive(bool active);
  void SetActiveAnimationMovementHandle(bool active);
  void SetActiveAnimationEventHandles(bool active);
  void ApplyNewShouldRenderSettingIfNeeded(CStateManager& mgr, EShouldRenderFlags render);
  void NotifyShouldRenderChanged(CStateManager& mgr, EShouldRenderFlags render);
  void NotifyAnimationFSMUpdated(CStateManager& mgr, float dt);
  void NotifyAnimationRotation(CStateManager& mgr, CQuaternion& rotation);
  void NotifyAnimationDisplacement(CStateManager& mgr, CVector3f& displacement);
  const CProceduralAnimationInfo UpdateProceduralAnimation(CStateManager& mgr, float dt);

  void AnimationFacingDirectionChanged(CStateManager& mgr, const CVector3f& direction);
  void HandlePlayerDeathfall(CStateManager& mgr, const CVector3f& position);
  void SetAnimationMovementConstraintFlags(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  void ModifyAnimationMovementTranslation(CStateManager& mgr, float dt);
  void RouteAnimationUserEvent(CStateManager& mgr, const CAnimUserNotify& notify);
  void HandleScriptEvent(CStateManager& mgr, const CAnimScriptNotify& notify);
  void HandleEnableVisibilityState(CStateManager& mgr, const CAnimUserNotify& notify);
  void HandleDisableVisibilityState(CStateManager& mgr, const CAnimUserNotify& notify);
  void HandleUseAltParameterDatabase(CStateManager& mgr, const CAnimUserNotify& notify);
  void HandleRestoreDefaultSkin(CStateManager& mgr, const CAnimUserNotify& notify);
  void HandleChangeSkin(CStateManager& mgr, const CAnimUserNotify& notify);
  void HandleSelectSubCharacter(CStateManager& mgr, const CAnimUserNotify& notify);
  void HandleIgnoreTimeDilation(CStateManager& mgr, const CAnimUserNotify& notify);

  TFrameSignal::slot mThinkSlot;
  TFrameSignal::slot mAfterThinkSlot;
  TFrameSignal::slot mPostPhysicsUpdateSlot;
  TRenderStateSignal::slot mUpdateRenderStateSlot;
  rstl::single_ptr< ISlot > mMovementSlot;
  rstl::single_ptr< ISlot > mUserEventSlot;
  rstl::single_ptr< ISlot > mScriptEventSlot;
  rstl::single_ptr< ISlot > mPlayerDeathFallSlot;
  CProceduralAnimManager mProceduralAnimManager;
  rstl::single_ptr< CAnimationControllerProxy > mProxy;
  rstl::rc_ptr< CRenderMethodAnim > mRenderMethod;
  CAnimationMovementHandler mMovementHandler;
  CAnimationUserEventRouter mUserEventRouter;
  rstl::vector< CSortedFunctor< TRotationCallback > > mRotationCallbacks;
  rstl::vector< CSortedFunctor< TDisplacementCallback > > mDisplacementCallbacks;
  rstl::vector< CSortedFunctor< TProceduralAnimationCallback > > mProceduralAnimationCallbacks;
  rstl::vector< TFSMUpdateCompletedCallback > mFSMUpdateCompletedCallbacks;
  TAnimationFacingCallback mAnimationFacingCallback;
  TAnimationRemapper mAnimationRemapper;
  float mFreezeBlend; // 0 to 1: how much of its playback rate it has lost
  float mPlaybackRateModifier;
  float mTimeSinceIgnoringDilation; // back to the level's time within half a second; less than zero when it's done
  EShouldRenderFlags mCurrentShouldRender;
  EShouldRenderFlags mWantedShouldRender;
  bool mPlaybackFrozen;
  bool mRestoreSkinOnReset;
  bool mCallbacksUnsorted;
  bool mIgnoreTimeDilation;
};
CHECK_SIZEOF(CAnimationControllerGOC, 0x2c0);
