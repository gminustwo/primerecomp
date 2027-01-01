#pragma once

#include "GuiSys/CGuiCompoundWidget.hpp"
#include "types.h"

// Widgets of which one is selected.
class CGuiGroup : public CGuiCompoundWidget {
public:
  CGuiGroup(CInputStream& in, CGuiFrame* frame);

  static CGuiWidget* Create(CInputStream& in, CGuiFrame* frame);
  static void PutTo(COutputStream& out, int selectedWorker);

  EWidgetType GetWidgetType() const override;
  bool AddWorkerWidget(CGuiWidget* worker) override;
  void OnToggleActive() override;

  CGuiWidget* GetSelectedWidget() const;
  void SelectWorkerWidget(int id, bool setActive, bool setVisible);

private:
  int mWorkerCount;
  int mSelectedWorker;
};
CHECK_SIZEOF(CGuiGroup, 0x110);
