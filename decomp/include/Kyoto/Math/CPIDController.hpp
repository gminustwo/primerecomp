#pragma once

#include "types.h"

// Brings one number to a target. Prime 3 has the same class; the names are from there.
class CPIDController {
public:
  // What the third gain works on: how the error changes, or how the number itself does.
  enum EPIDType { kPT_Error, kPT_Measured };

  CPIDController(float value, EPIDType type, float proportional, float integral, float derivative);
  ~CPIDController() {}

  void Update(float target, float current, float dt);
  // Moves everything it remembers of the number.
  void Localize(float delta);
  void ResetToValue(float value);

  float GetOutput() const { return mOutput; }

private:
  EPIDType mType;
  float mProportional;
  float mIntegral;
  float mDerivative;
  float mOutput;
  float mPreviousOutput;
  // The number and its error: now, one step and two steps ago
  float mMeasured;
  float mMeasured1;
  float mMeasured2;
  float mTarget;
  float mError;
  float mError1;
  float mError2;
  float mProportionalTerm;
  float mIntegralTerm;
  float mDerivativeTerm;
};
CHECK_SIZEOF(CPIDController, 0x40);
