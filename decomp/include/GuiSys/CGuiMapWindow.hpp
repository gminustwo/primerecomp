#pragma once

#include "GuiSys/CGuiWidget.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/vector.hpp"

// Where the map is drawn in a frame. The name of the field is a guess.
class CGuiMapWindow : public CGuiWidget {
public:
  CGuiMapWindow(CInputStream& in, CGuiFrame* frame);
  ~CGuiMapWindow() override;

  static CGuiWidget* Create(CInputStream& in, CGuiFrame* frame);
  static void PutTo(COutputStream& out, const rstl::vector< CVector3f >& points);

  EWidgetType GetWidgetType() const override;

  inline const rstl::vector< CVector3f >& GetPoints() const { return mPoints; }

private:
  rstl::vector< CVector3f > mPoints;
};
CHECK_SIZEOF(CGuiMapWindow, 0x118);
