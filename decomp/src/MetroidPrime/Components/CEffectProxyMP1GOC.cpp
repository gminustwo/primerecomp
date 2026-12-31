#include "MetroidPrime/Components/CEffectProxyMP1GOC.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CEffectMP1GOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"

constexpr NScriptMsg::EScriptLink kEffect = {0x9d5b55fa}; // the name is a guess
constexpr EComponentInterfaceType kEffectInterface = EComponentInterfaceType(0x9461a096);

COMPONENT_CASTS_SOURCE(CEffectProxyMP1GOC, 0xe12aae70)

CEffectProxyMP1GOC::CEffectProxyMP1GOC(SGOComponentInfo& info) : IEffectGOC(info) {}

COMPONENT_TYPE_SOURCE(CEffectProxyMP1GOC, 0xe12aae70)

void CEffectProxyMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CEffectProxyMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CEffectProxyMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CEffectProxyMP1GOC::~CEffectProxyMP1GOC() {}

EParticleVariableType CEffectProxyMP1GOC::GetExternalVariableType(const CStateManager& mgr, const CGuid& id) const {
  if (const CEffectMP1GOC* const effect = GetEffectMP1(mgr)) {
    return effect->GetExternalVariableType(id);
  }
  return EParticleVariableType(-1);
}

const CEffectMP1GOC* CEffectProxyMP1GOC::GetEffectMP1(const CStateManager& mgr) const {
  const CStateManagerObject& objects = mgr.GetObjectManager();
  const TUniqueId id = FindLinkedComponent(objects, kEffect, kEffectInterface);
  if (kInvalidUniqueId != id) {
    if (const CEffectMP1GOC* const effect = CEffectMP1GOC::CastToConstPtr(objects.GetComponentById(id))) {
      return effect;
    }
  }
  return nullptr;
}

SParticleVarHandle CEffectProxyMP1GOC::GetExternalVariableHandleByType(const CStateManager& mgr, const CGuid& id,
                                                                       EParticleVariableType type) const {
  if (const CEffectMP1GOC* const effect = GetEffectMP1(mgr)) {
    return effect->GetExternalVariableHandleByType(id, type);
  }
  return SParticleVarHandle(CParticleVariablesDescription::CreateInvalidHandleInternal());
}

void CEffectProxyMP1GOC::SetExternalVariable(CStateManager& mgr, const SParticleVarIntHandle& handle, int value) {
  if (CEffectMP1GOC* const effect = EffectMP1(mgr)) {
    effect->SetExternalVariable(handle, value);
  }
}

CEffectMP1GOC* CEffectProxyMP1GOC::EffectMP1(CStateManager& mgr) {
  return const_cast< CEffectMP1GOC* >(GetEffectMP1(mgr));
}

void CEffectProxyMP1GOC::SetExternalVariable(CStateManager& mgr, const SParticleVarRealHandle& handle, float value) {
  if (CEffectMP1GOC* const effect = EffectMP1(mgr)) {
    effect->SetExternalVariable(handle, value);
  }
}

void CEffectProxyMP1GOC::SetExternalVariable(CStateManager& mgr, const SParticleVarVector3Handle& handle,
                                             const CVector3f& value) {
  if (CEffectMP1GOC* const effect = EffectMP1(mgr)) {
    effect->SetExternalVariable(handle, value);
  }
}

void CEffectProxyMP1GOC::SetExternalVariable(CStateManager& mgr, const SParticleVarColorHandle& handle,
                                             const CColor4f16& value) {
  if (CEffectMP1GOC* const effect = EffectMP1(mgr)) {
    effect->SetExternalVariable(handle, value);
  }
}

CParticleGen* CEffectProxyMP1GOC::GetParticleGenPtr(const CStateManager& mgr) const {
  if (const CEffectMP1GOC* const effect = GetEffectMP1(mgr)) {
    return effect->GetParticleGenPtr();
  }
  return nullptr;
}

COMPONENT_CONSTRUCT(CEffectProxyMP1GOC)
COMPONENT_SIZE(CEffectProxyMP1GOC)
