#include "MetroidPrime/Components/CEffectVariableDriverGOC.hpp"

#include "Kyoto/Math/CColor4f16.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/IEffectGOC.hpp"
#include "MetroidPrime/NGOCIter.hpp"
#include "MetroidPrime/ScriptLoader/SLdrEffectVariableDriver.hpp"
#include "MetroidPrime/ScriptLoader/SLdrHDRColorActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIntActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVectorActionPayload.hpp"

static const NScriptMsg::EScriptLink skSL_Effect = {0x8e6531c3}; // the name is a guess
static const EComponentInterfaceType skEffectInterface = EComponentInterfaceType(0x56adbab3);
static const EParticleVariableType skNoType = EParticleVariableType(-1);

static inline IEffectGOC* EffectById(CStateManager& mgr, TUniqueId id) {
  CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(id);
  return component != nullptr && component->GetInterfaceType() == skEffectInterface
             ? static_cast< IEffectGOC* >(component)
             : nullptr;
}

inline void CEffectVariableDriverGOC::ForgetHandle() {
  mType = skNoType;
  mHandle.mIdx = CParticleVariablesDescription::CreateInvalidHandleInternal();
}

template < typename Handle, typename T >
inline void CEffectVariableDriverGOC::Apply(CStateManager& mgr, EParticleVariableType type, const T& value) {
  if (IsReallyActive() && mType == type && CParticleVariablesDescription::IsHandleValidInternal(mHandle.mIdx)) {
    NGOCIter::CLinkedComponentRange effects =
        LinkedComponentRange(mgr.GetObjectManager(), skSL_Effect, skEffectInterface, nullptr);
    for (TUniqueId id : effects) {
      if (IEffectGOC* const effect = EffectById(mgr, id)) {
        effect->SetExternalVariable(mgr, static_cast< const Handle& >(mHandle), value);
      }
    }
  }
}

COMPONENT_CASTS_SOURCE(CEffectVariableDriverGOC, 0xfd5075f3)

CEffectVariableDriverGOC::~CEffectVariableDriverGOC() {}

COMPONENT_TYPE_SOURCE(CEffectVariableDriverGOC, 0xfd5075f3)

COMPONENT_INTERFACE_SOURCE(CEffectVariableDriverGOC, 0xfd5075f3)

void CEffectVariableDriverGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x45e9899b:
    OnAction_SendIntValue(mgr, msg, PayloadOf< SLdrIntActionPayload >(msg));
    break;
  case 0x4861997c:
    OnAction_SendVectorValue(mgr, msg, PayloadOf< SLdrVectorActionPayload >(msg));
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 0x5799a24d:
    OnAction_SendFloatValue(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  case 0xd2bab550:
    OnAction_SendColorValue(mgr, msg, PayloadOf< SLdrHDRColorActionPayload >(msg));
    break;
  }
}

void CEffectVariableDriverGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CEffectVariableDriverGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {}

void CEffectVariableDriverGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CEffectVariableDriverGOC::CEffectVariableDriverGOC(SGOComponentInfo& info)
: CGameObjectComponent(info) {
  ForgetHandle();
}

void CEffectVariableDriverGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  RecacheHandles(mgr);
}

void CEffectVariableDriverGOC::RecacheHandles(CStateManager& mgr) {
  ForgetHandle();
  NGOCIter::CLinkedComponentRange effects =
      LinkedComponentRange(mgr.GetObjectManager(), skSL_Effect, skEffectInterface, nullptr);
  for (TUniqueId id : effects) {
    IEffectGOC* const effect = EffectById(mgr, id);
    if (effect == nullptr) {
      continue;
    }
    const CGuid& variable = Properties< SLdrEffectVariableDriver >().mEffectExternalVariableInfo.x0_;
    const EParticleVariableType type = effect->GetExternalVariableType(mgr, variable);
    if (mType == skNoType) {
      if (type == skNoType) {
        continue;
      }
      mType = type;
    } else if (mType != type) {
      ForgetHandle();
      return;
    }
    const SParticleVarHandle handle = effect->GetExternalVariableHandleByType(mgr, variable, mType);
    if (CParticleVariablesDescription::IsHandleValidInternal(mHandle.mIdx)) {
      if (mHandle.mIdx != handle.mIdx) {
        ForgetHandle();
        return;
      }
    } else {
      if (!CParticleVariablesDescription::IsHandleValidInternal(handle.mIdx)) {
        ForgetHandle();
        return;
      }
      mHandle = handle;
    }
  }
}

void CEffectVariableDriverGOC::OnAction_SendIntValue(CStateManager& mgr, const CScriptMsg& msg,
                                                     const SLdrIntActionPayload& payload) {
  ApplyIntInternal(mgr, payload.x8_);
}

void CEffectVariableDriverGOC::OnAction_SendFloatValue(CStateManager& mgr, const CScriptMsg& msg,
                                                       const SLdrRealActionPayload& payload) {
  ApplyFloatInternal(mgr, payload.mValue);
}

void CEffectVariableDriverGOC::OnAction_SendVectorValue(CStateManager& mgr, const CScriptMsg& msg,
                                                        const SLdrVectorActionPayload& payload) {
  ApplyVector3Internal(mgr, payload.x8_);
}

void CEffectVariableDriverGOC::OnAction_SendColorValue(CStateManager& mgr, const CScriptMsg& msg,
                                                       const SLdrHDRColorActionPayload& payload) {
  ApplyColorInternal(mgr, CColor4f16::FromColor4f(payload.x8_));
}

void CEffectVariableDriverGOC::ApplyFloat(CStateManager& mgr, float value) {
  ApplyFloatInternal(mgr, value);
}

void CEffectVariableDriverGOC::ApplyInt(CStateManager& mgr, int value) {
  ApplyIntInternal(mgr, value);
}

void CEffectVariableDriverGOC::ApplyVector3(CStateManager& mgr, const CVector3f& value) {
  ApplyVector3Internal(mgr, value);
}

void CEffectVariableDriverGOC::ApplyColor(CStateManager& mgr, const CColor4f16& value) {
  ApplyColorInternal(mgr, value);
}

void CEffectVariableDriverGOC::ApplyFloatInternal(CStateManager& mgr, float value) {
  Apply< SParticleVarRealHandle >(mgr, kPVT_Real32, value);
}

void CEffectVariableDriverGOC::ApplyIntInternal(CStateManager& mgr, int value) {
  Apply< SParticleVarIntHandle >(mgr, kPVT_Int32, value);
}

void CEffectVariableDriverGOC::ApplyVector3Internal(CStateManager& mgr, const CVector3f& value) {
  Apply< SParticleVarVector3Handle >(mgr, kPVT_Vector3, value);
}

void CEffectVariableDriverGOC::ApplyColorInternal(CStateManager& mgr, const CColor4f16& value) {
  Apply< SParticleVarColorHandle >(mgr, kPVT_Color, value);
}

COMPONENT_CONSTRUCT(CEffectVariableDriverGOC)
COMPONENT_SIZE(CEffectVariableDriverGOC)
