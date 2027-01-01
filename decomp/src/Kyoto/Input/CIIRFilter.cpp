#include "Kyoto/Input/CIIRFilter.hpp"

#include "Kyoto/Input/CFIRFilter.hpp"
#include "Kyoto/Math/CMath.hpp"

static const float skNewestInputWeights[] = {0.9f, 0.5f, 0.3f, 0.2f, 0.1f};
static const float skOlderOutputWeights[] = {0.f, 0.1f, 0.3f, 0.4f, 0.4f};
static const float skNewestOutputWeights[] = {0.1f, 0.4f, 0.4f, 0.4f, 0.5f};

// The steps are counted in millionths, from -2.
static const float skStepScale = 1000000.f;
static const int skStepOffset = 2000000;

template < typename THistory >
static inline float Average(const THistory& history) {
  float sum = 0.f;
  for (const float& value : history) {
    sum += value;
  }
  return sum * 0.1f;
}

template < typename THistory >
static inline void Remember(THistory& history, float value) {
  float* const last = history.data() + (history.size() - 1);
  for (float* it = history.data(); it != last; ++it) {
    *it = it[1];
  }
  *last = value;
}

template < typename THistory >
static inline float Newest(const THistory& history) {
  return history[history.size() - 1];
}

IFilter::IFilter(EFilterResponse response, uint numSteps, float stepSize)
: mHistory(10, 0.f), mResponse(response), mNumSteps(numSteps), mStepSize(stepSize), mRising(true), mStep(0) {}

CFIRFilter::CFIRFilter(EFilterResponse response, uint numSteps, float stepSize)
: IFilter(response, numSteps, stepSize), mWeights(10, 0.1f) {
  CFIRFilter::SetResponse(response);
}

void CFIRFilter::SetResponse(EFilterResponse response) {
  mResponse = response;
  switch (response) {
  case kFR_Slowest:
  case kFR_Slow:
  case kFR_Medium: {
    float weight = 0.1f;
    for (int i = 0; i < mWeights.size(); ++i) {
      mWeights[i] = weight;
      weight += 0.1f;
    }
    break;
  }
  case kFR_Fast:
    for (int i = 0; i < mWeights.size(); ++i) {
      mWeights[i] = 0.1f;
    }
    break;
  case kFR_Fastest:
    for (int i = 0; i < mWeights.size(); ++i) {
      mWeights[i] = 0.05f;
    }
    break;
  default:
    break;
  }
}

float CFIRFilter::Update(float value) {
  for (int i = 0; i < 9; ++i) {
    mHistory[i] = mHistory[i + 1];
  }
  mHistory[mHistory.size() - 1] = value;
  float sum = 0.f;
  const float* history = mHistory.data();
  for (const float& weight : mWeights) {
    sum += weight * *history++;
  }
  return sum;
}

float CFIRFilter::UpdateForceOutput(float value, float output) {
  Update(value);
  return output;
}

void CFIRFilter::ResetTo(float value) {
  for (int i = 0; i < mHistory.size(); ++i) {
    mHistory[i] = value;
  }
}

CIIRFilter::CIIRFilter(EFilterType type, EFilterResponse response, uint numSteps, float stepSize)
: IFilter(response, numSteps, stepSize)
, mType(type)
, mInputs(10, 0.f)
, mOutputs(10, 0.f)
, mInputWeights(2, 0.f)
, mOutputWeights(2, 0.f) {
  CIIRFilter::SetResponse(response);
}

[[gnu::weak]] void CIIRFilter::SetResponse(EFilterResponse response) {
  mResponse = response;
  if (uint(response) < uint(kFR_Count)) {
    mInputWeights[0] = 0.f;
    mInputWeights[1] = skNewestInputWeights[response];
    mOutputWeights[0] = skOlderOutputWeights[response];
    mOutputWeights[1] = skNewestOutputWeights[response];
  }
}

float CIIRFilter::UpdateIIR(float) {
  const int input = mInputs.size();
  const int output = mOutputs.size();
  return mInputWeights[0] * mInputs[input - 2] + mInputWeights[1] * mInputs[input - 1] +
         mOutputWeights[0] * mOutputs[output - 2] + mOutputWeights[1] * mOutputs[output - 1];
}

float CIIRFilter::MovementFromAverage(float value) {
  const float average = Average(mHistory);
  Remember(mHistory, value);
  return __builtin_fabsf(average - value);
}

float CIIRFilter::UpdateAdaptiveIIR(float value) {
  const float average = Average(mInputs);
  const float weight = CMath::FastMin(1.f, MovementFromAverage(value) * 40.f);
  return average * weight + (1.f - weight) * Newest(mOutputs);
}

float CIIRFilter::UpdateResponsiveAdaptiveIIR(float value) {
  const float weight = CMath::FastMin(0.3f, MovementFromAverage(value) * 4.f);
  return weight * Newest(mInputs) + (1.f - weight) * Newest(mOutputs);
}

float CIIRFilter::UpdateUltraResponsiveAdaptiveIIR(float value) {
  const float weight = CMath::FastMin(0.8f, MovementFromAverage(value) * 4.f);
  return weight * Newest(mInputs) + (1.f - weight) * Newest(mOutputs);
}

inline void CIIRFilter::UpdateStep(int value, int stepSize) {
  if (mRising) {
    const int step = value / stepSize;
    if (step > mStep) {
      mStep = step;
    } else {
      const int nearest = (value + stepSize / 2) / stepSize;
      if (nearest < mStep) {
        mRising = false;
        mStep = nearest;
      }
    }
  } else {
    const int nearest = (value + stepSize / 2) / stepSize;
    if (nearest < mStep) {
      mStep = nearest;
    } else {
      const int step = value / stepSize;
      if (step > mStep) {
        mRising = true;
        mStep = step;
      }
    }
  }
}

float CIIRFilter::Update(float value) {
  Remember(mInputs, value);
  float result = 0.f;
  switch (mType) {
  case kFT_IIR:
    result = UpdateIIR(value);
    break;
  case kFT_AdaptiveIIR:
    result = UpdateAdaptiveIIR(value);
    break;
  case kFT_ResponsiveAdaptiveIIR:
    result = UpdateResponsiveAdaptiveIIR(value);
    break;
  case kFT_UltraResponsiveAdaptiveIIR:
    result = UpdateUltraResponsiveAdaptiveIIR(value);
    break;
  }
  Remember(mOutputs, result);
  if (mNumSteps == 1) {
    const int stepSize = int(mStepSize * skStepScale);
    UpdateStep(int(result * skStepScale) + skStepOffset, stepSize);
    return float(mStep * stepSize - skStepOffset) / skStepScale;
  }
  return result;
}

float CIIRFilter::UpdateForceOutput(float value, float output) {
  Remember(mInputs, value);
  switch (mType) {
  case kFT_AdaptiveIIR:
  case kFT_ResponsiveAdaptiveIIR:
  case kFT_UltraResponsiveAdaptiveIIR:
    Remember(mHistory, value);
    break;
  default:
    break;
  }
  Remember(mOutputs, output);
  if (mNumSteps == 1) {
    UpdateStep(int(output * skStepScale) + skStepOffset, int(mStepSize * skStepScale));
  }
  return output;
}

void CIIRFilter::ResetTo(float value) {
  for (int i = 0; i < mInputs.size(); ++i) {
    mInputs[i] = value;
  }
  for (int i = 0; i < mOutputs.size(); ++i) {
    mOutputs[i] = value;
  }
}

CFIRFilter::~CFIRFilter() {}

CIIRFilter::~CIIRFilter() {}
