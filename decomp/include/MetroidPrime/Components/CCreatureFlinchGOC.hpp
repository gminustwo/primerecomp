#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CDamageDescriptor.hpp"
#include "MetroidPrime/CDamageVulnerability.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/NContactUtils.hpp"
#include "MetroidPrime/NCreaturePasDefs.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

namespace NResetObject {
class SResetContext;
}

class CAnimationControllerGOC;
class CCreatureBaseGOC;
class CCreatureMovementGOC;
class CDamageInfo;
class CPASSearchResult;
class CFSMProperties;
class CFiniteStateMachineInstance;
class CVector3f;

class CCreatureFlinchGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreatureFlinchGOC);

  CCreatureFlinchGOC(SGOComponentInfo& info);
  ~CCreatureFlinchGOC() override; // inline in the game
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);

  // The game inlines it; the name is a guess.
  inline int GetFlinchType() const { return mFlinchType; }
  bool CacheComponentIds();
  void ConnectCreatureFunctors(CStateManager& mgr);
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  void CacheKnockbackInfo(const CStateManager& mgr, const CVector3f& position, TUniqueId attacker,
                          NContactUtils::EContactZone zone, const CDamageInfo& damage);
  CCreatureMovementGOC* MovementGOC(CStateManager& mgr) const;
  void SetFlinchType(NCreaturePasDefs::EFlinchType type);
  void StartFlinch(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void StartFlinch(CStateManager& mgr, const CPASSearchResult& found);
  CAnimationControllerGOC* AnimControllerGOC(CStateManager& mgr) const;
  bool ShouldClipMovementToLedges() const;
  CCreatureBaseGOC* CreatureBaseGOC(CStateManager& mgr) const;
  inline void ResetState();

private:
  TFrameSignal::slot mThinkSlot;
  TUniqueId mAnimationControllerId;
  TUniqueId mMovementId;
  TUniqueId mBaseId;
  rstl::optional_object< CDamageVulnerability > mMovementVulnerability;
  int mFlinchType;
  int mAnim;
  float mDistanceMoved;
  CVector3f mImpactPosition;
  bool mMovesBack;
  TUniqueId mAttackerId;
  CDamageDescriptor mDamage;
};
CHECK_SIZEOF(CCreatureFlinchGOC, 0x340);
