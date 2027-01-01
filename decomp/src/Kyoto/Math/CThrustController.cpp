#include "Kyoto/Math/CThrustController.hpp"

CThrustController::CThrustController(const CVector3f& position, CPIDController::EPIDType type, float proportional,
                                     float integral, float derivative)
: mX(position.GetX(), type, proportional, integral, derivative)
, mY(position.GetY(), type, proportional, integral, derivative)
, mZ(position.GetZ(), type, proportional, integral, derivative) {}

void CThrustController::Update(const CVector3f& target, const CVector3f& current, float dt) {
  mX.Update(target.GetX(), current.GetX(), dt);
  mY.Update(target.GetY(), current.GetY(), dt);
  mZ.Update(target.GetZ(), current.GetZ(), dt);
}

void CThrustController::Localize(const CVector3f& delta) {
  mX.Localize(delta.GetX());
  mY.Localize(delta.GetY());
  mZ.Localize(delta.GetZ());
}
