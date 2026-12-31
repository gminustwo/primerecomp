#pragma once

#include "MetroidPrime/CDamageInfo.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/NComponentSpatialLookup.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/TPrimitiveShapeList.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CDamageInfo;
class CTakeDamageGOC;
class ITouchableGOC;

// Electricity that jumps from the object it hits to others near it that have this component as well.
class CChainLightningGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CChainLightningGOC);

  CChainLightningGOC(SGOComponentInfo& info);
  ~CChainLightningGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  void TransformChangedCallback(const CEntityGOC& entity);
  void StartChainLightning(CStateManager& mgr, const CDamageInfo& info, int x3);

private:
  bool CacheRequiredComponents(const CStateManager& mgr);
  void ConnectFunctors(CStateManager& mgr);
  void AddToSpatialLookup(CStateManager& mgr);
  void RemoveFromSpatialLookup();
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  bool ShouldStartChainLightning(const CDamageInfo& info);
  bool CanAcceptLightning(int depth) const;
  void StartChainLightning(CStateManager& mgr, float amount, int depth);
  void PropagateChainLightning(CStateManager& mgr);
  void StopChainingLightning();
  void DrawLightning(CStateManager& mgr, const CVector3f& to) const;
  float GetRandomBoltDelay(CStateManager& mgr);
  const CTakeDamageGOC* GetTakeDamageGOC(const CStateManager& mgr) const;
  ITouchableGOC* GetTouchableGOC(const CStateManager& mgr) const;

  TFrameSignal::slot mThinkSlot;
  TTransformSignal::slot mTransformChangedCallbackSlot;
  rstl::optional_object< NComponentSpatialLookup::CComponentHandle > mLookupHandle;
  TPrimitiveShapeList mShapes; // how far it reaches
  CDamageInfo mDamage;
  TUniqueId mTakeDamageId;
  TUniqueId mTouchableId;
  float mAmount;
  float mBoltDelay; // until it jumps on
  float mCooldown;
  int mDepth; // the jumps behind it; -1: it isn't hit
  bool mTransformChanged;
};
CHECK_SIZEOF(CChainLightningGOC, 0x2c0);
