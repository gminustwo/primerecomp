#include "Kyoto/Text/CFont.hpp"

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/SFactoryDefinition.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"

CFont::CFont(IObjectStore* store, CInputStream& in)
: mTextures(in)
, x68_(in.ReadUint32())
, mPointSizes(in)
, mPointSpacings(in)
, mMetrics(in) {
  const uint numGlyphs = in.ReadUint32();
  mGlyphs.reserve(numGlyphs);
  mKerning.reserve(in.ReadUint32());
  for (uint i = 0; i < numGlyphs; ++i) {
    const SGlyphSettings settings(in);
    const SGlyphInfo info(in);
    const uint numKernings = in.ReadUint32();
    for (uint j = 0; j < numKernings; ++j) {
      const ushort second = in.ReadUint16();
      const float kerning = in.ReadReal32();
      if (kerning != 0.0f) {
        mKerning.insert_sorted(uint(settings.mCharacter << 16 | second), kerning);
      }
    }
    mGlyphs.insert_sorted(settings.GetKey(), info);
  }
  const EAtlasTypes atlas = GetAtlasFromLanguage(COsContext::GetLanguage());
  const CObjectId texture =
      mTextures[atlas] == CObjectId::Invalid() ? mTextures[kAT_Latin] : mTextures[atlas];
  mTexture = store->GetObj(NTextureFormat::build_texture_tag(texture, CObjectId::Invalid()));
  mTexture->Lock();
}

CFont::EAtlasTypes CFont::GetAtlasFromLanguage(COsContext::ELanguage language) {
  static const EAtlasTypes skAtlases[] = {
      kAT_Japanese, kAT_Latin, kAT_Latin, kAT_Latin, kAT_Latin, kAT_Latin, kAT_Latin, kAT_Latin,
      kAT_Latin, kAT_Latin, kAT_SimplifiedChinese, kAT_TraditionalChinese, kAT_Korean,
  };
  return int(language) == -1 ? kAT_Invalid : skAtlases[language];
}

int CFont::GetMetricsIndex(EAtlasTypes atlas, bool bold, bool italic, bool ruby) {
  return atlas * 8 | (bold ? 1 : 0) | (italic ? 2 : 0) | (ruby ? 4 : 0);
}

const CFont::SGlyphSettings& CFont::GetErrorGlyphSettings(EAtlasTypes atlas) const {
  static const uchar latin = GetAtlasFromLanguage(COsContext::kLA_English);
  static SGlyphSettings settings('_', latin, false, false, false, false, false);
  if (mTextures[atlas] == CObjectId::Invalid()) {
    static const SGlyphSettings latinSettings('_', latin, false, false, false, false, false);
    return latinSettings;
  }
  settings.mAtlas = atlas;
  return settings;
}

CObjectId CFont::GetTextureFontId(EAtlasTypes atlas) const { return mTextures[atlas]; }

float CFont::GetPointSize(EAtlasTypes atlas) const { return mPointSizes[atlas]; }

float CFont::GetPointSpacing(EAtlasTypes atlas, bool ruby) const {
  return (ruby ? 0.5f : 1.0f) * mPointSpacings[atlas];
}

float CFont::GetLineSpacing(EAtlasTypes atlas, bool ruby) const {
  return (ruby ? 0.5f : 1.0f) * (mPointSizes[atlas] + mPointSpacings[atlas]);
}

float CFont::GetAscenderHeight(EAtlasTypes atlas, bool bold, bool italic, bool ruby) const {
  return mMetrics[GetMetricsIndex(atlas, bold, italic, ruby)].mAscender;
}

float CFont::GetDescenderHeight(EAtlasTypes atlas, bool bold, bool italic, bool ruby) const {
  return mMetrics[GetMetricsIndex(atlas, bold, italic, ruby)].mDescender;
}

float CFont::GetLeadingHeight(EAtlasTypes atlas, bool bold, bool italic, bool ruby) const {
  return mMetrics[GetMetricsIndex(atlas, bold, italic, ruby)].mLeading;
}

bool CFont::GetGlyphInfo(const SGlyphSettings& settings, SGlyphInfo& info) const {
  if (const SGlyphInfo* found = mGlyphs.find_sorted(settings.GetKey())) {
    info = *found;
    return true;
  }
  const SFontMetrics& metrics = mMetrics[GetMetricsIndex(EAtlasTypes(settings.mAtlas), settings.mBold,
                                                         settings.mItalic, settings.mRuby)];
  if (metrics.mAltFont != SFontMetrics::kAF_None) {
    SGlyphSettings alt(settings);
    switch (metrics.mAltFont) {
    case SFontMetrics::kAF_Regular:
      alt.mBold = false;
      alt.mItalic = false;
      break;
    case SFontMetrics::kAF_Bold:
      alt.mBold = true;
      alt.mItalic = false;
      break;
    case SFontMetrics::kAF_Italic:
      alt.mBold = false;
      alt.mItalic = true;
      break;
    default:
      break;
    }
    if (const SGlyphInfo* found = mGlyphs.find_sorted(alt.GetKey())) {
      info = *found;
      return true;
    }
  }
  const SGlyphSettings plain(settings.mCharacter, settings.mAtlas, false, false, false, false,
                             settings.mRuby);
  if (const SGlyphInfo* found = mGlyphs.find_sorted(plain.GetKey())) {
    info = *found;
    return true;
  }
  return false;
}

float CFont::GetKerning(const SGlyphSettings& first, const SGlyphSettings& second) const {
  if (first.mAtlas != second.mAtlas || first.mBold != second.mBold ||
      first.mItalic != second.mItalic || first.x3_2_ != second.x3_2_ ||
      first.x3_3_ != second.x3_3_ || first.mRuby != second.mRuby) {
    return 0.0f;
  }
  const float* kerning = mKerning.find_sorted(first.mCharacter << 16 | second.mCharacter);
  return kerning != nullptr ? *kerning : 0.0f;
}

CFont::SGlyphSettings::SGlyphSettings(ushort character, bool bold, bool italic, bool x3_2,
                                      bool x3_3, bool ruby)
: mCharacter(character)
, mAtlas(GetAtlasFromLanguage(COsContext::GetLanguage()))
, mBold(bold)
, mItalic(italic)
, x3_2_(x3_2)
, x3_3_(x3_3)
, mRuby(ruby)
, x3_5_(0) {}

CFont::SGlyphSettings::SGlyphSettings(ushort character, uchar atlas, bool bold, bool italic,
                                      bool x3_2, bool x3_3, bool ruby)
: mCharacter(character)
, mAtlas(atlas)
, mBold(bold)
, mItalic(italic)
, x3_2_(x3_2)
, x3_3_(x3_3)
, mRuby(ruby)
, x3_5_(0) {}

CFont::SGlyphSettings::SGlyphSettings(CInputStream& in)
: mCharacter(in.ReadUint16())
, mAtlas(in.ReadUint8())
, mBold(in.ReadBool())
, mItalic(in.ReadBool())
, x3_2_(in.ReadBool())
, x3_3_(in.ReadBool())
, mRuby(in.ReadBool())
, x3_5_(0) {}

CFont::SGlyphInfo::SGlyphInfo()
: mOffset(CVector2f::skZeroVector)
, mSize(CVector2f::skZeroVector)
, mUvMin(CVector2f::skZeroVector)
, mUvMax(CVector2f::skZeroVector)
, mAdvance(0.0f) {}

CFont::SGlyphInfo::SGlyphInfo(const CVector2f& offset, const CVector2f& size,
                              const CVector2f& uvMin, const CVector2f& uvMax, float advance)
: mOffset(offset), mSize(size), mUvMin(uvMin), mUvMax(uvMax), mAdvance(advance) {}

CFont::SGlyphInfo::SGlyphInfo(const SGlyphInfo& other, float scale)
: mOffset(other.mOffset * scale)
, mSize(other.mSize * scale)
, mUvMin(other.mUvMin)
, mUvMax(other.mUvMax)
, mAdvance(other.mAdvance * scale) {}

CFont::SGlyphInfo::SGlyphInfo(CInputStream& in)
: mOffset(in), mSize(in), mUvMin(in), mUvMax(in), mAdvance(in.ReadReal32()) {}

CFont::SFontMetrics::SFontMetrics()
: mAscender(1.0f), mDescender(1.0f), mLeading(1.0f), mAltFont(kAF_None) {}

CFont::SFontMetrics::SFontMetrics(float ascender, float descender, float leading, EAltFont altFont)
: mAscender(ascender), mDescender(descender), mLeading(leading), mAltFont(altFont) {}

CFont::SFontMetrics::SFontMetrics(CInputStream& in)
: mAscender(in.ReadReal32())
, mDescender(in.ReadReal32())
, mLeading(in.ReadReal32())
, mAltFont(EAltFont(in.ReadInt32())) {}

const CFactoryFnReturn FFontFactory(const CObjectTag& tag, const rstl::auto_ptr< uchar >& data,
                                    int size, IObjectStore* store) {
  CMemoryInStream in(data.get(), size);
  const CFormDescriptor form(in);
  CFont* font = NEW CFont(store, in);
  return rstl::auto_ptr< IObj >(NEW TObjOwnerDerivedFromIObj< CFont >(font));
}

extern const SFactoryDefinition FFontFactoryDef;
const SFactoryDefinition FFontFactoryDef = {&FFontFactory, 0, 'FONT'};
