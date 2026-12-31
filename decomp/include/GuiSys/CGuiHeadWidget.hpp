#pragma once

#include "GuiSys/CGuiWidget.hpp"
#include "types.h"

// Above all of a frame's others.
class CGuiHeadWidget : public CGuiWidget {
public:
  CGuiHeadWidget(CInputStream& in, CGuiFrame* frame);

  static CGuiWidget* Create(CInputStream& in, CGuiFrame* frame);

  EWidgetType GetWidgetType() const override;
};
CHECK_SIZEOF(CGuiHeadWidget, 0x108);
