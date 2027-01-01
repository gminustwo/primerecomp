#include "MetroidPrime/Components/CAmbientParticleEffectPrimitiveShapeProviderMP1GOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAmbientParticleEffectGOC.hpp"
#include "rstl/vector.hpp"

static const NScriptMsg::EScriptLink skSL_Effect = {0xd610ab74}; // the name is a guess
static const EComponentInterfaceType skEffectInterface = EComponentInterfaceType(0xcbe2042d);

COMPONENT_CASTS_SOURCE(CAmbientParticleEffectPrimitiveShapeProviderMP1GOC, 0x55a188f6)

CAmbientParticleEffectPrimitiveShapeProviderMP1GOC::CAmbientParticleEffectPrimitiveShapeProviderMP1GOC(SGOComponentInfo& info)
: IPrimitiveShapeProviderGOC(info), mEffect(uint(-1)) {}

COMPONENT_TYPE_SOURCE(CAmbientParticleEffectPrimitiveShapeProviderMP1GOC, 0x55a188f6)

void CAmbientParticleEffectPrimitiveShapeProviderMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CAmbientParticleEffectPrimitiveShapeProviderMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CAmbientParticleEffectPrimitiveShapeProviderMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CAmbientParticleEffectPrimitiveShapeProviderMP1GOC::~CAmbientParticleEffectPrimitiveShapeProviderMP1GOC() {}

void CAmbientParticleEffectPrimitiveShapeProviderMP1GOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  rstl::vector< TUniqueId > effects;
  FindLinkedComponents(mgr.GetObjectManager(), skSL_Effect, skEffectInterface, effects);
  if (!effects.empty()) {
    mEffect = effects[0];
  }
}

const TPrimitiveShapeList*
CAmbientParticleEffectPrimitiveShapeProviderMP1GOC::GetPrimitiveShapeList(const CStateManager& mgr) const {
  const CAmbientParticleEffectGOC* const effect =
      CAmbientParticleEffectGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mEffect));
  return effect != nullptr ? &effect->GetShapes() : nullptr;
}

NTouchableUtils::SShapeTransformData
CAmbientParticleEffectPrimitiveShapeProviderMP1GOC::GetPrimitiveShapeTransformData(const CStateManager& mgr) const {
  const CAmbientParticleEffectGOC* const effect =
      CAmbientParticleEffectGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mEffect));
  if (effect == nullptr) {
    return NTouchableUtils::SShapeTransformData(CTransform4f::skIdentity);
  }
  const CEntityGOC::SPlacement& placement = effect->EntityGOC()->Placement();
  return NTouchableUtils::SShapeTransformData(placement.mTransform, placement.mScale, CVector3f::skZeroVector);
}

COMPONENT_CONSTRUCT(CAmbientParticleEffectPrimitiveShapeProviderMP1GOC)
COMPONENT_SIZE(CAmbientParticleEffectPrimitiveShapeProviderMP1GOC)
