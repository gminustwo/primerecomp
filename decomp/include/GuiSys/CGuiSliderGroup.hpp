#pragma once

#include "GuiSys/CGuiCompoundWidget.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

// A value to be chosen with a slider that moves between two widgets.
class CGuiSliderGroup : public CGuiCompoundWidget {
public:
  enum EState { kS_None, kS_Decreasing, kS_Increasing };

  CGuiSliderGroup(CInputStream& in, CGuiFrame* frame);

  static CGuiWidget* Create(CInputStream& in, CGuiFrame* frame);
  static void PutTo(COutputStream& out, float min, float max, float current, float increment);

  ~CGuiSliderGroup() override;
  void Update(float dt) override;
  EWidgetType GetWidgetType() const override;
  void ProcessControllerInput(const NGuiUtils::SWidgetInput& input) override;
  bool AddWorkerWidget(CGuiWidget* worker) override;
  CGuiWidget* GetWorkerWidget(int id) const override;

  bool MAF_Decrement();
  bool MAF_Increment();
  void SetCurVal(float value);
  void SetMaxVal(float max);
  void SetMinVal(float min);
  void SetIncrement(float increment);
  void SetSelectionChangedCallback(
      const TFunctorR< void, CGuiSliderGroup* const, const float >& callback);

  inline float GetCurVal() const { return mRoundedCurVal; }
  inline EState GetState() const { return mState; }

private:
  float mMinVal;
  float mMaxVal;
  float mRoundedCurVal;
  float mIncrement;
  float mCurVal;
  rstl::reserved_vector< CGuiWidget*, 2 > mSliderRangeWidgets;
  TFunctorR< void, CGuiSliderGroup* const, const float > mSelectionChanged;
  EState mState;
  bool mInputPending;
};
CHECK_SIZEOF(CGuiSliderGroup, 0x160);
