#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "types.h"

class CVector3f;

// // Where to aim at something that moves, and how it moves. Others can put their own answers in front.
class CProjectileIntersectionHintGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CProjectileIntersectionHintGOC);

  CProjectileIntersectionHintGOC(SGOComponentInfo& info);
  ~CProjectileIntersectionHintGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  typedef TFunctorR< void, const CStateManager&, CVector3f& > THintFunctor;

  void PushPositionHintOverrideFunctor(const THintFunctor& functor);

  void PopPositionHintOverrideFunctor(const THintFunctor& functor);

  void PushVelocityHintOverrideFunctor(const THintFunctor& functor);

  void PopVelocityHintOverrideFunctor(const THintFunctor& functor);

  void PushAccelerationHintOverrideFunctor(const THintFunctor& functor);

  void PopAccelerationHintOverrideFunctor(const THintFunctor& functor);

  bool GetPositionForIntersectionCalculation(const CStateManager& mgr, CVector3f& position) const;

  bool GetVelocityForIntersectionCalculation(const CStateManager& mgr, CVector3f& velocity) const;

  bool GetAccelerationForIntersectionCalculation(const CStateManager& mgr, CVector3f& acceleration) const;

private:
  rstl::growable_reserved_vector< THintFunctor, 4 > mPositionOverrides;
  rstl::growable_reserved_vector< THintFunctor, 4 > mVelocityOverrides;
  rstl::growable_reserved_vector< THintFunctor, 4 > mAccelerationOverrides;
};
CHECK_SIZEOF(CProjectileIntersectionHintGOC, 0x240);
