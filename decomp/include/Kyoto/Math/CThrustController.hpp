#pragma once

#include "Kyoto/Math/CPIDController.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "types.h"

// A CPIDController for each axis. Prime 3 has the same class; the names are from there.
class CThrustController {
public:
  CThrustController(const CVector3f& position, CPIDController::EPIDType type, float proportional, float integral,
                    float derivative);

  void Update(const CVector3f& target, const CVector3f& current, float dt);
  void Localize(const CVector3f& delta);

  inline CVector3f GetThrust() const { return CVector3f(mX.GetOutput(), mY.GetOutput(), mZ.GetOutput()); }

private:
  CPIDController mX;
  CPIDController mY;
  CPIDController mZ;
};
CHECK_SIZEOF(CThrustController, 0xc0);
