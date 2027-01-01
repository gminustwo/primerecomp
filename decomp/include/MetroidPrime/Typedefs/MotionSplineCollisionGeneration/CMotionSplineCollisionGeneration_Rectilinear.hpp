#pragma once

#include "Collision/CCollisionMaterial.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMotionSplineCollisionGeneration_Rectilinear.hpp"
#include "MetroidPrime/Typedefs/MotionSplineCollisionGeneration/IMotionSplineCollisionGeneration.hpp"

class CMotionSplineCollisionGeneration_Rectilinear : public IMotionSplineCollisionGeneration {
public:
  CMotionSplineCollisionGeneration_Rectilinear(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CMotionSplineCollisionGeneration_Rectilinear() override;

  TYPEDEF_CLASS(MotionSplineCollisionGeneration_Rectilinear);

  TPhysicsObjectId BuildCollisionForSpline(CStateManager& mgr, const CGameObjectComponent& component,
                                           const CMotionSpline& spline) const override;

private:
  const SLdrMotionSplineCollisionGeneration_Rectilinear& GetData() const {
    return static_cast< const SLdrMotionSplineCollisionGeneration_Rectilinear& >(*mProperties);
  }

  CCollisionMaterial mMaterial;
};
CHECK_SIZEOF(CMotionSplineCollisionGeneration_Rectilinear, 0x30);
