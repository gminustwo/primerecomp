#include "MetroidPrime/NForceField.hpp"

CVector3f NForceField::calculate_constrained_direction(ERadialForceConstraintPlane plane, const CVector3f& direction) {
  CVector3f result = direction;
  switch (plane) {
  case kRFP_XZ:
    result.SetY(0.f);
    break;
  case kRFP_XY:
    result.SetZ(0.f);
    break;
  case kRFP_YZ:
    result.SetX(0.f);
    break;
  default:
    break;
  }
  if (result.IsNormalizable()) {
    result.Normalize();
  } else {
    switch (plane) {
    case kRFP_None:
    case kRFP_XZ:
    case kRFP_XY:
      result = CVector3f(1.f, 0.f, 0.f);
      break;
    case kRFP_YZ:
      result = CVector3f(0.f, 0.f, 1.f);
      break;
    }
  }
  return result;
}
