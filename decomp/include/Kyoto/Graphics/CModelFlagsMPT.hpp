#pragma once

#include "Kyoto/Math/CColor4f.hpp"
#include "rstl/enum_bit_field.hpp"
#include "types.h"

class CGraphicsState;
class CModelRenderState;
class CSceneRenderContext;

// Bits 0 to 19; those whose functions tell have names, all guesses.
enum EModelFlagMPT {
  kMF_DepthCompare,
  kMF_DepthUpdate,
  kMF_UnsortedOnly,
  kMF_DepthBackwards,
  kMF_DepthEqualFail,
  kMF_WriteZBufferFirst = 5,
  kMF_WriteZBufferFirst2 = 6,
  kMF_CullModeOff = 7,
  kMF_DepthRangeNear = 8,
  kMF_DepthRangeWorld = 9,
  kMF_DepthRangeMiddle = 10,
  kMF_DepthRangeNearest = 11,
  kMF_Unknown11 = 11,
  kMF_Unknown12 = 12,
  kMF_Unknown13 = 13,
  kMF_Unknown14 = 14,
  kMF_Unknown15 = 15,
  kMF_StencilWrite = 17,
  kMF_CullBack = 18,
  kMF_Max = 20
};

// How a model is blended and drawn: the GameCube game's CModelFlags, larger.
class CModelFlagsMPT {
public:
  // As in the GameCube game where the functions' names tell.
  enum ETrans {
    kT_Opaque = 0,
    kT_Modulate = 1,
    kT_ModulateIncan = 2, // only what glows
    kT_Add = 3,
    kT_Darken = 4,
    kT_AlphaBlended = 6,
    kT_Additive = 8,
    kT_AdditiveRGB = 9
  };
  typedef rstl::enum_bit_field< EModelFlagMPT, uint, kMF_Max > TFlags;

  CModelFlagsMPT(ETrans trans, float alpha);
  CModelFlagsMPT(ETrans trans, const CColor4f& color);
  CModelFlagsMPT(const CModelFlagsMPT& other, TFlags flags);
  CModelFlagsMPT(const CModelFlagsMPT& other, ETrans trans, const CColor4f& color);

  static CModelFlagsMPT AlphaBlended(float alpha);
  static CModelFlagsMPT AlphaBlended(const CColor4f& color);
  static CModelFlagsMPT Additive(float alpha);
  static CModelFlagsMPT Additive(const CColor4f& color);
  static CModelFlagsMPT AdditiveRGB(const CColor4f& color);
  static CModelFlagsMPT ColorModulate(const CColor4f& color);
  static CModelFlagsMPT ColorModulateIncan(const CColor4f& color);
  static CModelFlagsMPT ColorAdd(const CColor4f& color);
  static CModelFlagsMPT ColorDarken(float alpha);
  static CModelFlagsMPT Normal();

  CModelFlagsMPT DepthCompareUpdate(bool compare, bool update) const;
  CModelFlagsMPT DepthBackwards() const;
  CModelFlagsMPT DepthEqualFail() const;
  CModelFlagsMPT NoDepthCompare() const;
  CModelFlagsMPT SetWriteZBufferBeforeRender(bool a, bool b) const;
  CModelFlagsMPT DrawUnsortedOnly(bool only) const;
  CModelFlagsMPT CullModeOff() const;
  CModelFlagsMPT WithOtherFlags(TFlags flags) const; // on top of those it has
  CModelFlagsMPT WithColorModulate(const CColor4f& color) const;
  CModelFlagsMPT WithColorModulateIncan(const CColor4f& color) const;
  CModelFlagsMPT WithColorAdd(const CColor4f& color) const;
  CModelFlagsMPT WithColorDarken(float alpha) const;
  CModelFlagsMPT WithAlphaBlended(float alpha) const;
  CModelFlagsMPT WithAlphaBlended(const CColor4f& color) const;
  CModelFlagsMPT WithNewColor(const CColor4f& color) const;
  CModelFlagsMPT WithStencilWrite(uchar a, uchar b) const;

  ETrans GetTrans() const;
  const CColor4f& GetColor() const;
  TFlags GetOtherFlags() const;
  CModelRenderState CreateModelRenderState(const CModelRenderState& state,
                                           const CSceneRenderContext& context) const;
  CGraphicsState CreateGraphicsState(const CSceneRenderContext& context) const;
  bool ShouldRender() const;
  bool CanRenderUnsorted() const;
  inline bool operator==(const CModelFlagsMPT& other) const {
    return mTrans == other.mTrans && mFlags.GetBits() == other.mFlags.GetBits() && mColor.GetRed() == other.mColor.GetRed() &&
           mColor.GetGreen() == other.mColor.GetGreen() && mColor.GetBlue() == other.mColor.GetBlue() &&
           mColor.GetAlpha() == other.mColor.GetAlpha();
  }

private:
  static const uint skDefaultFlags = 1 << kMF_DepthCompare | 1 << kMF_DepthUpdate;

  inline void UpdateRenderPasses();
  inline CModelFlagsMPT WithFlag(EModelFlagMPT flag, bool on) const;

  ETrans mTrans;
  TFlags mFlags;
  ushort mRenderPasses; // guess: 0 when the color makes it invisible, bit 0 when it is blended
  CColor4f mColor;
  uchar mStencil[2];
};
CHECK_SIZEOF(CModelFlagsMPT, 0x20);
