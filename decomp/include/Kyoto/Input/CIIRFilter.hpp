#pragma once

#include "rstl/reserved_vector.hpp"
#include "types.h"

// Smooths a value over time.
class IFilter {
public:
  // From steady to quick. The names of the values are guesses.
  enum EFilterResponse : int { kFR_Slowest, kFR_Slow, kFR_Medium, kFR_Fast, kFR_Fastest, kFR_Count };

  IFilter(EFilterResponse response, uint numSteps, float stepSize);
  virtual ~IFilter() = 0;
  virtual void SetResponse(EFilterResponse response) = 0;
  virtual float Update(float value) = 0;
  virtual float UpdateForceOutput(float value, float output) = 0;
  virtual void ResetTo(float value) = 0;

protected:
  typedef rstl::reserved_vector< float, 10 > THistory; // the newest one is last

  // The names of the fields are guesses.
  THistory mHistory; // of the values, or of how they move
  EFilterResponse mResponse;
  uint mNumSteps; // 1: the output is held to steps
  float mStepSize;
  bool mRising;
  int mStep;
};
CHECK_SIZEOF(IFilter, 0x48);

inline IFilter::~IFilter() {}

class CIIRFilter : public IFilter {
public:
  enum EFilterType { kFT_IIR, kFT_AdaptiveIIR, kFT_ResponsiveAdaptiveIIR, kFT_UltraResponsiveAdaptiveIIR };

  CIIRFilter(EFilterType type, EFilterResponse response, uint numSteps, float stepSize);
  ~CIIRFilter() override;
  void SetResponse(EFilterResponse response) override;
  float Update(float value) override;
  float UpdateForceOutput(float value, float output) override;
  void ResetTo(float value) override;

private:
  float UpdateIIR(float value);
  float UpdateAdaptiveIIR(float value);
  float UpdateResponsiveAdaptiveIIR(float value);
  float UpdateUltraResponsiveAdaptiveIIR(float value);
  // How far the value is from the average of the last ones; it becomes one of them.
  float MovementFromAverage(float value);
  // Which step the output is on; it has to go half a step back before the lower one counts.
  inline void UpdateStep(int value, int stepSize);

  EFilterType mType;
  THistory mInputs;
  THistory mOutputs;
  rstl::reserved_vector< float, 2 > mInputWeights; // for the last two
  rstl::reserved_vector< float, 2 > mOutputWeights;
};
CHECK_SIZEOF(CIIRFilter, 0xc0);
