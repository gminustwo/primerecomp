#pragma once

#include "GuiSys/CGuiWidget.hpp"
#include "types.h"

// One whose children do its work, each with a number.
class CGuiCompoundWidget : public CGuiWidget {
public:
  CGuiCompoundWidget(CInputStream& in, CGuiFrame* frame);

  ~CGuiCompoundWidget() override;
  EWidgetType GetWidgetType() const override;
  void OnToggleActive() override;
  void OnToggleVisible() override;
  virtual CGuiWidget* GetWorkerWidget(int id) const;
};
CHECK_SIZEOF(CGuiCompoundWidget, 0x108);
