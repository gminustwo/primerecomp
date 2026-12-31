#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CDamageInfo.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/NContactUtils.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/Typedefs/HitReactionLogic/IHitReactionLogic.hpp"
#include "rstl/array.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CDamageDescriptor;
class CAnimationControllerGOC;
class CCreatureHealthGOC;
class CCreatureMovementGOC;
class CDamageInfo;
class CFSMProperties;
class CFiniteStateMachineInstance;
class CTakeDamageGOC;
class CVector3f;

class CCreatureIceDamageGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreatureIceDamageGOC);

  CCreatureIceDamageGOC(SGOComponentInfo& info);
  ~CCreatureIceDamageGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  enum EIceState { kIS_None, kIS_Cooling, kIS_Frozen, kIS_Thawing }; // the names are guesses
  bool CacheRequiredComponents();
  void ConnectFunctors(CStateManager& mgr);
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  void UpdateIceState(CStateManager& mgr, const float dt);
  void Freeze(CStateManager& mgr);
  void Thaw(CStateManager& mgr);
  const CCreatureMovementGOC* GetCreatureMovementGOC(const CStateManager& mgr) const;
  const CCreatureHealthGOC* HealthGOC(CStateManager& mgr);
  const CAnimationControllerGOC* AnimationControllerGOC(CStateManager& mgr) const;
  const CCreatureMovementGOC* CreatureMovementGOC(CStateManager& mgr);
  void ResetFrost(CStateManager& mgr);
  void HandleDamaged(CStateManager& mgr, const rstl::array< float, 5 >& damage, const float health,
                     const TUniqueId attacker, const CDamageInfo& info, const TUniqueId hit);
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  void CacheKnockbackInfo(const CStateManager& mgr, const CVector3f& direction, const TUniqueId id,
                          const NContactUtils::EContactZone zone, const CDamageInfo& damage);
  const NContactUtils::EContactZone CalculateContactZone(const CStateManager& mgr, const TUniqueId id,
                                                         const NContactUtils::EContactZone zone,
                                                         const CDamageDescriptor& damage) const;
  void IncreaseFrost(CStateManager& mgr);
  const CCreatureHealthGOC* GetHealthGOC(const CStateManager& mgr) const;
  bool ShouldFreeze(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ShouldThaw(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsFrozen(CStateManager& mgr, const CFSMProperties& properties) const;
  void Frozen(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt);
  void Thawing(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt);
  void IceReaction(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt);
  const CAnimationControllerGOC* GetAnimationControllerGOC(const CStateManager& mgr) const;
  const CTakeDamageGOC* GetTakeDamageGOC(const CStateManager& mgr) const;
  const CTakeDamageGOC* TakeDamageGOC(CStateManager& mgr) const;

private:
  TFrameSignal::slot mThinkSlot;
  rstl::auto_ptr< IHitReactionLogic > mLogic;
  TUniqueId mAnimationControllerId;
  TUniqueId mTakeDamageId;
  TUniqueId mHealthId;
  TUniqueId mMovementId;
  CTransform4f mAttackerTransform;
  uint mOldMovementFlags;
  NContactUtils::EContactZone mContactZone;
  CVector3f mKnockbackDirection;
  rstl::optional_object< CDamageInfo > mDamageInfo;
  int mFrostCount;
  rstl::reserved_vector< int, 5 > mFrostEffects;
  float mCold;
  EIceState mState;
  float mFrozenTime;
  float mFallSpeed;
  float mPlaybackRate;
  bool mShouldFreeze;
  bool mShouldThaw;
};
CHECK_SIZEOF(CCreatureIceDamageGOC, 0x280);
