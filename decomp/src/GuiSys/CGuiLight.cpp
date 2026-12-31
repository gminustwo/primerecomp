#include "GuiSys/CGuiLight.hpp"

#include "GuiSys/CGuiFrame.hpp"

CGuiWidget* CGuiLight::Create(CInputStream& in, CGuiFrame* frame) {
  return NEW CGuiLight(in, frame);
}

void CGuiLight::PutTo(COutputStream& out) {}

CGuiLight::CGuiLight()
: mType(kLT_Invalid)
, mSpotCutoff(0.f)
, x10c_(0.f)
, x110_(0.f)
, x114_(0.f)
, mLightIndex(0)
, mAmbientColor(0.f, 0.f, 0.f, 1.f) {}

CGuiLight::CGuiLight(CInputStream& in, CGuiFrame* frame)
: CGuiWidget(in, frame)
, mType(kLT_Invalid)
, mSpotCutoff(0.f)
, x10c_(0.f)
, x110_(0.f)
, x114_(0.f)
, mLightIndex(0)
, mAmbientColor(0.f, 0.f, 0.f, 1.f) {}

CGuiLight::~CGuiLight() {}

void CGuiLight::SetIsVisible(CGuiFrame* frame, bool visible) {
  if (visible) {
    frame->AddLight(this);
  } else {
    frame->RemoveLight(this);
  }
  CGuiWidget::SetIsVisible(visible);
}

CLight CGuiLight::BuildLight() const {
  CLight light =
      CLight::CreateAmbientLight(CColor4f(0.f, 0.f, 0.f, 1.f), SLightIntensity::Default());
  const CVector3f position = GetWorldPosition();
  const CVector3f direction = GetWorldTransform().GetColumn(1);
  const SLightColors colors(GetColor());
  const SLightAngleAttenuation angleAttn = SLightAngleAttenuation::FromValues(
      CAbsAngle::FromRadians(0.f), CAbsAngle::FromDegrees(mSpotCutoff));
  switch (mType) {
  case kLT_Spot:
    light = CLight::CreateSpotLight(colors, position, direction, SLightIntensity::Default(),
                                    SLightDistanceAttenuation::None(), angleAttn);
    break;
  case kLT_Point:
    light = CLight::CreatePointLight(colors, position, SLightIntensity::Default(),
                                     SLightDistanceAttenuation::None());
    break;
  case kLT_Directional:
    light = CLight::CreateDirectionalLight(colors, SLightIntensity::Default(), direction);
    break;
  default:
    break;
  }
  return light;
}

CGuiWidget::EWidgetType CGuiLight::GetWidgetType() const { return kWT_Light; }
