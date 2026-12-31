#include "GuiSys/CGuiHeadWidget.hpp"

#include "GuiSys/CGuiFrame.hpp"

CGuiWidget* CGuiHeadWidget::Create(CInputStream& in, CGuiFrame* frame) {
  CGuiHeadWidget* widget = NEW CGuiHeadWidget(in, frame);
  frame->SetHeadWidget(widget);
  return widget;
}

CGuiHeadWidget::CGuiHeadWidget(CInputStream& in, CGuiFrame* frame) : CGuiWidget(in, frame) {}

CGuiWidget::EWidgetType CGuiHeadWidget::GetWidgetType() const { return kWT_HeadWidget; }
