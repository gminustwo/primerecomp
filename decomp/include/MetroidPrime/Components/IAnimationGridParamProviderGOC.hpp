#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CVector2f;

// Moves the parameters that a grid of animations is blended by.
class IAnimationGridParamProviderGOC : public CGameObjectComponent {
public:
  inline IAnimationGridParamProviderGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}
  inline ~IAnimationGridParamProviderGOC() override {}
  EComponentInterfaceType GetInterfaceType() const override;
  virtual void UpdateAnimationGridParameters(CStateManager& mgr, float dt, CVector2f& parameters) = 0;
};
