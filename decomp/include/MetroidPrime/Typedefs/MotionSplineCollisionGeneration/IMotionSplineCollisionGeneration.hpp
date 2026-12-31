#pragma once

#include "Kyoto/Physics/NPhysicsTypes.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIMotionSplineCollisionGeneration.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"

class CGameObjectComponent;
class CMotionSpline;
class CStateManager;

// Makes a mesh to collide with along a spline.
class IMotionSplineCollisionGeneration : public ITypedefInterface {
public:
  IMotionSplineCollisionGeneration(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~IMotionSplineCollisionGeneration() override;

  TYPEDEF_INTERFACE(MotionSplineCollisionGeneration);

  virtual TPhysicsObjectId BuildCollisionForSpline(CStateManager& mgr, const CGameObjectComponent& component,
                                                   const CMotionSpline& spline) const = 0;
};
CHECK_SIZEOF(IMotionSplineCollisionGeneration, 0x18);
