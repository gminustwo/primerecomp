#pragma once

#include "Collision/CCollisionMaterial.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMotionSplineCollisionGeneration_Pipe.hpp"
#include "MetroidPrime/Typedefs/MotionSplineCollisionGeneration/IMotionSplineCollisionGeneration.hpp"

class CMotionSplineCollisionGeneration_Pipe : public IMotionSplineCollisionGeneration {
public:
  CMotionSplineCollisionGeneration_Pipe(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CMotionSplineCollisionGeneration_Pipe() override;

  TYPEDEF_CLASS(MotionSplineCollisionGeneration_Pipe);

  TPhysicsObjectId BuildCollisionForSpline(CStateManager& mgr, const CGameObjectComponent& component,
                                           const CMotionSpline& spline) const override;

private:
  const SLdrMotionSplineCollisionGeneration_Pipe& GetData() const {
    return static_cast< const SLdrMotionSplineCollisionGeneration_Pipe& >(*mProperties);
  }

  CCollisionMaterial mMaterial;
};
CHECK_SIZEOF(CMotionSplineCollisionGeneration_Pipe, 0x30);
