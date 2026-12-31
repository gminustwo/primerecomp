#include "GuiSys/CGuiMapWindow.hpp"

#include "Kyoto/Alloc/CMemory.hpp"

#define NEW new ("NA", nullptr)

CGuiWidget* CGuiMapWindow::Create(CInputStream& in, CGuiFrame* frame) { return NEW CGuiMapWindow(in, frame); }

void CGuiMapWindow::PutTo(COutputStream& out, const rstl::vector< CVector3f >& points) { points.PutTo(out); }

CGuiMapWindow::CGuiMapWindow(CInputStream& in, CGuiFrame* frame) : CGuiWidget(in, frame), mPoints(in) {}

CGuiMapWindow::~CGuiMapWindow() {}

CGuiWidget::EWidgetType CGuiMapWindow::GetWidgetType() const { return kWT_MapWindow; }
