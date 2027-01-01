#include "Kyoto/Math/CPIDController.hpp"

CPIDController::CPIDController(float value, EPIDType type, float proportional, float integral, float derivative)
: mType(type)
, mProportional(proportional)
, mIntegral(integral)
, mDerivative(derivative)
, mOutput(0.f)
, mPreviousOutput(0.f)
, mMeasured(value)
, mMeasured1(value)
, mMeasured2(value)
, mTarget(0.f)
, mError(0.f)
, mError1(0.f)
, mError2(0.f)
, mProportionalTerm(0.f)
, mIntegralTerm(0.f)
, mDerivativeTerm(0.f) {}

void CPIDController::Update(float target, float current, float dt) {
  mPreviousOutput = mOutput;
  mMeasured2 = mMeasured1;
  mMeasured1 = mMeasured;
  mError2 = mError1;
  mError1 = mError;

  mTarget = target;
  mMeasured = current;
  mError = mTarget - mMeasured;

  switch (mType) {
  case kPT_Error:
    mProportionalTerm = mProportional * (mError - mError1);
    mIntegralTerm = mIntegral * dt * mError;
    mDerivativeTerm = mDerivative / dt * (mError - 2.f * mError1 + mError2);
    mOutput = mOutput + mProportionalTerm + mIntegralTerm + mDerivativeTerm;
    break;
  case kPT_Measured:
    mProportionalTerm = -mProportional * (mMeasured - mMeasured1);
    mIntegralTerm = mIntegral * dt * mError;
    mDerivativeTerm = -(mDerivative / dt) * (mMeasured - 2.f * mMeasured1 + mMeasured2);
    mOutput = mOutput + mProportionalTerm + mIntegralTerm + mDerivativeTerm;
    break;
  }
}

void CPIDController::Localize(float delta) {
  mTarget += delta;
  mMeasured += delta;
  mMeasured1 += delta;
  mMeasured2 += delta;
}

void CPIDController::ResetToValue(float value) {
  mOutput = 0.f;
  mPreviousOutput = 0.f;
  mMeasured = value;
  mMeasured1 = value;
  mMeasured2 = value;
  mTarget = 0.f;
  mError = 0.f;
  mError1 = 0.f;
  mError2 = 0.f;
  mProportionalTerm = 0.f;
  mIntegralTerm = 0.f;
  mDerivativeTerm = 0.f;
}
