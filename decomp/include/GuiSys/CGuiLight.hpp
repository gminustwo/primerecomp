#pragma once

#include "GuiSys/CGuiWidget.hpp"
#include "Kyoto/Graphics/CLight.hpp"
#include "types.h"

class CGuiLight : public CGuiWidget {
public:
  CGuiLight();
  CGuiLight(CInputStream& in, CGuiFrame* frame);

  static CGuiWidget* Create(CInputStream& in, CGuiFrame* frame);
  static void PutTo(COutputStream& out);

  ~CGuiLight() override;
  EWidgetType GetWidgetType() const override;

  void SetIsVisible(CGuiFrame* frame, bool visible);
  CLight BuildLight() const;

  inline uint GetLightIndex() const { return mLightIndex; }

private:
  ELightType mType;
  float mSpotCutoff; // in degrees
  float x10c_;
  float x110_;
  float x114_;
  uint mLightIndex;
  CColor4f mAmbientColor; // the name is Prime 1's
};
CHECK_SIZEOF(CGuiLight, 0x130);
