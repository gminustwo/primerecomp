#pragma once

#include "MetroidPrime/Components/CCreatureProjectileLauncherGOC.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "MetroidPrime/Typedefs/ProjectileInaccuracy/IProjectileInaccuracy.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CCreatureTargetingGOC;
class CLineOfSightGOC;
class CAnimUserNotify;
class CDataEnumValue;
class CTransform4f;
class CVector3f;
struct SLdrProjectileLauncherTargetInaccuracyPayload;

namespace NProjectileLauncher {
enum EProjectileLauncherTargetInaccuracy : int { kPLT_All, kPLT_NotLinked, kPLT_Linked, kPLT_None };
} // namespace NProjectileLauncher

class CAnimationControllerGOC;
class CCreatureAimingGOC;
class CCreatureDeployActionBehaviorGOC;
class CFSMProperties;
class CFiniteStateMachineInstance;

class CCreatureProjectileLauncherGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreatureProjectileLauncherGOC);

  CCreatureProjectileLauncherGOC(SGOComponentInfo& info);
  ~CCreatureProjectileLauncherGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  const CCreatureTargetingGOC* GetCreatureTargetingGOC(const CStateManager& mgr) const;
  const CLineOfSightGOC* GetLineOfSightGOC(const CStateManager& mgr) const;
  void OnAction_SetRangedTargetInaccuracyType(CStateManager& mgr, const CScriptMsg& msg,
                                              const SLdrProjectileLauncherTargetInaccuracyPayload& payload);
  bool SetupRequiredComponents(const CStateManager& mgr);
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  void AddAnimationUserEventHandlers(CStateManager& mgr);
  void ResetAccuracyBoost();
  void LaunchProjectileType(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  const CCreatureAimingGOC* GetCreatureAimingGOC(const CStateManager& mgr) const;
  void LaunchProjectile(CStateManager& mgr, const CTransform4f& xf, const int type);
  void LaunchProjectile(CStateManager& mgr, const int node, const int type);
  void HandleLaunchProjectileType(CStateManager& mgr, const CAnimUserNotify& notify);
  void HandleLaunchProjectileForActionId(CStateManager& mgr, const CAnimUserNotify& notify);
  void SetAimBias(const uint bias);
  const CCreatureDeployActionBehaviorGOC* GetCreatureDeployActionBehaviorGOC(const CStateManager& mgr) const;
  void LaunchProjectileForActionId(CStateManager& mgr, const int node, const CDataEnumValue& action);
  void LaunchProjectileForActionId(CStateManager& mgr, const CTransform4f& xf, const CDataEnumValue& action);
  const CAnimationControllerGOC* GetAnimationControllerComponent(const CStateManager& mgr) const;
  bool CanUseInaccuracyForTarget(const CStateManager& mgr, const TUniqueId id) const;
  bool TargetIsLinked(const CStateManager& mgr, const TUniqueId id) const;
  bool AdjustArcProjectileUsingInaccuracy(CStateManager& mgr, const CVector3f& up, const CVector3f& origin,
                                          const float gravity, CVector3f& velocity, CVector3f& target);
  void SetInaccuracyTargetType(const NProjectileLauncher::EProjectileLauncherTargetInaccuracy type);
  void ConnectOverrideProjectileTypeFunctor(const TFunctorR< const int, const CStateManager& >& callback);

private:
  TUniqueId mAnimationControllerId;
  TUniqueId mTargetingId;
  TUniqueId mLineOfSightId;
  TUniqueId mAimingId;
  TUniqueId mDeployActionBehaviorId;
  rstl::ncrc_ptr< IProjectileInaccuracy > mInaccuracy;
  NProjectileLauncher::EProjectileLauncherTargetInaccuracy mTargetInaccuracy;
  TFunctorR< const int, const CStateManager& > mOverrideProjectileType;
};
CHECK_SIZEOF(CCreatureProjectileLauncherGOC, 0xc0);
