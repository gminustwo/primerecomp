// Written by tools/goc.py. To work on this class by hand, take this line out of its files first.
#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/NTouchableUtils.hpp"
#include "types.h"

class IPrimitiveShapeProviderGOC : public CGameObjectComponent {
public:
  inline IPrimitiveShapeProviderGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}
  inline ~IPrimitiveShapeProviderGOC() override {}
  EComponentInterfaceType GetInterfaceType() const override;
  virtual const TPrimitiveShapeList* GetPrimitiveShapeList(const CStateManager& mgr) const = 0;
  virtual NTouchableUtils::SShapeTransformData GetPrimitiveShapeTransformData(const CStateManager& mgr) const = 0;
};
