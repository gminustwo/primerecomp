#pragma once

#include "Collision/CCollisionMaterial.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMotionSplineCollisionGeneration_Tubular.hpp"
#include "MetroidPrime/Typedefs/MotionSplineCollisionGeneration/IMotionSplineCollisionGeneration.hpp"

class CMotionSplineCollisionGeneration_Tubular : public IMotionSplineCollisionGeneration {
public:
  CMotionSplineCollisionGeneration_Tubular(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CMotionSplineCollisionGeneration_Tubular() override;

  TYPEDEF_CLASS(MotionSplineCollisionGeneration_Tubular);

  TPhysicsObjectId BuildCollisionForSpline(CStateManager& mgr, const CGameObjectComponent& component,
                                           const CMotionSpline& spline) const override;

private:
  const SLdrMotionSplineCollisionGeneration_Tubular& GetData() const {
    return static_cast< const SLdrMotionSplineCollisionGeneration_Tubular& >(*mProperties);
  }

  CCollisionMaterial mMaterial;
};
CHECK_SIZEOF(CMotionSplineCollisionGeneration_Tubular, 0x30);
