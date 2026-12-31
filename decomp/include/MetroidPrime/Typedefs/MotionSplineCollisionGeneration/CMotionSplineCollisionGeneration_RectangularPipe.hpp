#pragma once

#include "Collision/CCollisionMaterial.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMotionSplineCollisionGeneration_RectangularPipe.hpp"
#include "MetroidPrime/Typedefs/MotionSplineCollisionGeneration/IMotionSplineCollisionGeneration.hpp"

class CMotionSplineCollisionGeneration_RectangularPipe : public IMotionSplineCollisionGeneration {
public:
  CMotionSplineCollisionGeneration_RectangularPipe(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CMotionSplineCollisionGeneration_RectangularPipe() override;

  TYPEDEF_CLASS(MotionSplineCollisionGeneration_RectangularPipe);

  TPhysicsObjectId BuildCollisionForSpline(CStateManager& mgr, const CGameObjectComponent& component,
                                           const CMotionSpline& spline) const override;

private:
  const SLdrMotionSplineCollisionGeneration_RectangularPipe& GetData() const {
    return static_cast< const SLdrMotionSplineCollisionGeneration_RectangularPipe& >(*mProperties);
  }

  CCollisionMaterial mMaterial;
};
CHECK_SIZEOF(CMotionSplineCollisionGeneration_RectangularPipe, 0x30);
