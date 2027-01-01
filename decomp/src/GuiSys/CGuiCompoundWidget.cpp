#include "GuiSys/CGuiCompoundWidget.hpp"

CGuiCompoundWidget::CGuiCompoundWidget(CInputStream& in, CGuiFrame* frame)
: CGuiWidget(in, frame) {}

CGuiCompoundWidget::~CGuiCompoundWidget() {}

CGuiWidget* CGuiCompoundWidget::GetWorkerWidget(int id) const {
  for (CGuiWidget* widget = ChildWidget(); widget != nullptr; widget = widget->NextWidget()) {
    if (widget->GetWorkerId() == id) {
      return widget;
    }
  }
  return nullptr;
}

void CGuiCompoundWidget::OnToggleActive() {
  for (CGuiWidget* widget = ChildWidget(); widget != nullptr; widget = widget->NextWidget()) {
    widget->SetIsActive(GetIsActive());
  }
}

void CGuiCompoundWidget::OnToggleVisible() {
  for (CGuiWidget* widget = ChildWidget(); widget != nullptr; widget = widget->NextWidget()) {
    widget->SetIsVisible(GetIsVisible());
  }
}

CGuiWidget::EWidgetType CGuiCompoundWidget::GetWidgetType() const { return kWT_None; }
