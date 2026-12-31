#pragma once

#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/Typedefs/AimTargeting/IAimTargeting.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAnimUserNotify;
class CDataEnumValue;
class CEntityGOC;
class CFSMProperties;
class CFiniteStateMachineInstance;
class IAimTargeting;

namespace NResetObject {
class SResetContext;
}

class CAnimationControllerGOC;
class CChar;
class CCreatureTargetingGOC;
struct SLdrDataEnumValueActionPayload;

class CCreatureAimingGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreatureAimingGOC);

  CCreatureAimingGOC(SGOComponentInfo& info);
  ~CCreatureAimingGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  CTransform4f GetCurrentAimTransformWR(const CStateManager& mgr) const;
  float GetTimeAimingAtTarget() const;
  CVector3f GetAimTargetPosition(const CStateManager& mgr, const CEntityGOC& target) const;
  void OnAction_SetAimTargeting(CStateManager& mgr, const CScriptMsg& msg,
                                const SLdrDataEnumValueActionPayload& payload);
  enum EAimState { kAS_None, kAS_Aiming, kAS_Stopping }; // the names are guesses

  typedef TFunctorR< const CVector3f, const CStateManager& > TGetAimPositionOverrideCallback;

  typedef TFunctorR< const CRelAngle, const CStateManager& > TGetAimSpeedOverrideCallback;

  typedef TFunctorR< const float, const CStateManager& > TGetAimLeadTimeOverrideCallback;

  inline CChar* FindCharacter(const CStateManager& mgr) const; // the game inlines these, the names are guesses

  inline void ResetAim();

  inline void UpdateAimAngles();
  void BeforeThink(CStateManager& mgr, float dt);
  bool CacheRequiredComponents();
  void CacheOptionalComponents();
  const CAnimationControllerGOC* GetAnimationControllerGOC(const CStateManager& mgr) const;
  void ConnectFunctors(CStateManager& mgr);
  void AddAnimationUserEventHandlers(CStateManager& mgr);
  void UpdateBeforeThinkHandle();
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  void ChangeAimTargeting(const CDataEnumValue& name);
  bool IsAiming() const;
  CTransform4f GetAimReferenceTransformWR(const CStateManager& mgr) const;
  CTransform4f GetDesiredAimTransformWR(const CStateManager& mgr) const;
  CVector3f CalculateDesiredAimDirectionLocal(const CStateManager& mgr) const;
  bool IsAimingAtTarget() const;
  bool IsAimingAtTarget(CStateManager& mgr, const CFSMProperties& properties) const;
  void ConnectGetAimPositionOverrideFunctor(const TFunctorR< const CVector3f, const CStateManager& >& callback);
  void DisconnectGetAimPositionOverrideFunctor();
  void ConnectGetAimSpeedOverrideFunctor(const TFunctorR< const CRelAngle, const CStateManager& >& callback);
  void DisconnectGetAimSpeedOverrideFunctor();
  void ConnectGetAimLeadTimeOverrideFunctor(const TFunctorR< const float, const CStateManager& >& callback);
  void DisconnectGetAimLeadTimeOverrideFunctor();
  const CCreatureTargetingGOC* GetCreatureTargetingGOC(const CStateManager& mgr) const;
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  void StartAiming(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void StartAiming(CStateManager& mgr);
  void StopAiming(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void StopAiming(CStateManager& mgr);
  void HandleUpdateAimGrid(CStateManager& mgr, const CAnimUserNotify& notify);
  void HandleSnapAimGrid(CStateManager& mgr, const CAnimUserNotify& notify);
  void HandleDisableAimLeading(CStateManager& mgr, const CAnimUserNotify& notify);
  bool IsAimingInDefaultDirection() const;
  const CRelAngle GetAimSpeed(const CStateManager& mgr) const;
  const float GetAimLeadTime(const CStateManager& mgr) const;
  rstl::rc_ptr< IAimTargeting > GetCurrentAimTargeting() const;
  void StartAimAnimation(CStateManager& mgr);
  void StopAimAnimation(CStateManager& mgr);
  void UpdateAimDirection(CStateManager& mgr, float dt);
  void UpdateLinkedAimTransform(CStateManager& mgr);
  void UpdateAimGrid(CStateManager& mgr);

private:
  TFrameSignal::slot mBeforeThinkSlot;
  TUniqueId mAnimationControllerId;
  TUniqueId mCreatureTargetingId;
  TUniqueId mLinkedObjectId;
  int mAimAnimation;
  int mYawVariable;
  int mPitchVariable;
  int mHoldAimGridState;
  int mAimNode;
  int mReferenceNode;
  EAimState mState;
  CVector3f mAimDirection;
  float mYaw;
  float mPitch;
  float mTimeAimingAtTarget;
  float mTimeNotAimingAtTarget;
  rstl::vector< rstl::rc_ptr< IAimTargeting > > mAimTargeting;
  int mCurrentAimTargeting;
  TGetAimPositionOverrideCallback mGetAimPositionOverride;
  TGetAimSpeedOverrideCallback mGetAimSpeedOverride;
  TGetAimLeadTimeOverrideCallback mGetAimLeadTimeOverride;
  bool mAimLeading;
  char x141_[0x3f];
};
CHECK_SIZEOF(CCreatureAimingGOC, 0x180);
