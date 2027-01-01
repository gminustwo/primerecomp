#pragma once

#include "Kyoto/Math/CThrustController.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "types.h"

// Turns something towards an orientation: heading, pitch and bank, in radians, each with its own CPIDController. Prime 3
// has the same class; the names of the fields are from there.
class CHPBController {
public:
  CHPBController(const CTransform4f& xf, CPIDController::EPIDType type, float proportional, float integral,
                 float derivative);

  void Update(const CTransform4f& current, const CTransform4f& target, float dt); // current isn't used
  CTransform4f GetTransform(const CVector3f& angles) const;
  inline CTransform4f GetTransform() const { return GetTransform(mAngles); } // a guess

private:
  CVector3f GetHPB(const CTransform4f& xf) const;
  float GetShorterTarget(float target, float current) const; // a whole turn more or less, if that is nearer
  float GetClampedOffset(float angle) const;                 // what brings an angle back within half a turn

  CVector3f mAngles;
  CVector3f mVelocity;
  CThrustController mController;
};
CHECK_SIZEOF(CHPBController, 0xd8);
