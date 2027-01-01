// Written by tools/goc.py. To work on this class by hand, take this line out of its files first.
#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CColor4f;
class CVector3f;

class IMaterialVariableDriverGOC : public CGameObjectComponent {
public:
  inline IMaterialVariableDriverGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}
  inline ~IMaterialVariableDriverGOC() override {}
  EComponentInterfaceType GetInterfaceType() const override;
  virtual void ApplyFloat(CStateManager& mgr, float value) = 0;
  virtual void ApplyInt(CStateManager& mgr, int value) = 0;
  virtual void ApplyVector3f(CStateManager& mgr, const CVector3f& value) = 0;
  virtual void ApplyColor(CStateManager& mgr, const CColor4f& value) = 0;
  virtual void SetPhase(CStateManager& mgr, float phase) = 0;
};
