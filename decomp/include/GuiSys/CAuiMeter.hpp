#pragma once

#include "GuiSys/CGuiGroup.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// A row of groups with two widgets each: the first is shown for the full ones, the second for the
// empty ones.
class CAuiMeter : public CGuiGroup {
public:
  CAuiMeter(CInputStream& in, CGuiFrame* frame);

  static CGuiWidget* Create(CInputStream& in, CGuiFrame* frame);
  static void PutTo(COutputStream& out, int capacity);

  ~CAuiMeter() override;
  EWidgetType GetWidgetType() const override;
  bool AddWorkerWidget(CGuiWidget* worker) override;
  void OnToggleVisible() override;
  CGuiWidget* GetWorkerWidget(int id) const override;

  void SetCapacity(int capacity);
  void UpdateMeterWorkers();
  void SetCurrValue(int value);

private:
  int mCapacity;
  int mValue;
  rstl::vector< CGuiGroup* > mWorkers;
};
CHECK_SIZEOF(CAuiMeter, 0x128);
