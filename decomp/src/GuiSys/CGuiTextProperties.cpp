#include "GuiSys/CGuiTextProperties.hpp"

#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

static inline void put_vector(COutputStream& out, const CVector2i& v) {
  out.WriteInt32(v.GetX());
  out.WriteInt32(v.GetY());
}

CGuiTextProperties::CGuiTextProperties()
: mWrap(true)
, mLeftToRight(true)
, mJustification(NGuiUtils::kJH_Center)
, mVerticalJustification(NGuiUtils::kJV_Center)
, mScale(1.0f)
, mFontColor(1.0f, 1.0f, 1.0f, 1.0f)
, mOutlineColor(1.0f, 1.0f, 1.0f, 1.0f)
, mGeometryColor(1.0f, 1.0f, 1.0f, 1.0f)
, mOutlineSize(0)
, mExtents(CVector2i::skOneVector)
, x64_(CVector2i::skOneVector)
, x6c_(CVector2i::skZeroVector)
, mRenderDuringRebuild(false) {}

CGuiTextProperties::CGuiTextProperties(CInputStream& in)
: mFont(in, rstl::string::EStreamFormat(1))
, mWrap(in.ReadBool())
, mLeftToRight(in.ReadBool())
, mJustification(static_cast< NGuiUtils::EJustificationH >(in.ReadInt32()))
, mVerticalJustification(static_cast< NGuiUtils::EJustificationV >(in.ReadInt32()))
, mScale(in.Get< float >())
, mFontColor(in)
, mOutlineColor(in)
, mGeometryColor(in)
, mOutlineSize(in.ReadInt32())
, mExtents(in)
, x64_(in)
, x6c_(in)
, mRenderDuringRebuild(in.ReadBool()) {}

CGuiTextProperties::CGuiTextProperties(
    const rstl::string& font, bool wrap, bool leftToRight,
    NGuiUtils::EJustificationH justification, NGuiUtils::EJustificationV verticalJustification,
    float scale, const CColor4f& fontColor, const CColor4f& outlineColor,
    const CColor4f& geometryColor, int outlineSize, const CVector2i& extents, const CVector2i& x64,
    const CVector2i& x6c, bool renderDuringRebuild)
: mFont(font)
, mWrap(wrap)
, mLeftToRight(leftToRight)
, mJustification(justification)
, mVerticalJustification(verticalJustification)
, mScale(scale)
, mFontColor(fontColor)
, mOutlineColor(outlineColor)
, mGeometryColor(geometryColor)
, mOutlineSize(outlineSize)
, mExtents(extents)
, x64_(x64)
, x6c_(x6c)
, mRenderDuringRebuild(renderDuringRebuild) {}

void CGuiTextProperties::PutTo(COutputStream& out) const {
  mFont.PutTo(out);
  out.WriteBool(mWrap);
  out.WriteBool(mLeftToRight);
  out.WriteInt32(mJustification);
  out.WriteInt32(mVerticalJustification);
  out.WriteReal32(mScale);
  mFontColor.PutTo(out);
  mOutlineColor.PutTo(out);
  mGeometryColor.PutTo(out);
  out.WriteInt32(mOutlineSize);
  put_vector(out, mExtents);
  put_vector(out, x64_);
  put_vector(out, x6c_);
  out.WriteBool(mRenderDuringRebuild);
}
