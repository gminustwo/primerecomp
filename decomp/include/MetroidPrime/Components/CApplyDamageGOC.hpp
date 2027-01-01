#pragma once

#include "MetroidPrime/CDamageInfo.hpp"
#include "MetroidPrime/CDamageResult.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/NDamageUtil.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

struct SLdrApplyDamageAlongPathActionPayload;
struct SLdrDamageInfoPayload;

class CApplyDamageGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CApplyDamageGOC);

  CApplyDamageGOC(SGOComponentInfo& info);
  ~CApplyDamageGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_DamageWorld(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DamageWorldAlongPath(CStateManager& mgr, const CScriptMsg& msg,
                                     const SLdrApplyDamageAlongPathActionPayload& payload);
  void OnAction_DamageOriginator(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DamageWorldExcludeOriginator(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_OverrideDamageInfo(CStateManager& mgr, const CScriptMsg& msg, const SLdrDamageInfoPayload& payload);
  void OnAction_ClearExcludedEntitiesList(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ResetDamageInfoToDefault(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);

  void ApplyDamage(CStateManager& mgr, TUniqueId target, TUniqueId attacker, rstl::optional_object< CTransform4f > xf);
  void SetModifyDamageInfoFunctor(const TFunctorR< void, CStateManager&, const TUniqueId, CDamageInfo& >& functor);
  void ApplyDamage(CStateManager& mgr, TUniqueId target, const rstl::growable_reserved_vector< TUniqueId, 32 >& ignored,
                   rstl::optional_object< CTransform4f > xf,
                   const TFunctorR< void, CStateManager&, const CDamageResult& >& callback);

  // The game inlines this; the name is a guess.
  inline const CDamageInfo& GetDamageInfo() const { return mDamageInfo; }
  void SetDamageOriginatorId(TUniqueId id);

  void SetOptionalDamageOriginatorTransform(rstl::optional_object< CTransform4f > xf);

  void ApplyDamageDirectly(CStateManager& mgr, TUniqueId target, rstl::optional_object< CTransform4f > xf);

private:
  void EntityLoaded_SharedWithGenerationReset(CStateManager& mgr);
  void HandleAppliedDamage_Common(CStateManager& mgr, const CDamageResult& result);
  void HandleAppliedDamage_Exclude(CStateManager& mgr, const CDamageResult& result);
  inline void SetDamageInfo(const SLdrDamageInfo& properties);
  inline TUniqueId FindDamageSource(CStateManager& mgr) const;
  inline bool DoesDamage() const;
  inline void ForgetExcluded();
  inline void Exclude(TUniqueId id);

  TFrameSignal::slot mThinkSlot;
  CDamageInfo mDamageInfo;
  CDamageInfo mDirectDamageInfo;
  TUniqueId mPathControl;
  NDamageUtil::TIgnoreList mExcluded;
  NDamageUtil::TDamageCallback mAppliedCallback;
  TFunctorR< void, CStateManager&, const TUniqueId, CDamageInfo& > mModifyDamageInfo;
  float mPathDistance;
  float mPathSpeed;
  int mPathDirection; // 1 forward, -1 while it isn't on its way
  bool mDamageInfoChanged;
};
CHECK_SIZEOF(CApplyDamageGOC, 0x440);
