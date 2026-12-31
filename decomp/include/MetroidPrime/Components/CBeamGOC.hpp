#pragma once

#include "Collision/ICollisionFilter.hpp"
#include "Kyoto/CObjectReference.hpp"
#include "Kyoto/Math/IPrimitiveShape.hpp"
#include "Kyoto/Particles/CParticleElectric2.hpp"
#include "Kyoto/CToken.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/CCappedCylinderShapeData.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CApplyDamageGOC;
class CTouchableTriggerGOC;
class CParticleElectric2Description;

// A beam: a capped cylinder that hurts what stays in it, as long as the way to what it hits, with an electric effect. It grows, stays and fades.
class CBeamGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CBeamGOC);

  CBeamGOC(SGOComponentInfo& info);
  ~CBeamGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);

  enum EState { kS_Starting, kS_On, kS_Stopping };

private:
  bool CacheRequiredComponents();
  void BuildCollisionFilter();
  void UpdateLength(const CStateManager& mgr);
  void UpdateRadius();
  CCappedCylinderShape CalculateCappedCylinderShape() const;
  void BuildPrimitiveShapeList(CStateManager& mgr);
  void OnObjectIdle(CStateManager& mgr, const TUniqueId& id, CTouchableTriggerGOC& trigger, const float dt);
  void SetState(EState state);
  void UpdateFx(float dt);
  CApplyDamageGOC* GetApplyDamageGOC(const CStateManager& mgr) const;
  CTouchableTriggerGOC* GetTouchableTriggerGOC(const CStateManager& mgr) const;

  TFrameSignal::slot mThinkSlot;
  rstl::single_ptr< ISlot > mObjectIdleSlot;
  TUniqueId mApplyDamageId;
  TUniqueId mTouchableTriggerId;
  TUniqueId mIgnoredId; // whoever made it
  rstl::ncrc_ptr< CCappedCylinderShapeData > mShapeData;
  rstl::rc_ptr< ICollisionFilter > mCollisionFilter;
  rstl::optional_object< TLockedToken< CParticleElectric2Description > > mEffectDescription;
  rstl::single_ptr< CParticleElectric2 > mEffect;
  EState mState;
  float mTimeInState;
  float mWantedLength;
  float mLength; // up to what it hits
  float mRadius;
};
CHECK_SIZEOF(CBeamGOC, 0x100);
