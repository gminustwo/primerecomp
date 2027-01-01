#include "GuiSys/CGuiSliderGroup.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

CGuiWidget* CGuiSliderGroup::Create(CInputStream& in, CGuiFrame* frame) {
  return NEW CGuiSliderGroup(in, frame);
}

void CGuiSliderGroup::PutTo(COutputStream& out, float min, float max, float current,
                            float increment) {
  out.WriteReal32(min);
  out.WriteReal32(max);
  out.WriteReal32(current);
  out.WriteReal32(increment);
}

CGuiSliderGroup::CGuiSliderGroup(CInputStream& in, CGuiFrame* frame)
: CGuiCompoundWidget(in, frame)
, mMinVal(in.Get< float >())
, mMaxVal(in.Get< float >())
, mRoundedCurVal(in.Get< float >())
, mIncrement(in.Get< float >())
, mCurVal(mRoundedCurVal)
, mSliderRangeWidgets(2, nullptr)
, mSelectionChanged()
, mState(kS_None)
, mInputPending(false) {}

CGuiSliderGroup::~CGuiSliderGroup() {}

void CGuiSliderGroup::Update(float dt) {
  const float delta = mIncrement * dt * 60.0f;
  float upper = mMinVal;
  while (upper <= mCurVal) {
    upper += mIncrement;
  }
  if (mMaxVal < upper) {
    upper = mMaxVal;
  }
  const float lower = upper - mIncrement;
  const float previous = mCurVal;
  if (mState == kS_Decreasing) {
    const float limit = mInputPending ? mMinVal : lower;
    const float value = previous - delta;
    mCurVal = value < limit ? limit : value;
  } else if (mState == kS_Increasing) {
    if (mInputPending) {
      const float value = delta + previous;
      mCurVal = mMaxVal < value ? mMaxVal : value;
    } else if (previous != lower) {
      const float value = delta + previous;
      mCurVal = upper < value ? upper : value;
    }
  }
  if (previous == mCurVal) {
    mState = kS_None;
  }
  const float previousRounded = mRoundedCurVal;
  mRoundedCurVal = upper - mCurVal > mCurVal - lower ? lower : upper;
  if (previousRounded != mRoundedCurVal && mSelectionChanged) {
    mSelectionChanged(this, previousRounded);
  }

  const float t = mMaxVal == mMinVal ? 0.0f : (mCurVal - mMinVal) / (mMaxVal - mMinVal);
  CGuiWidget* slider = mSliderRangeWidgets[0];
  CGuiWidget* end = mSliderRangeWidgets[1];
  const CVector3f from = slider->GetIdlePosition();
  const CVector3f to = end->GetIdlePosition();
  slider->SetLocalPosition(from * (1.0f - t) + to * t);
  mInputPending = false;
}

void CGuiSliderGroup::ProcessControllerInput(const NGuiUtils::SWidgetInput& input) {
  if (input.mLeft) {
    MAF_Decrement();
  } else if (input.mRight) {
    MAF_Increment();
  }
}

bool CGuiSliderGroup::MAF_Decrement() {
  mState = kS_Decreasing;
  mInputPending = true;
  return true;
}

bool CGuiSliderGroup::MAF_Increment() {
  mState = kS_Increasing;
  mInputPending = true;
  return true;
}

bool CGuiSliderGroup::AddWorkerWidget(CGuiWidget* worker) {
  const int id = worker->GetWorkerId();
  if (id >= 0 && id <= 1) {
    mSliderRangeWidgets[id] = worker;
  }
  return true;
}

CGuiWidget* CGuiSliderGroup::GetWorkerWidget(int id) const {
  return id >= 0 && id <= 1 ? mSliderRangeWidgets[id] : nullptr;
}

void CGuiSliderGroup::SetCurVal(float value) {
  mRoundedCurVal = CMath::Clamp(mMinVal, value, mMaxVal);
  mCurVal = mRoundedCurVal;
}

void CGuiSliderGroup::SetMaxVal(float max) {
  mMaxVal = max;
  SetCurVal(mRoundedCurVal);
}

void CGuiSliderGroup::SetMinVal(float min) {
  mMinVal = min;
  SetCurVal(mRoundedCurVal);
}

void CGuiSliderGroup::SetIncrement(float increment) { mIncrement = increment; }

void CGuiSliderGroup::SetSelectionChangedCallback(
    const TFunctorR< void, CGuiSliderGroup* const, const float >& callback) {
  mSelectionChanged = callback;
}

CGuiWidget::EWidgetType CGuiSliderGroup::GetWidgetType() const { return kWT_SliderGroup; }
