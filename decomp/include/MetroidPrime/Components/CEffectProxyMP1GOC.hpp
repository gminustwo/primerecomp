#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IEffectGOC.hpp"
#include "types.h"

class CEffectMP1GOC;

class CEffectProxyMP1GOC : public IEffectGOC {
public:
  COMPONENT_CASTS(CEffectProxyMP1GOC);

  CEffectProxyMP1GOC(SGOComponentInfo& info);
  ~CEffectProxyMP1GOC() override;
  EGOComponentType GetComponentType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  EParticleVariableType GetExternalVariableType(const CStateManager& mgr, const CGuid& id) const override;
  SParticleVarHandle GetExternalVariableHandleByType(const CStateManager& mgr, const CGuid& id,
                                                     EParticleVariableType type) const override;
  void SetExternalVariable(CStateManager& mgr, const SParticleVarIntHandle& handle, int value) override;
  void SetExternalVariable(CStateManager& mgr, const SParticleVarRealHandle& handle, float value) override;
  void SetExternalVariable(CStateManager& mgr, const SParticleVarVector3Handle& handle,
                           const CVector3f& value) override;
  void SetExternalVariable(CStateManager& mgr, const SParticleVarColorHandle& handle,
                           const CColor4f16& value) override;
  CParticleGen* GetParticleGenPtr(const CStateManager& mgr) const override;
  const CEffectMP1GOC* GetEffectMP1(const CStateManager& mgr) const;
  CEffectMP1GOC* EffectMP1(CStateManager& mgr);

};
CHECK_SIZEOF(CEffectProxyMP1GOC, 0x40);
