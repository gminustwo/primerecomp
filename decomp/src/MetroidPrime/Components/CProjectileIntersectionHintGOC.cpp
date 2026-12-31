#include "MetroidPrime/Components/CProjectileIntersectionHintGOC.hpp"

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrProjectileIntersectionHint.hpp"

COMPONENT_CASTS_SOURCE(CProjectileIntersectionHintGOC, 0xfda2465a)

COMPONENT_TYPE_SOURCE(CProjectileIntersectionHintGOC, 0xfda2465a)

COMPONENT_INTERFACE_SOURCE(CProjectileIntersectionHintGOC, 0xfda2465a)

void CProjectileIntersectionHintGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  }
}

void CProjectileIntersectionHintGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CProjectileIntersectionHintGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CProjectileIntersectionHintGOC::CProjectileIntersectionHintGOC(SGOComponentInfo& info)
: CGameObjectComponent(info) {}

CProjectileIntersectionHintGOC::~CProjectileIntersectionHintGOC() {}

void CProjectileIntersectionHintGOC::PushPositionHintOverrideFunctor(const THintFunctor& functor) {
  mPositionOverrides.reserve_by_double_for_push_back_if_overflowed();
  mPositionOverrides.push_back(functor);
}

void CProjectileIntersectionHintGOC::PopPositionHintOverrideFunctor(const THintFunctor& functor) {
  mPositionOverrides.pop_back();
}

void CProjectileIntersectionHintGOC::PushVelocityHintOverrideFunctor(const THintFunctor& functor) {
  mVelocityOverrides.reserve_by_double_for_push_back_if_overflowed();
  mVelocityOverrides.push_back(functor);
}

void CProjectileIntersectionHintGOC::PopVelocityHintOverrideFunctor(const THintFunctor& functor) {
  mVelocityOverrides.pop_back();
}

void CProjectileIntersectionHintGOC::PushAccelerationHintOverrideFunctor(const THintFunctor& functor) {
  mAccelerationOverrides.reserve_by_double_for_push_back_if_overflowed();
  mAccelerationOverrides.push_back(functor);
}

void CProjectileIntersectionHintGOC::PopAccelerationHintOverrideFunctor(const THintFunctor& functor) {
  mAccelerationOverrides.pop_back();
}

bool CProjectileIntersectionHintGOC::GetPositionForIntersectionCalculation(const CStateManager& mgr,
                                                                           CVector3f& position) const {
  if (!mPositionOverrides.empty()) {
    mPositionOverrides.back()(mgr, position);
  } else {
    position = EntityGOC()->Placement().mTranslation + Properties< SLdrProjectileIntersectionHint >().x8_;
  }
  return true;
}

bool CProjectileIntersectionHintGOC::GetVelocityForIntersectionCalculation(const CStateManager& mgr,
                                                                           CVector3f& velocity) const {
  if (mVelocityOverrides.empty()) {
    return false;
  }
  mVelocityOverrides.back()(mgr, velocity);
  return true;
}

bool CProjectileIntersectionHintGOC::GetAccelerationForIntersectionCalculation(const CStateManager& mgr,
                                                                               CVector3f& acceleration) const {
  if (mAccelerationOverrides.empty()) {
    return false;
  }
  mAccelerationOverrides.back()(mgr, acceleration);
  return true;
}

COMPONENT_CONSTRUCT(CProjectileIntersectionHintGOC)
COMPONENT_SIZE(CProjectileIntersectionHintGOC)
