#pragma once

#include "Kyoto/Math/CMayaSpline.hpp"
#include "Kyoto/Math/CPIDController.hpp"
#include "Kyoto/Math/CVector4f.hpp"

// Brings a number to a target over time, each kind in its own way.
class CConvergence {
public:
  enum EConvergenceType {
    kCT_Spring,
    kCT_PID,
    kCT_Velocity,
    kCT_Instant,
    kCT_Proportional,
    kCT_Gaussian = 6,
  };

  CConvergence(float initial, float target, EConvergenceType type);
  virtual ~CConvergence();
  virtual void Reset();
  // Goes on from where another one is.
  virtual void ResetFrom(const CConvergence* other);
  // Returns the new value.
  virtual float Update(float dt) = 0;
  virtual void SetInitialValue(float value) { mInitialValue = value; }
  virtual void SetTarget(float target) { mTarget = target; }
  virtual void SetValue(float value) { mValue = value; }
  virtual void SetVelocity(float velocity) {}
  virtual float GetTarget() const;
  virtual float GetValue() const;
  virtual float GetVelocity() const;
  virtual void ResetToValue(float value);

  EConvergenceType GetType() const { return mType; }

protected:
  float mInitialValue;
  float mValue;
  float mTarget;
  EConvergenceType mType;
};
CHECK_SIZEOF(CConvergence, 0x18);

class CSpringConvergence : public CConvergence {
public:
  enum EWobblePrevention { kWP_No, kWP_Yes };

  // With just enough damping not to swing.
  CSpringConvergence(float initial, float target, float springConstant, float timeScale, float maxDistance,
                     EWobblePrevention wobblePrevention);
  CSpringConvergence(float initial, float target, float springConstant, float dampingConstant, float timeScale,
                     float maxDistance, EWobblePrevention wobblePrevention);

  static float CalculateCriticalDampingConstant(float springConstant);

  void Reset() override;
  void ResetFrom(const CConvergence* other) override;
  float Update(float dt) override;
  void SetVelocity(float velocity) override { mVelocity = velocity; }
  float GetVelocity() const override { return mVelocity; }
  void ResetToValue(float value) override;

private:
  float mSpringConstant;
  float mDampingConstant;
  float mTimeScale;
  float mVelocity;
  float mMaxDistance; // the value never lags further behind
  EWobblePrevention mWobblePrevention;
};
CHECK_SIZEOF(CSpringConvergence, 0x30);

class CPIDConvergence : public CConvergence {
public:
  CPIDConvergence(float initial, float target, uint type, float proportional, float integral, float derivative,
                  float tolerance);
  void Reset() override;
  void ResetFrom(const CConvergence* other) override;
  float Update(float dt) override;
  void SetVelocity(float velocity) override { mVelocity = velocity; }
  float GetVelocity() const override { return mVelocity; }
  void ResetToValue(float value) override;

private:
  CPIDController mController;
  float mVelocity;
  float mTolerance;
};
CHECK_SIZEOF(CPIDConvergence, 0x60);

class CVelocityConvergence : public CConvergence {
public:
  CVelocityConvergence(float initial, float target, float acceleration, float maxVelocity, float maxDistance);
  void Reset() override;
  void ResetFrom(const CConvergence* other) override;
  float Update(float dt) override;
  void SetVelocity(float velocity) override { mVelocity = velocity; }
  float GetVelocity() const override { return mVelocity; }
  void ResetToValue(float value) override;

private:
  float mMaxVelocity; // none when 0
  float mVelocity;
  float mAcceleration;
  float mMaxDistance;
};
CHECK_SIZEOF(CVelocityConvergence, 0x28);

class CInstantConvergence : public CConvergence {
public:
  CInstantConvergence(float value);
  float Update(float dt) override;
};
CHECK_SIZEOF(CInstantConvergence, 0x18);

class CProportionalConvergence : public CConvergence {
public:
  // The spline goes from the distance to the speed.
  CProportionalConvergence(float initial, float target, float speed, const CMayaSpline& spline);
  float Update(float dt) override;
  void SetVelocity(float velocity) override { mSpeed = velocity; }
  float GetVelocity() const override { return mSpeed; }

private:
  CMayaSpline mSpline;
  float mSpeed;
};
CHECK_SIZEOF(CProportionalConvergence, 0x58);

class CGaussianConvergenceReal32 : public CConvergence {
public:
  CGaussianConvergenceReal32(float sigma);
  CGaussianConvergenceReal32(float sigma, float initial, float target);
  float Update(float dt) override;
  void SetTarget(float target) override { mTarget = target; }
  void SetValue(float value) override;
  float GetTarget() const override { return mTarget; }
  float GetValue() const override { return mLast1; }
  void ResetToValue(float value) override;
  void SetSigma(float sigma);

private:
  float mSigma;
  CVector4f mKernel;
  float mLast1;
  float mLast2;
  float mLast3;
};
CHECK_SIZEOF(CGaussianConvergenceReal32, 0x38);
