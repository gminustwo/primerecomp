#include "Kyoto/Particles/CModVectorElement.hpp"

#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Particles/CBuildContext.hpp"

#include "rstl/algorithm.hpp"

using NEvaluator::CVarContext;

bool CMVEConstant::GetValue(const CVarContext& ctx, int frame, CVector3f& velocity,
                            CVector3f& position) const {
  float x;
  float y;
  float z;
  mInput1->GetValue(ctx, frame, x);
  mInput2->GetValue(ctx, frame, y);
  mInput3->GetValue(ctx, frame, z);
  velocity = CVector3f(x, y, z);
  return false;
}

bool CMVEFastConstant::GetValue(const CVarContext& ctx, int frame, CVector3f& velocity,
                                CVector3f& position) const {
  velocity = mValue;
  return false;
}

bool CMVEGravity::GetValue(const CVarContext& ctx, int frame, CVector3f& velocity,
                           CVector3f& position) const {
  CVector3f acceleration = CVector3f::skZeroVector;
  mInput1->GetValue(ctx, frame, acceleration);
  velocity += acceleration;
  return false;
}

bool CMVEGravity::GetConstValue(CVector3f& velocity, CVector3f& position) const {
  return mInput1->GetConstValue(velocity);
}

bool CMVEWind::GetValue(const CVarContext& ctx, int frame, CVector3f& velocity,
                        CVector3f& position) const {
  CVector3f wind = CVector3f::skZeroVector;
  float factor;
  mInput1->GetValue(ctx, frame, wind);
  mInput2->GetValue(ctx, frame, factor);
  velocity += (wind - velocity) * factor;
  return false;
}

bool CMVEWind::GetConstValue(CVector3f& velocity, CVector3f& position) const {
  return mInput1->GetConstValue(velocity);
}

rstl::optional_object< float > CMVEWind::GetOptimizedDrag(bool& isWind) const {
  if (mInput1->GetIsConstant()) {
    CVector3f wind = CVector3f::skZeroVector;
    if (mInput1->GetConstValue(wind) && close_enough(wind, CVector3f::skZeroVector, 0.0001f)) {
      isWind = false;
      if (mInput2->GetIsConstant()) {
        float factor = 0.f;
        if (mInput2->GetConstValue(factor)) {
          return factor;
        }
      }
    }
  }
  return {};
}

bool CMVEExplode::GetValue(const CVarContext& ctx, int frame, CVector3f& velocity,
                           CVector3f& position) const {
  if (frame == 0) {
    CVector3f direction;
    do {
      ctx.mRandom->GetVector3f(&direction);
      direction =
          CVector3f(direction.GetX() - 0.5f, direction.GetY() - 0.5f, direction.GetZ() - 0.5f);
    } while (direction.MagSquared() > 1.f);
    float speed;
    mInput1->GetValue(ctx, 0, speed);
    direction.Normalize();
    velocity = speed * direction;
  } else {
    float factor;
    mInput2->GetValue(ctx, frame, factor);
    velocity *= factor;
  }
  return false;
}

bool CMVETimeChain::GetValue(const CVarContext& ctx, int frame, CVector3f& velocity,
                             CVector3f& position) const {
  int frames;
  mInput3->GetValue(ctx, frame, frames);
  if (frame >= frames) {
    return mInput2->GetValue(ctx, frame - frames, velocity, position);
  }
  return mInput1->GetValue(ctx, frame, velocity, position);
}

bool CMVEPulse::GetValue(const CVarContext& ctx, int frame, CVector3f& velocity,
                         CVector3f& position) const {
  int first;
  int second;
  mInput1->GetValue(ctx, frame, first);
  mInput2->GetValue(ctx, frame, second);
  if (second >= 1) {
    const int period = rstl::max_val(first + second + 1, 1);
    if (frame % period > first) {
      mInput4->GetValue(ctx, frame, velocity, position);
      return false;
    }
  }
  mInput3->GetValue(ctx, frame, velocity, position);
  return false;
}

bool CMVEImplosion::GetValue(const CVarContext& ctx, int frame, CVector3f& velocity,
                             CVector3f& position) const {
  CVector3f center = CVector3f::skZeroVector;
  mInput1->GetValue(ctx, frame, center);
  float range;
  mInput3->GetValue(ctx, frame, range);
  CVector3f toCenter = center - position;
  float distance = toCenter.Magnitude();
  if (distance > range) {
    return false;
  }
  float killRange;
  mInput4->GetValue(ctx, frame, killRange);
  if (mKills && distance < killRange) {
    return true;
  }
  if (distance < 0.05f) {
    if (__builtin_fabsf(distance) < 1e-05f) {
      return false;
    }
    distance = 0.05f;
  }
  toCenter = toCenter * (1.f / distance);
  float strength;
  mInput2->GetValue(ctx, frame, strength);
  velocity += toCenter * strength;
  return false;
}

bool CMVELinearImplosion::GetValue(const CVarContext& ctx, int frame, CVector3f& velocity,
                                   CVector3f& position) const {
  CVector3f center = CVector3f::skZeroVector;
  mInput1->GetValue(ctx, frame, center);
  CVector3f toCenter = center - position;
  float distance = toCenter.Magnitude();
  float range;
  mInput3->GetValue(ctx, frame, range);
  if (distance > range) {
    return false;
  }
  float killRange;
  mInput4->GetValue(ctx, frame, killRange);
  if (mKills && distance < killRange) {
    return true;
  }
  if (distance < 0.05f) {
    if (__builtin_fabsf(distance) < 1e-05f) {
      return false;
    }
    distance = 0.05f;
  }
  toCenter = toCenter * (1.f / distance);
  float strength;
  mInput2->GetValue(ctx, frame, strength);
  velocity = toCenter * strength;
  return false;
}

bool CMVEExponentialImplosion::GetValue(const CVarContext& ctx, int frame, CVector3f& velocity,
                                        CVector3f& position) const {
  CVector3f center = CVector3f::skZeroVector;
  mInput1->GetValue(ctx, frame, center);
  float range;
  mInput3->GetValue(ctx, frame, range);
  CVector3f toCenter = center - position;
  float distance = toCenter.Magnitude();
  if (distance > range) {
    return false;
  }
  float killRange;
  mInput4->GetValue(ctx, frame, killRange);
  if (mKills && distance < killRange) {
    return true;
  }
  if (distance < 0.05f) {
    if (__builtin_fabsf(distance) < 1e-05f) {
      return false;
    }
    distance = 0.05f;
  }
  toCenter = toCenter * (1.f / distance);
  float strength;
  mInput2->GetValue(ctx, frame, strength);
  velocity += distance * (toCenter * strength);
  return false;
}

bool CMVESwirl::GetValue(const CVarContext& ctx, int frame, CVector3f& velocity,
                         CVector3f& position) const {
  CVector3f center = CVector3f::skZeroVector;
  CVector3f axis = CVector3f::skZeroVector;
  float blend = 0.f;
  float speed = 0.f;
  mInput1->GetValue(ctx, frame, center);
  mInput2->GetValue(ctx, frame, axis);
  mInput3->GetValue(ctx, frame, blend);
  mInput4->GetValue(ctx, frame, speed);
  CVector3f toCenter = center - position;
  toCenter -= axis * CVector3f::Dot(toCenter, axis);
  const CVector3f swirl =
      axis * CVector3f::Dot(axis, velocity) + speed * CVector3f::Cross(axis, toCenter);
  velocity = velocity * (1.f - blend) + blend * swirl;
  return false;
}

CMVEBounce::CMVEBounce(CElementTypeVector& point, const CUnitVector3f& normal,
                       CElementTypeReal& restitution, CElementTypeReal& friction, bool dies)
: IElement_Sub3(NEvaluator::kVT_VelocityMod, NEvaluator::kET_MVEBounce, point, restitution,
                friction)
, mNormal(normal)
, mDies(dies) {}

bool CMVEBounce::GetValue(const CVarContext& ctx, int frame, CVector3f& velocity,
                          CVector3f& position) const {
  CVector3f point = CVector3f::skUpVector;
  mInput1->GetValue(ctx, 0, point);
  const CPlane plane(mNormal, CVector3f::Dot(point, mNormal));
  const float height = plane.GetHeight(position);
  if (height > 0.f) {
    return false;
  }
  if (mDies) {
    return true;
  }
  const float speed = CVector3f::Dot(plane.GetNormal(), velocity);
  if (!(speed < 0.f)) {
    return false;
  }
  if (height >= -2.3841858e-07f) {
    velocity = -velocity;
    return false;
  }
  if (speed < -2.3841858e-07f) {
    // Back to where it went through.
    position = position - velocity * (height * FastReciprocalF(speed));
  } else {
    position = plane.GetClosestPoint(position);
  }
  float friction = 0.f;
  mInput3->GetValue(ctx, frame, friction);
  velocity -= friction * velocity;
  float restitution = 0.f;
  mInput2->GetValue(ctx, frame, restitution);
  velocity -=
      plane.GetNormal() * ((restitution + 1.f) * CVector3f::Dot(plane.GetNormal(), velocity));
  return false;
}

bool CMVESetPosition::GetValue(const CVarContext& ctx, int frame, CVector3f& velocity,
                               CVector3f& position) const {
  mInput1->GetValue(ctx, frame, position);
  return false;
}

bool CMVESetPositionWithVelocity::GetValue(const CVarContext& ctx, int frame, CVector3f& velocity,
                                           CVector3f& position) const {
  const CVector3f old = position;
  mInput1->GetValue(ctx, frame, position);
  velocity = position - old;
  return false;
}

bool CMVESphereVolume::GetValue(const CVarContext& ctx, int frame, CVector3f& velocity,
                                CVector3f& position) const {
  CVector3f center = CVector3f::skZeroVector;
  float radius = 0.f;
  mInput1->GetValue(ctx, frame, center);
  mInput2->GetValue(ctx, frame, radius);
  if ((position - center).MagSquared() < radius * radius) {
    mInput3->GetValue(ctx, frame, velocity, position);
  }
  return false;
}

bool CMVEBoxVolume::GetValue(const CVarContext& ctx, int frame, CVector3f& velocity,
                             CVector3f& position) const {
  CVector3f center = CVector3f::skZeroVector;
  CVector3f size = CVector3f::skZeroVector;
  mInput1->GetValue(ctx, frame, center);
  mInput2->GetValue(ctx, frame, size);
  size *= 0.5f;
  if (CAABox(center - size, size + center).PointInside(position)) {
    mInput3->GetValue(ctx, frame, velocity, position);
  }
  return false;
}

bool CMVECurlNoise::GetValue(const CVarContext& ctx, int frame, CVector3f& velocity,
                             CVector3f& position) const {
  CVector3f noise;
  mInput1->GetValue(ctx, frame, noise);
  switch (mMode) {
  case 0:
    position += noise;
    break;
  case 1: {
    float blend = 1.f;
    mInput2->GetValue(ctx, frame, blend);
    position += velocity * (1.f - blend) + noise * blend;
    break;
  }
  }
  return false;
}

bool CMVECurlNoise::DoesNodeFinalizePosition() const { return mMode == 1; }

bool CMVEImplosion::IsNodeCapableOfKillingParticle() const { return mKills; }

bool CMVELinearImplosion::IsNodeCapableOfKillingParticle() const { return mKills; }

bool CMVEExponentialImplosion::IsNodeCapableOfKillingParticle() const { return mKills; }

bool CMVEBounce::IsNodeCapableOfKillingParticle() const { return mDies; }
