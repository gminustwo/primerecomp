#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "types.h"

class CGuiWidgetDrawParms {
public:
  CGuiWidgetDrawParms(float alpha, const CVector3f& offset, bool drawFaceReflection);

  static const CGuiWidgetDrawParms& Default();

  float GetAlpha() const;
  const CVector3f& GetCameraOffset() const;
  bool GetDrawFaceReflection() const;

private:
  static const CGuiWidgetDrawParms sDefaultDrawParms;

  float mAlpha;
  CVector3f mCameraOffset;
  bool mDrawFaceReflection;
};
CHECK_SIZEOF(CGuiWidgetDrawParms, 0x14);
