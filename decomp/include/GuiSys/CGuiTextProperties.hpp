#pragma once

#include "GuiSys/NGuiUtils.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector2i.hpp"
#include "rstl/string.hpp"
#include "types.h"

// How a text looks.
class CGuiTextProperties {
public:
  CGuiTextProperties();
  CGuiTextProperties(CInputStream& in);
  CGuiTextProperties(const rstl::string& font, bool wrap, bool leftToRight,
                     NGuiUtils::EJustificationH justification,
                     NGuiUtils::EJustificationV verticalJustification, float scale,
                     const CColor4f& fontColor, const CColor4f& outlineColor,
                     const CColor4f& geometryColor, int outlineSize, const CVector2i& extents,
                     const CVector2i& x64, const CVector2i& x6c, bool renderDuringRebuild);

  void PutTo(COutputStream& out) const;

private:
  friend class CGuiTextSupport;

  rstl::string mFont;
  bool mWrap;
  bool mLeftToRight;
  NGuiUtils::EJustificationH mJustification;
  NGuiUtils::EJustificationV mVerticalJustification;
  float mScale;
  CColor4f mFontColor;
  CColor4f mOutlineColor;
  CColor4f mGeometryColor;
  int mOutlineSize;
  CVector2i mExtents;
  CVector2i x64_;
  CVector2i x6c_;
  bool mRenderDuringRebuild;
};
CHECK_SIZEOF(CGuiTextProperties, 0x78);
