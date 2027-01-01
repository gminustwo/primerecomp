#pragma once

#include "Kyoto/Particles/CParticleVariables.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

struct SLdrHDRColorActionPayload;
struct SLdrIntActionPayload;
struct SLdrRealActionPayload;
struct SLdrVectorActionPayload;
class CColor4f16;
class CVector3f;

// Hands values on to a variable of the effects it is linked to.
class CEffectVariableDriverGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CEffectVariableDriverGOC);

  CEffectVariableDriverGOC(SGOComponentInfo& info);
  ~CEffectVariableDriverGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SendColorValue(CStateManager& mgr, const CScriptMsg& msg, const SLdrHDRColorActionPayload& payload);
  void OnAction_SendFloatValue(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload);
  void OnAction_SendIntValue(CStateManager& mgr, const CScriptMsg& msg, const SLdrIntActionPayload& payload);
  void OnAction_SendVectorValue(CStateManager& mgr, const CScriptMsg& msg, const SLdrVectorActionPayload& payload);
  void ApplyFloat(CStateManager& mgr, float value);
  void ApplyInt(CStateManager& mgr, int value);
  void ApplyVector3(CStateManager& mgr, const CVector3f& value);
  void ApplyColor(CStateManager& mgr, const CColor4f16& value);

private:
  void ApplyFloatInternal(CStateManager& mgr, float value);
  void ApplyIntInternal(CStateManager& mgr, int value);
  void ApplyVector3Internal(CStateManager& mgr, const CVector3f& value);
  void ApplyColorInternal(CStateManager& mgr, const CColor4f16& value);
  void RecacheHandles(CStateManager& mgr);
  inline void ForgetHandle();
  template < typename Handle, typename T >
  inline void Apply(CStateManager& mgr, EParticleVariableType type, const T& value);

  EParticleVariableType mType; // -1: they have none, or not the same
  SParticleVarHandle mHandle;
};
CHECK_SIZEOF(CEffectVariableDriverGOC, 0x80);
