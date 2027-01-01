#include "GuiSys/CGuiWidgetDrawParms.hpp"

const CGuiWidgetDrawParms CGuiWidgetDrawParms::sDefaultDrawParms(1.f, CVector3f(0.f, 0.f, 0.f), false);

CGuiWidgetDrawParms::CGuiWidgetDrawParms(float alpha, const CVector3f& offset, bool drawFaceReflection)
: mAlpha(alpha), mCameraOffset(offset), mDrawFaceReflection(drawFaceReflection) {}

float CGuiWidgetDrawParms::GetAlpha() const { return mAlpha; }

const CVector3f& CGuiWidgetDrawParms::GetCameraOffset() const { return mCameraOffset; }

bool CGuiWidgetDrawParms::GetDrawFaceReflection() const { return mDrawFaceReflection; }

const CGuiWidgetDrawParms& CGuiWidgetDrawParms::Default() { return sDefaultDrawParms; }
