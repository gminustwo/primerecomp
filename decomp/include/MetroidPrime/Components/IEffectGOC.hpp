#pragma once

#include "Kyoto/Particles/CParticleVariables.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CParticleGen;

// An effect whose variables the game can set.
class IEffectGOC : public CGameObjectComponent {
public:
  inline IEffectGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}
  inline ~IEffectGOC() override {}
  EComponentInterfaceType GetInterfaceType() const override;

  virtual EParticleVariableType GetExternalVariableType(const CStateManager& mgr, const CGuid& id) const = 0;
  virtual SParticleVarHandle GetExternalVariableHandleByType(const CStateManager& mgr, const CGuid& id,
                                                             EParticleVariableType type) const = 0;
  virtual void SetExternalVariable(CStateManager& mgr, const SParticleVarIntHandle& handle, int value) = 0;
  virtual void SetExternalVariable(CStateManager& mgr, const SParticleVarRealHandle& handle, float value) = 0;
  virtual void SetExternalVariable(CStateManager& mgr, const SParticleVarVector3Handle& handle,
                                   const CVector3f& value) = 0;
  virtual void SetExternalVariable(CStateManager& mgr, const SParticleVarColorHandle& handle,
                                   const CColor4f16& value) = 0;
  virtual CParticleGen* GetParticleGenPtr(const CStateManager& mgr) const = 0;
};
