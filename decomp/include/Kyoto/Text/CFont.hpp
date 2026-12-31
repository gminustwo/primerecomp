#pragma once

#include "Kyoto/Basics/COsContext.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "rstl/key_value_vector.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CGraphicsTextureToken;
class CInputStream;
class CTexture;
class IObjectStore;

// The letters of a font: where each is in a texture and how much room it takes. There is a texture
// for each group of languages (an atlas).
class CFont {
public:
  // The names are guesses, from the languages that use them.
  enum EAtlasTypes {
    kAT_Invalid = -1,
    kAT_Latin,
    kAT_Japanese,
    kAT_SimplifiedChinese,
    kAT_TraditionalChinese,
    kAT_Korean,
    kAT_Max
  };

  // A letter and how it is drawn. The flags that aren't in the metrics have no names yet.
  struct SGlyphSettings {
    // In the atlas of the language in use.
    SGlyphSettings(ushort character, bool bold, bool italic, bool x3_2, bool x3_3, bool ruby);
    SGlyphSettings(ushort character, uchar atlas, bool bold, bool italic, bool x3_2, bool x3_3,
                   bool ruby);
    explicit SGlyphSettings(CInputStream& in);

    // What letters are sorted by.
    inline uint GetKey() const { return *reinterpret_cast< const uint* >(this); }

    ushort mCharacter;
    uchar mAtlas;
    bool mBold : 1;
    bool mItalic : 1;
    bool x3_2_ : 1;
    bool x3_3_ : 1;
    bool mRuby : 1;
    uchar x3_5_ : 3;
  };

  struct SGlyphInfo {
    SGlyphInfo();
    SGlyphInfo(const CVector2f& offset, const CVector2f& size, const CVector2f& uvMin,
               const CVector2f& uvMax, float advance);
    // The same letter larger or smaller.
    SGlyphInfo(const SGlyphInfo& other, float scale);
    explicit SGlyphInfo(CInputStream& in);

    CVector2f mOffset;
    CVector2f mSize;
    CVector2f mUvMin;
    CVector2f mUvMax;
    float mAdvance;
  };

  struct SFontMetrics {
    // The style to take a letter from that this one doesn't have.
    enum EAltFont { kAF_None, kAF_Regular, kAF_Bold, kAF_Italic };

    SFontMetrics();
    SFontMetrics(float ascender, float descender, float leading, EAltFont altFont);
    explicit SFontMetrics(CInputStream& in);

    float mAscender;
    float mDescender;
    float mLeading;
    EAltFont mAltFont;
  };

  CFont(IObjectStore* store, CInputStream& in);

  static EAtlasTypes GetAtlasFromLanguage(COsContext::ELanguage language);
  static int GetMetricsIndex(EAtlasTypes atlas, bool bold, bool italic, bool ruby);

  // The letter that stands for those the font doesn't have.
  const SGlyphSettings& GetErrorGlyphSettings(EAtlasTypes atlas) const;
  CObjectId GetTextureFontId(EAtlasTypes atlas) const;
  float GetPointSize(EAtlasTypes atlas) const;
  float GetPointSpacing(EAtlasTypes atlas, bool ruby) const;
  float GetLineSpacing(EAtlasTypes atlas, bool ruby) const;
  float GetAscenderHeight(EAtlasTypes atlas, bool bold, bool italic, bool ruby) const;
  float GetDescenderHeight(EAtlasTypes atlas, bool bold, bool italic, bool ruby) const;
  float GetLeadingHeight(EAtlasTypes atlas, bool bold, bool italic, bool ruby) const;
  // False when it isn't there, not in the other style and not without one either.
  bool GetGlyphInfo(const SGlyphSettings& settings, SGlyphInfo& info) const;
  // How much closer the second letter moves to the first.
  float GetKerning(const SGlyphSettings& first, const SGlyphSettings& second) const;
  // Its textures hold the distance to the edge of a letter: a guess from the outlines, which need no
  // letters of their own then.
  inline bool IsDistanceField() const { return x68_ & 1; }

private:
  rstl::reserved_vector< CObjectId, kAT_Max > mTextures;
  rstl::optional_object< CToken > mTexture;
  uint x68_;
  rstl::reserved_vector< float, kAT_Max > mPointSizes;
  rstl::reserved_vector< float, kAT_Max > mPointSpacings;
  rstl::reserved_vector< SFontMetrics, 8 * kAT_Max > mMetrics;
  rstl::key_value_vector< uint, SGlyphInfo > mGlyphs;
  // By the two letters, the first in the upper half.
  rstl::key_value_vector< uint, float > mKerning;
};
CHECK_SIZEOF(CFont::SGlyphSettings, 0x4);
CHECK_SIZEOF(CFont::SGlyphInfo, 0x24);
CHECK_SIZEOF(CFont::SFontMetrics, 0x10);
CHECK_SIZEOF(CFont, 0x370);
