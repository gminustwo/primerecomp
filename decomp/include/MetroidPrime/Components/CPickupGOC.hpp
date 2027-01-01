#pragma once

#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CManagedEmitterEffectModule.hpp"
#include "Kyoto/Particles/CParticleExternalData.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "MetroidPrime/CDamageResult.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/CTakeDamageGOC.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/intrusive_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/shared_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CAudioSoundEffect;
class CColor4f;
class CRenderGOC;
class ITouchableGOC;
struct SLdrPickup;

// Something to collect: what it adds to the inventory, how it appears, flies to the player and goes away.
class CPickupGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CPickupGOC);

  CPickupGOC(SGOComponentInfo& info);
  ~CPickupGOC() override;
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

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DisableTouch(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ForcePickedUp(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_FadeOut(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EnableTouch(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ActivateAndSpawn(CStateManager& mgr, const CScriptMsg& msg);

  enum EIsForcePickup : int { kIFP_No, kIFP_Yes }; // the values' names are guesses

  void Think(CStateManager& mgr, float dt);
  void UpdateRenderState(const CStateManager& mgr);
  void EntityLoaded_SharedWithGenerationReset(CStateManager& mgr);

  void AreaEntitiesLoaded_SharedWithGenerationReset(CStateManager& mgr);

  rstl::single_ptr< ISlot > AddStartedMovementSignal(const TFunctorR< void, const TUniqueId& >& functor);
  void UpdateStateFromScriptData(const SLdrPickup& data);
  void SetupIdleEffect(CStateManager& mgr);
  void SetupTouchBounds(CStateManager& mgr);
  void BuildPrimitiveShapeList();
  void SetVisible(CStateManager& mgr, bool visible);
  void SetupMovementEffects(CStateManager& mgr);
  inline void StopMovementSound();
  inline void DestroyMovementEffect();
  void UpdateMovementParticle(const CStateManager& mgr, float dt);
  void RespawnCleanup();
  void DeleteObjectRequest(CStateManager& mgr);
  void MoveOrStartAcquireSequence(CStateManager& mgr, TUniqueId acquirer, EIsForcePickup force);
  bool IsLive() const;
  void UpdateMovement(CStateManager& mgr, float dt);
  void UpdatePickupFade(CStateManager& mgr);
  void HandlePickupFadeIn(CStateManager& mgr);
  void HandlePickupFadeIdle(CStateManager& mgr);
  void HandlePickupFadeOut(CStateManager& mgr);
  void SetObjectOpacity(CStateManager& mgr, float opacity);
  void SetRenderGOCModulateColor(CRenderGOC& render, const CColor4f& color);
  inline bool CanBeAcquired() const;
  void Touch(CStateManager& mgr, ITouchableGOC& self, ITouchableGOC& other);
  void ApplyDamage(CStateManager& mgr, const NDamageUtil::SDamageParameters& parms, const CDamageInfo& info,
                   CDamageResult& result);
  void StartAcquireSequence(CStateManager& mgr, TUniqueId acquirer, EIsForcePickup force);
  void AcquirePickup(CStateManager& mgr);
  void GiveToPlayer(CStateManager& mgr, int amount);
  CDataEnumValue ItemType() const;
  void PlayPickupSounds(CStateManager& mgr);
  void PlayPickupSoundOnController(CObjectId sound);

private:
  enum EFadeState : int { kFS_In, kFS_Idle, kFS_Out }; // the names are guesses
  enum EMovementState : int { kMS_None, kMS_Moving = 2, kMS_Arrived };

  rstl::single_ptr< ISlot > mTouchSlot;
  TFrameSignal::slot mThinkSlot;
  TRenderStateSignal::slot mUpdateRenderStateSlot;
  ITouchableGOC* mTouchable;
  TSignalR< void, const TUniqueId& > mStartedMovement;
  rstl::strong_ptr< CTakeDamageGOC::ITakeDamageHook > mDamageHook;
  EFadeState mFadeState;
  CVector3f mAcquiredPosition;
  float mTimeUntilRespawn;
  float mAge;
  float mLifetime;
  float mFadeInTime;
  float mTimeUntilVisible;
  float mTimeUntilTouchable;
  rstl::intrusive_ptr< CParticleExternalData > mIdleEffectData;
  rstl::rc_ptr< CEffectModule > mIdleEffect;
  CRenderGOC* mRenderGOC;
  EMovementState mMovementState;
  rstl::intrusive_ptr< CParticleExternalData > mMovementEffectData;
  rstl::single_ptr< CParticleGen > mMovementEffect;
  rstl::optional_object< TLockedToken< CAudioSoundEffect > > mMovementSound;
  CAudioHandle mMovementSoundHandle;
  CVector3f mStartPosition;
  EIsForcePickup mForcePickup;
  float mMovementTime;
  float mMovementHeight;
  int x1d8_;
  CVector3f x1dc_;
  CVector3f x1e8_;
  CVector3f x1f4_;
  TUniqueId mAcquirer;
  bool mAcquired;
  bool mGenerated;
  bool mCanBeTouched;
  rstl::single_ptr< CParticleGen > mSpawnEffect;
  ulong x210_[2];
};
CHECK_SIZEOF(CPickupGOC, 0x240);
