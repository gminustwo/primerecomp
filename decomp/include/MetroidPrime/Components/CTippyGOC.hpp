#pragma once

#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/CToken.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CAudioSoundEffect;

// Something that tips to one side or the other when there is weight on it, and back when there is none.
class CTippyGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CTippyGOC);

  CTippyGOC(SGOComponentInfo& info);
  ~CTippyGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ApplyWeightRight(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_LockMovement(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_RemoveWeightLeft(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_UnlockMovement(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ApplyWeightLeft(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_RemoveWeightRight(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);

private:
  enum ESide { kS_Right = -1, kS_Left = 1 };
  enum EApproaching { kA_None = -1, kA_Balanced = 0, kA_Tilted = 1 };
  enum EStoppedSound { kSS_Balanced = 0, kSS_Tilted = 1 };
  typedef rstl::optional_object< TLockedToken< CAudioSoundEffect > > TSound; // the name is a guess

  void ApplyStartOrientation(CStateManager& mgr);
  void StopAllSounds();
  void Reset(CStateManager& mgr);
  void AddWeight(const CStateManager& mgr, TUniqueId id, ESide side);
  void RemoveWeight(const CStateManager& mgr, TUniqueId id, ESide side);
  void MoveToTilted(const CStateManager& mgr, float direction, float dt);
  void MoveToBalanced(float dt);
  bool HasRiders(const CStateManager& mgr) const;
  void ApplyCurrentRotation(CStateManager& mgr);
  void PlayStoppedSound(EStoppedSound sound);
  void UpdateRotateSound(CStateManager& mgr);
  // How far out the weights are: 0 in the middle, 1 at the end.
  float GetContinuousTiltFactor(const CStateManager& mgr) const;
  bool IsInTiltedDampThreshold(float direction, float factor) const;
  float GetDampedVelocity(EApproaching approaching, float velocity, float target);
  bool IsInBalancedDampThreshold() const;
  CVector3f GetRotationAxis() const;
  void PlayOrRestartSound(CAudioHandle& handle, const TSound& sound);
  void StopSound(CAudioHandle& handle);

  // Inlined everywhere; the names are guesses.
  float GetTiltedAngle() const;
  const CEntityGOC& GetSoundEntity(const CStateManager& mgr) const;

  TFrameSignal::slot mThinkSlot;
  int mWeight; // left minus right
  float mVelocity;
  float mDampedVelocity;
  float mAngle; // in degrees
  float mPreviousAngle;
  EApproaching mApproaching;
  TSound mRotateSound;
  TSound mBalancedSound;
  TSound mTiltedSound;
  CAudioHandle mRotateHandle;
  CAudioHandle mBalancedHandle;
  CAudioHandle mTiltedHandle;
  float mSoundVelocity; // from 0 to 1, follows slowly
  uchar mPlayerOnLeft;  // only the first bit
  uchar mPlayerOnRight;
  bool mLocked;
  TUniqueId mTouchId;
  rstl::reserved_vector< TUniqueId, 14 > mWeights;
};
CHECK_SIZEOF(CTippyGOC, 0x140);
