#include "Kyoto/Text/NRenderText.hpp"

#include "Kyoto/Graphics/CGraphicsStreamBuilder.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Materials/NMaterialSimpleTexture.hpp"
#include "Kyoto/Math/CColor4i.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "rstl/reserve_by_doubling.hpp"

#include <float.h>

using namespace NMessageTableManager;

namespace NRenderText {

static const CColor4f skWhite(1.0f, 1.0f, 1.0f, 1.0f);
static const CColor4f skYellow(1.0f, 1.0f, 0.0f, 1.0f);

static inline bool HasShadow(const SRenderTextInfo& text) {
  return text.mOptions.Has(kTO_Shadow) && text.mColors.mShadow.GetAlpha() > 0.0f;
}

static inline bool HasOutline(const SRenderTextInfo& text) {
  return !HasShadow(text) && text.mOptions.Has(kTO_Outline) && text.mColors.mOutline.GetAlpha() > 0.0f;
}

static inline bool HasExtents(const SRenderTextInfo& text) {
  return text.mExtents.GetX() > 0.0f && text.mExtents.GetY() > 0.0f;
}

static inline float RoundToWhole(float v) { return __builtin_floorf(v + 0.5f); }

static inline bool IsSameColor(const CColor4i& a, const CColor4i& b) {
  return a.GetRed() == b.GetRed() && a.GetGreen() == b.GetGreen() && a.GetBlue() == b.GetBlue() &&
         a.GetAlpha() == b.GetAlpha();
}

static inline void AccumulateX(SParseTextInfo& info, float min, float max) {
  info.mMin.SetX(CMath::FastMin(info.mMin.GetX(), min));
  info.mMax.SetX(CMath::FastMax(info.mMax.GetX(), max));
}

static inline void AccumulateY(SParseTextInfo& info, float min, float max) {
  info.mMin.SetY(CMath::FastMin(info.mMin.GetY(), min));
  info.mMax.SetY(CMath::FastMax(info.mMax.GetY(), max));
}

static inline void Accumulate(const SParseTextInfo& info, CVector3f& min, CVector3f& max) {
  min.SetX(CMath::FastMin(min.GetX(), info.mMin.GetX()));
  min.SetY(CMath::FastMin(min.GetY(), info.mMin.GetY()));
  max.SetX(CMath::FastMax(max.GetX(), info.mMax.GetX()));
  max.SetY(CMath::FastMax(max.GetY(), info.mMax.GetY()));
}

SRenderTextInfo::SRenderTextInfo(const rstl::vector< rstl::ncrc_ptr< ITextElement > >& elements,
                                 const CVector2f& extents, const CVector2f& spacing,
                                 const SResourceData& resources, const SFontColors& colors,
                                 int outlineSize, const CVector3f& shadowOffset, float xa8,
                                 float fadeTime, float charsPerSecond,
                                 const rstl::vector< rstl::pair< float, int > >& ageOffsets,
                                 const TTextOptions& options, CFont::EAtlasTypes atlas)
: mElements(elements)
, mExtents(extents)
, mSpacing(spacing)
, mResources(resources)
, mColors(colors)
, mOutlineSize(outlineSize)
, mShadowOffset(shadowOffset)
, xa8_(xa8)
, mFadeTime(fadeTime)
, mCharsPerSecond(charsPerSecond)
, mSecondsPerChar(1.0f / charsPerSecond)
, mAgeOffsets(ageOffsets)
, mOptions(options)
, mRubyOffset(0.0f)
, mBounds(CAABox::skInvertedBox)
, mAtlas(atlas) {}

SRenderTextInfo::~SRenderTextInfo() {}

inline SParseTextInfo::SParseTextInfo(const CVector2f& spacing, const CVector3f& offset,
                                      const CColor4f& color)
: mCharSpacing(spacing.GetX())
, mLineSpacing(spacing.GetY())
, mMin(FLT_MAX, FLT_MAX, 0.0f)
, mMax(-FLT_MAX, -FLT_MAX, 0.0f)
, mScale(1.0f)
, mPosition(0.0f, 0.0f)
, mOffset(offset)
, mScaledOffset(offset)
, mRubyEnd(-FLT_MAX)
, mPreviousCharacter(0)
, mColor(color)
, mColorChanged(false)
, mLineStart(true)
, mLine(0)
, mNumCharacters(0)
, mNumQuads(0) {}

TCachedToken< CGraphicsTextureToken > resolve_texture_token(const SResourceData& resources,
                                                            const CObjectId& texture) {
  return resources.mStore->GetObj(CObjectTag(
      __builtin_bswap32(NTextureFormat::k4CC_TextureAsset.GetValue()), texture, resources.mRequester, nullptr));
}

TCachedToken< CFont > resolve_font_token(const SResourceData& resources) {
  return resources.mStore->GetObj(CObjectTag('FONT', resources.mFont, resources.mRequester, nullptr));
}

static inline TCachedToken< CGraphicsTextureToken > ResolveImage(const SResourceData& resources,
                                                                 const CImageElement& element) {
  if (element.GetId() == CObjectId::Invalid()) {
    return resources.mStore->GetObj(element.GetName().c_str());
  }
  return resolve_texture_token(resources, element.GetId());
}

rstl::auto_ptr< CMaterialInstanceData >
create_text_material(const TMaterialFlags& flags, const NMaterialFont::TFeatureFlags& features,
                     int outlineSize, TCachedToken< CGraphicsTextureToken > texture) {
  return rstl::auto_ptr< CMaterialInstanceData >(
      NMaterialFont::build_font_instance(flags, skWhite, outlineSize, texture, features).release());
}

CMeshRenderable create_tagged_renderable(TCachedToken< CGraphicsTextureToken >& texture,
                                         const rstl::auto_ptr< CMaterialInstanceData >& material,
                                         float scale, uint numFrames) {
  float width = scale / float(numFrames);
  float height = scale;
  texture.Lock();
  if (texture.TryToCache()) {
    width = width * float(texture.GetLast()->GetFullTextureWidth());
    height = float(texture.GetLast()->GetFullTextureHeight()) * scale;
  }
  texture.UnlockAndForget();

  CGraphicsStreamBuilder builder;
  builder.StreamPosition(CVector3f(0.0f, 0.0f, 0.0f));
  builder.StreamTexCoord2f(CGraphicsStreamBuilder::kTCS_0, CVector2f(0.0f, 0.0f));
  builder.StreamPosition(CVector3f(0.0f, height, 0.0f));
  builder.StreamTexCoord2f(CGraphicsStreamBuilder::kTCS_0, CVector2f(0.0f, 1.0f));
  builder.StreamPosition(CVector3f(width, 0.0f, 0.0f));
  builder.StreamTexCoord2f(CGraphicsStreamBuilder::kTCS_0, CVector2f(1.0f, 0.0f));
  builder.StreamPosition(CVector3f(width, height, 0.0f));
  builder.StreamTexCoord2f(CGraphicsStreamBuilder::kTCS_0, CVector2f(1.0f, 1.0f));
  builder.StreamIndex(0);
  builder.StreamIndex(1);
  builder.StreamIndex(2);
  builder.StreamIndex(3);
  const CGraphicsStreamBuilder::TVertexBuffer vertexBuffer = builder.BuildVertexBuffer(EBufferType(0));
  const CGraphicsStreamBuilder::TIndexBuffer indexBuffer = builder.BuildIndexBuffer(EBufferType(0));
  return CMeshRenderable(CTransform4f::skIdentity, TDrawFlags(), vertexBuffer, indexBuffer,
                         CAABox(CVector3f(0.0f, 0.0f, 0.0f), CVector3f(width, height, 0.0f)), material,
                         kPrim_TriangleStrip, 0, 4);
}

STaggedImage create_tagged_image(TCachedToken< CGraphicsTextureToken >& texture, SParseTextInfo& info,
                                 CVector3f position, uint numFrames, bool blendMode9, bool fixedHeight) {
  const rstl::auto_ptr< CMaterialInstanceData > material(
      NMaterialSimpleTexture::build_transform_texture_sample_mod_color_instance(
          texture, CVector4f(0.0f, 0.0f, 1.0f, 1.0f), skWhite)
          .release());
  CMeshRenderable renderable = create_tagged_renderable(texture, material, info.mScale, numFrames);
  renderable.State().SetCullMode(kCM_None);
  renderable.State().SetDepthMode(SDepthModeState(kDM_TestAndWrite));
  renderable.State().SetBlendMode(SBlendModeState(blendMode9 ? EBlendMode(9) : kBM_Alpha));

  info.mMin.SetX(CMath::FastMin(info.mMin.GetX(), position.GetX()));
  const CAABox widthBounds = renderable.CRenderable::GetBounds();
  info.mMax.SetX(CMath::FastMax(info.mMax.GetX(),
                                position.GetX() + (widthBounds.GetMaxPoint().GetX() -
                                                   widthBounds.GetMinPoint().GetX())));
  if (!fixedHeight) {
    info.mMin.SetY(CMath::FastMin(info.mMin.GetY(), position.GetY()));
    const CAABox heightBounds = renderable.CRenderable::GetBounds();
    info.mMax.SetY(CMath::FastMax(info.mMax.GetY(),
                                  position.GetY() + (heightBounds.GetMaxPoint().GetY() -
                                                     heightBounds.GetMinPoint().GetY())));
  }

  rstl::vector< CVector4f > frames;
  frames.reserve(numFrames);
  float left = 0.0f;
  for (uint i = 0; i < numFrames; ++i) {
    frames.push_back(CVector4f(left, 0.0f, 1.0f / float(numFrames), 1.0f));
    left += 1.0f / float(numFrames);
  }
  return STaggedImage(material, renderable, position, info.mLine, info.mNumCharacters, frames);
}

void build_tagged_image_tokens(
    const SRenderTextInfo& text,
    rstl::growable_reserved_vector< TCachedToken< CGraphicsTextureToken >, 4 >& textures) {
  for (TTextElementIterator it = text.mElements.begin(); it != text.mElements.end(); ++it) {
    if ((*it)->GetType() != kTET_Image) {
      continue;
    }
    const TCachedToken< CGraphicsTextureToken > texture =
        ResolveImage(text.mResources, static_cast< const CImageElement& >(**it));
    const TCachedToken< CGraphicsTextureToken >* known = textures.data();
    const TCachedToken< CGraphicsTextureToken >* end = known + textures.size();
    while (known != end && !(known->GetObjectTag().GetId() == texture.GetObjectTag().GetId())) {
      ++known;
    }
    if (known == end) {
      textures.reserve_by_double_for_push_back_if_overflowed();
      textures.push_back(texture);
    }
  }
}

bool complete_line(const SParseTextInfo& info, TTextLines* lines) {
  if (info.mMin.GetX() < info.mMax.GetX() && info.mMin.GetY() < info.mMax.GetY()) {
    SLineOfTextInfo& line = (*lines)[info.mLine];
    line.mNumQuads = info.mNumQuads - line.mFirstQuad;
    line.mWidth = info.mMax.GetX() - info.mMin.GetX();
    return true;
  }
  return false;
}

bool add_glyph_to_stream(const CFont::SGlyphInfo& glyph, CGraphicsStreamBuilder& builder,
                         SParseTextInfo& info, const SGlyphColors& colors, bool fixedHeight,
                         const rstl::optional_object< CFont::SGlyphInfo >& outline,
                         const rstl::optional_object< SGlyphColors >& outlineColors) {
  const bool hasOutline = outline.valid();
  if (hasOutline != outlineColors.valid() || glyph.mSize.GetX() == 0.0f || glyph.mSize.GetY() == 0.0f) {
    return false;
  }

  const float left =
      RoundToWhole((glyph.mOffset.GetX() + info.mPosition.GetX()) + info.mOffset.GetX());
  const float top = RoundToWhole((glyph.mOffset.GetY() + info.mPosition.GetY()) + info.mOffset.GetY());
  const float z = info.mOffset.GetZ() + 0.0f;
  const float right = left + RoundToWhole(glyph.mSize.GetX());
  const float bottom = top - RoundToWhole(glyph.mSize.GetY());
  const CVector3f positions[4] = {CVector3f(left, top, z), CVector3f(left, bottom, z),
                                  CVector3f(right, top, z), CVector3f(right, bottom, z)};

  const float width = glyph.mUvMax.GetX() - glyph.mUvMin.GetX();
  const float height = glyph.mUvMax.GetY() - glyph.mUvMin.GetY();
  const float uvLeft = glyph.mUvMin.GetX() + width * 0.0f;
  const float uvRight = glyph.mUvMin.GetX() + width * 1.0f;
  const float uvTop = glyph.mUvMin.GetY() + height * 0.0f;
  const float uvBottom = glyph.mUvMin.GetY() + height * 1.0f;
  const CVector2f texCoords[4] = {CVector2f(uvLeft, uvTop), CVector2f(uvLeft, uvBottom),
                                  CVector2f(uvRight, uvTop), CVector2f(uvRight, uvBottom)};

  CVector2f outlineTexCoords[4] = {CVector2f(0.0f, 0.0f), CVector2f(0.0f, 0.0f), CVector2f(0.0f, 0.0f),
                                   CVector2f(0.0f, 0.0f)};
  if (hasOutline) {
    const float outlineWidth = outline->mUvMax.GetX() - outline->mUvMin.GetX();
    const float outlineHeight = outline->mUvMax.GetY() - outline->mUvMin.GetY();
    const float outlineLeft = outline->mUvMin.GetX() + outlineWidth * 0.0f;
    const float outlineRight = outline->mUvMin.GetX() + outlineWidth * 1.0f;
    const float outlineTop = outline->mUvMin.GetY() + outlineHeight * 0.0f;
    const float outlineBottom = outline->mUvMin.GetY() + outlineHeight * 1.0f;
    outlineTexCoords[0] = CVector2f(outlineLeft, outlineTop);
    outlineTexCoords[1] = CVector2f(outlineLeft, outlineBottom);
    outlineTexCoords[2] = CVector2f(outlineRight, outlineTop);
    outlineTexCoords[3] = CVector2f(outlineRight, outlineBottom);
  }

  for (int i = 0; i < 4; ++i) {
    AccumulateX(info, positions[i].GetX(), positions[i].GetX());
    if (!fixedHeight) {
      AccumulateY(info, positions[i].GetY(), positions[i].GetY());
    }
    builder.StreamPosition(positions[i]);
    builder.StreamColor(CGraphicsStreamBuilder::kCS_0, (i & 1) != 0 ? colors.mBottom : colors.mTop);
    builder.StreamTexCoord2f(CGraphicsStreamBuilder::kTCS_0, texCoords[i]);
    if (hasOutline) {
      builder.StreamColor(CGraphicsStreamBuilder::kCS_1,
                          (i & 1) != 0 ? outlineColors->mBottom : outlineColors->mTop);
      builder.StreamTexCoord2f(CGraphicsStreamBuilder::kTCS_1, outlineTexCoords[i]);
    }
  }

  const uint first = uint(info.mNumQuads) * 4;
  builder.StreamIndex(first);
  builder.StreamIndex(first + 1);
  builder.StreamIndex(first + 2);
  builder.StreamIndex(first + 2);
  builder.StreamIndex(first + 1);
  builder.StreamIndex(first + 3);
  ++info.mNumQuads;
  return true;
}

SGlyphColors calculate_gradient_colors(CFont::SGlyphInfo glyph, CColor4f top, CColor4f bottom,
                                       float ascender, float descender) {
  const float height = ascender - descender;
  const CColor4f topColor = CColor4f::Lerp(
      bottom, top, CMath::Clamp(0.0f, (glyph.mOffset.GetY() - descender) / height, 1.0f));
  const CColor4f bottomColor = CColor4f::Lerp(
      top, bottom,
      CMath::Clamp(0.0f, (glyph.mSize.GetY() + (ascender - glyph.mOffset.GetY())) / height, 1.0f));
  return SGlyphColors(topColor, bottomColor);
}

float calculate_word_width(const SRenderTextInfo& text, const SParseTextInfo& info, const CFont* font,
                           TTextElementIterator it, TTextElementIterator end) {
  ushort previous = info.mPreviousCharacter;
  float width = 0.0f;
  float rest = 0.0f; // of the last letter's way to the next one
  bool first = true;
  for (; it != end; ++it) {
    if ((*it)->GetType() == kTET_NewLine) {
      break;
    }
    width = rest + width;
    if ((*it)->GetType() == kTET_Image) {
      const CImageElement& element = static_cast< const CImageElement& >(**it);
      float imageWidth = font->GetPointSize(text.mAtlas) * info.mScale;
      TCachedToken< CGraphicsTextureToken > texture = ResolveImage(text.mResources, element);
      texture.Lock();
      if (texture.TryToCache()) {
        imageWidth =
            info.mScale * float(texture.GetLast()->GetFullTextureWidth() / uint(element.GetCount()));
      }
      texture.UnlockAndForget();
      width += imageWidth + info.mCharSpacing;
      rest = 0.0f;
    } else if ((*it)->GetType() == kTET_Char) {
      const char16_t character = static_cast< const CCharElement& >(**it).GetChar();
      if (!first && character == u' ') {
        return width;
      }
      const CFont::SGlyphSettings settings(character, text.mOptions.Has(kTO_Bold),
                                           text.mOptions.Has(kTO_Italic), false, HasShadow(text), false);
      CFont::SGlyphInfo base;
      if (font->GetGlyphInfo(settings, base) ||
          font->GetGlyphInfo(font->GetErrorGlyphSettings(text.mAtlas), base)) {
        const CFont::SGlyphInfo glyph(base, info.mScale);
        if (previous != 0) {
          width += font->GetKerning(CFont::SGlyphSettings(previous, text.mOptions.Has(kTO_Bold),
                                                          text.mOptions.Has(kTO_Italic), false,
                                                          HasShadow(text), false),
                                    settings) *
                   info.mScale;
        }
        const float right = glyph.mSize.GetX() + glyph.mOffset.GetX();
        width += right + info.mCharSpacing;
        rest = glyph.mAdvance - right;
      } else {
        rest = 0.0f;
      }
      previous = character;
      first = false;
      if (character != u' ' && !text.mOptions.Has(kTO_WordSeparation)) {
        return width;
      }
    } else {
      rest = 0.0f;
    }
  }
  return width;
}

void remove_char_offset(SParseTextInfo& info, const CFont* font, char16_t character, float offset,
                        bool bold, bool italic, bool shadow) {
  if (shadow) {
    const CFont::SGlyphSettings settings(character, bold, italic, false, false, false);
    CFont::SGlyphInfo base;
    if (!font->GetGlyphInfo(settings, base)) {
      return;
    }
    offset = CFont::SGlyphInfo(base, info.mScale).mOffset.GetX();
  }
  info.mPosition.SetX(info.mPosition.GetX() - offset);
}

void handle_char(const CCharElement& element, SRenderTextInfo& text, SParseTextInfo& info,
                 const CFont* font, CGraphicsStreamBuilder& builder, float ascender, float descender,
                 bool bold, bool italic, bool shadow) {
  char16_t character = element.GetChar();
  const CFont::SGlyphSettings settings(character, bold, italic, false, shadow, false);
  CFont::SGlyphInfo base;
  if (!font->GetGlyphInfo(settings, base)) {
    const bool found = font->GetGlyphInfo(font->GetErrorGlyphSettings(text.mAtlas), base);
    character = font->GetErrorGlyphSettings(text.mAtlas).mCharacter;
    if (!found) {
      return;
    }
  }
  const CFont::SGlyphInfo glyph(base, info.mScale);
  if (info.mLineStart) {
    remove_char_offset(info, font, character, glyph.mOffset.GetX(), bold, italic, shadow);
    info.mLineStart = false;
  } else if (info.mPreviousCharacter != 0) {
    const float kerning = font->GetKerning(
        CFont::SGlyphSettings(info.mPreviousCharacter, bold, italic, false, shadow, false), settings);
    info.mPosition.SetX(info.mPosition.GetX() + kerning * info.mScale);
  }

  rstl::optional_object< CFont::SGlyphInfo > outline;
  rstl::optional_object< SGlyphColors > outlineColors;
  if (HasOutline(text)) {
    const CFont::SGlyphSettings outlineSettings(character, bold, italic, !font->IsDistanceField(), false,
                                                false);
    CFont::SGlyphInfo outlineGlyph;
    if (font->GetGlyphInfo(outlineSettings, outlineGlyph)) {
      outline = outlineGlyph;
      if (text.mOptions.Has(kTO_OutlineGradient) && text.mColors.mOutlineBottom.GetAlpha() > 0.0f) {
        outlineColors = calculate_gradient_colors(outlineGlyph, text.mColors.mOutline,
                                                  text.mColors.mOutlineBottom, ascender, descender);
      } else {
        outlineColors = SGlyphColors(text.mColors.mOutline);
      }
    }
  }

  SGlyphColors colors(info.mColor);
  if (text.mOptions.Has(kTO_Gradient) && text.mColors.mFontBottom.GetAlpha() > 0.0f) {
    colors = calculate_gradient_colors(glyph, info.mColor, text.mColors.mFontBottom, ascender, descender);
  }
  if (add_glyph_to_stream(glyph, builder, info, colors, text.mOptions.Has(kTO_AlignMiddle), outline,
                          outlineColors)) {
    ++info.mNumCharacters;
  }
  info.mPreviousCharacter = character;
  info.mPosition.SetX(info.mPosition.GetX() + (glyph.mAdvance + info.mCharSpacing));
}

void adjust_for_ruby_offset(SRenderTextInfo& text, SParseTextInfo& info, const CFont* font) {
  if (text.mRubyOffset > 0.0f) {
    const float offset =
        (font->GetLineSpacing(text.mAtlas, true) - info.mLineSpacing) * info.mScale;
    if (offset > 0.0f) {
      info.mPosition.SetY(info.mPosition.GetY() - offset);
    }
  }
}

void new_line(SRenderTextInfo& text, SParseTextInfo& info, const CFont* font, uint& page, CVector3f& min,
              CVector3f& max, float halfWidth, float halfHeight, bool hasExtents, float ascender,
              float descender, TTextLines* lines) {
  // Not at the top of a page.
  if (lines != nullptr && hasExtents && info.mLineStart &&
      (info.mLine == 0 || (*lines)[info.mLine - 1].mPage != page)) {
    return;
  }
  info.mLineStart = true;
  info.mPosition.SetX(-halfWidth);
  info.mPosition.SetY(info.mPosition.GetY() -
                      (font->GetLineSpacing(text.mAtlas, false) + info.mLineSpacing) * info.mScale);
  info.mRubyEnd = -FLT_MAX;
  if (info.mPosition.GetY() < -halfHeight && hasExtents) {
    info.mPosition.SetY((halfHeight - ascender) - info.mLineSpacing * info.mScale);
    ++page;
  }
  adjust_for_ruby_offset(text, info, font);
  Accumulate(info, min, max);
  if (lines != nullptr) {
    complete_line(info, lines);
    lines->reserve_by_double_for_push_back_if_overflowed();
    lines->push_back(SLineOfTextInfo(page, info.mNumQuads));
    ++info.mLine;
  }
  info.mMin.SetX(FLT_MAX);
  info.mMax.SetX(-FLT_MAX);
  if (text.mOptions.Has(kTO_AlignMiddle)) {
    const float y = info.mPosition.GetY() + info.mOffset.GetY();
    info.mMin.SetY(y + info.mScale * descender);
    info.mMax.SetY(y + info.mScale * ascender);
  } else {
    info.mMin.SetY(FLT_MAX);
    info.mMax.SetY(-FLT_MAX);
  }
}

void calculate_ruby_vertical_offset(SRenderTextInfo& text, const CFont* font) {
  const bool bold = text.mOptions.Has(kTO_Bold);
  const bool italic = text.mOptions.Has(kTO_Italic);
  const bool outline = HasOutline(text);
  text.mRubyOffset = 0.0f;
  float scale = 1.0f;
  for (TTextElementIterator it = text.mElements.begin(); it != text.mElements.end(); ++it) {
    const ETextElementType type = (*it)->GetType();
    if (type == kTET_FontSize) {
      scale = static_cast< const CFontSizeElement& >(**it).GetScale();
    } else if (type == kTET_Ruby) {
      const rstl::u16string& letters = static_cast< const CRubyElement& >(**it).GetBase();
      const ulong count = letters.length();
      for (ulong i = 0; i < count; ++i) {
        const CFont::SGlyphSettings settings(letters[i], bold, italic,
                                             outline && !font->IsDistanceField(), false, false);
        CFont::SGlyphInfo base;
        if (font->GetGlyphInfo(settings, base) ||
            font->GetGlyphInfo(font->GetErrorGlyphSettings(text.mAtlas), base)) {
          text.mRubyOffset =
              CMath::FastMax(text.mRubyOffset, CFont::SGlyphInfo(base, scale).mOffset.GetY());
        }
      }
    }
  }
  if (text.mRubyOffset > 0.0f) {
    text.mRubyOffset = font->GetPointSpacing(text.mAtlas, true) + text.mRubyOffset;
  }
}

void handle_ruby_text(const CRubyElement& element, SRenderTextInfo& text, SParseTextInfo& info,
                      const CFont* font, CGraphicsStreamBuilder& builder, uint& page, CVector3f& min,
                      CVector3f& max, bool bold, bool italic, bool shadow, TTextLines* lines) {
  const bool hasOutline = HasOutline(text);
  const float rubyOffset = text.mRubyOffset;

  float rubyWidth = 0.0f;
  const ulong rubyCount = element.GetRuby().length();
  for (ulong i = 0; i < rubyCount; ++i) {
    const CFont::SGlyphSettings settings(element.GetRuby()[i], bold, italic,
                                         hasOutline && !font->IsDistanceField(), false, true);
    CFont::SGlyphInfo base;
    if (font->GetGlyphInfo(settings, base) ||
        font->GetGlyphInfo(font->GetErrorGlyphSettings(text.mAtlas), base)) {
      rubyWidth += CFont::SGlyphInfo(base, info.mScale).mAdvance;
    }
  }

  float baseWidth = 0.0f;
  float rest = 0.0f;
  ushort previous = info.mPreviousCharacter;
  const ulong baseCount = element.GetBase().length();
  for (ulong i = 0; i < baseCount; ++i) {
    baseWidth = rest + baseWidth;
    const CFont::SGlyphSettings settings(element.GetBase()[i], bold, italic,
                                         hasOutline && !font->IsDistanceField(), false, false);
    CFont::SGlyphInfo base;
    if (font->GetGlyphInfo(settings, base) ||
        font->GetGlyphInfo(font->GetErrorGlyphSettings(text.mAtlas), base)) {
      const CFont::SGlyphInfo glyph(base, info.mScale);
      if (previous != 0) {
        baseWidth += font->GetKerning(CFont::SGlyphSettings(previous, bold, italic,
                                                            hasOutline && !font->IsDistanceField(),
                                                            HasShadow(text), false),
                                      settings) *
                     info.mScale;
      }
      const float right = glyph.mSize.GetX() + glyph.mOffset.GetX();
      baseWidth += right + info.mCharSpacing;
      rest = glyph.mAdvance - right;
    } else {
      rest = 0.0f;
    }
    previous = element.GetBase()[i];
  }

  if (HasExtents(text) && text.mOptions.Has(kTO_Wrap)) {
    const float halfWidth = text.mExtents.GetX() * 0.5f;
    if (baseWidth + info.mPosition.GetX() > halfWidth) {
      const float ascender = font->GetAscenderHeight(text.mAtlas, bold, italic, false);
      const float descender = font->GetDescenderHeight(text.mAtlas, bold, italic, false);
      new_line(text, info, font, page, min, max, halfWidth, text.mExtents.GetY() * 0.5f, true, ascender,
               descender, lines);
    }
  }

  // The small letters are spread over the others, or centered when there are more of them.
  float extra = baseWidth - rubyWidth;
  float gap = 0.0f;
  if (rubyWidth < baseWidth) {
    extra = extra / float(element.GetRuby().length());
    gap = extra;
  }
  const CVector2f position = info.mPosition;
  info.mPosition.SetX(extra * 0.5f + position.GetX());
  info.mPosition.SetY(rubyOffset + info.mPosition.GetY());
  if (info.mPosition.GetX() < info.mRubyEnd) {
    info.mPosition.SetX(info.mRubyEnd);
  }

  bool lineStart = info.mLineStart;
  const ulong count = element.GetRuby().length();
  for (ulong i = 0; i < count; ++i) {
    char16_t character = element.GetRuby()[i];
    const CFont::SGlyphSettings settings(character, bold, italic, false, shadow, true);
    CFont::SGlyphInfo base;
    if (!font->GetGlyphInfo(settings, base)) {
      const bool found = font->GetGlyphInfo(font->GetErrorGlyphSettings(text.mAtlas), base);
      const char16_t error = font->GetErrorGlyphSettings(text.mAtlas).mCharacter;
      if (!found) {
        continue;
      }
      character = error;
    }
    const CFont::SGlyphInfo glyph(base, info.mScale);
    if (lineStart) {
      remove_char_offset(info, font, element.GetRuby()[i], glyph.mOffset.GetX(), bold, italic, shadow);
    }

    rstl::optional_object< CFont::SGlyphInfo > outline;
    rstl::optional_object< SGlyphColors > outlineColors;
    if (hasOutline) {
      const CFont::SGlyphSettings outlineSettings(character, bold, italic, !font->IsDistanceField(),
                                                  false, true);
      CFont::SGlyphInfo outlineGlyph;
      if (font->GetGlyphInfo(outlineSettings, outlineGlyph)) {
        outline = outlineGlyph;
        outlineColors = SGlyphColors(text.mColors.mOutline);
      }
    }
    if (add_glyph_to_stream(glyph, builder, info, SGlyphColors(info.mColor),
                            text.mOptions.Has(kTO_AlignMiddle), outline, outlineColors)) {
      ++info.mNumCharacters;
    }
    lineStart = false;
    info.mPosition.SetX(info.mPosition.GetX() + (gap + glyph.mAdvance));
  }
  info.mRubyEnd = info.mPosition.GetX() - gap;
  info.mPosition = position;
}

void handle_image(const CImageElement& element, SRenderTextInfo& text, SParseTextInfo& info,
                  const CFont* font, bool bold, bool italic, bool shadow) {
  float width = font->GetPointSize(text.mAtlas) * info.mScale;
  float height = width;
  TCachedToken< CGraphicsTextureToken > texture = ResolveImage(text.mResources, element);
  texture.Lock();
  if (texture.TryToCache()) {
    width = info.mScale * float(texture.GetLast()->GetFullTextureWidth() / uint(element.GetCount()));
    height = info.mScale * float(texture.GetLast()->GetFullTextureHeight());
  }
  texture.UnlockAndForget();

  if (!shadow) {
    if (italic) {
      const float space = RoundToWhole(width * 0.1f);
      width = width - space;
      info.mPosition.SetX(space + info.mPosition.GetX());
    }
    const float bottom =
        info.mPosition.GetY() + font->GetDescenderHeight(text.mAtlas, bold, italic, false);
    const float top = info.mPosition.GetY() + font->GetAscenderHeight(text.mAtlas, bold, italic, false);
    const float y = (bottom + (top - bottom) * 0.5f) - height * 0.5f;
    const STaggedImage image = create_tagged_image(
        texture, info, CVector3f(info.mPosition.GetX(), y, 0.0f), uint(element.GetCount()),
        text.mOptions.Has(kTO_BlendMode9), text.mOptions.Has(kTO_AlignMiddle));
    text.mImages.reserve_by_double_for_push_back_if_overflowed();
    text.mImages.push_back(image);
    ++info.mNumCharacters;
  }
  info.mLineStart = false;
  info.mPosition.SetX(info.mPosition.GetX() + (width + info.mCharSpacing));
}

void build_text_stream(SRenderTextInfo& text, const CFont* font, CGraphicsStreamBuilder& builder,
                       CVector3f& min, CVector3f& max, TTextLines* lines) {
  const bool hasExtents = HasExtents(text);
  const bool wrap = hasExtents && text.mOptions.Has(kTO_Wrap);
  const bool shadow = HasShadow(text);
  const CVector3f& shadowOffset = shadow ? text.mShadowOffset : CVector3f::skZeroVector;
  const CVector3f offset(shadowOffset.GetX(), shadowOffset.GetY(),
                         shadowOffset.GetZ() - (shadow ? 0.01f : 0.0f));
  SParseTextInfo info(text.mSpacing, offset, shadow ? text.mColors.mShadow : text.mColors.mFont);

  const bool bold = text.mOptions.Has(kTO_Bold);
  const bool italic = text.mOptions.Has(kTO_Italic);
  const float ascender = font->GetAscenderHeight(text.mAtlas, bold, italic, false);
  const float descender = font->GetDescenderHeight(text.mAtlas, bold, italic, false);
  const float halfWidth = text.mExtents.GetX() * 0.5f;
  const float halfHeight = text.mExtents.GetY() * 0.5f;
  if (hasExtents) {
    info.mPosition = CVector2f(info.mCharSpacing - halfWidth, (halfHeight - ascender) - info.mLineSpacing);
  }
  adjust_for_ruby_offset(text, info, font);
  if (text.mOptions.Has(kTO_AlignMiddle)) {
    info.mMin.SetY((info.mOffset.GetY() + info.mPosition.GetY()) + descender);
    info.mMax.SetY((info.mOffset.GetY() + info.mPosition.GetY()) + ascender);
  }
  if (lines != nullptr) {
    lines->reserve_by_double_for_push_back_if_overflowed();
    lines->push_back(SLineOfTextInfo(0, 0));
  }

  uint page = 0;
  for (TTextElementIterator it = text.mElements.begin(), end = text.mElements.end(); it != end; ++it) {
    const rstl::ncrc_ptr< ITextElement > element = *it;
    switch (element->GetType()) {
    case kTET_Char: {
      const CCharElement& character = static_cast< const CCharElement& >(*element);
      if (wrap && (character.GetChar() == u' ' || !text.mOptions.Has(kTO_WordSeparation))) {
        if (calculate_word_width(text, info, font, it, end) + info.mPosition.GetX() > halfWidth) {
          new_line(text, info, font, page, min, max, halfWidth, halfHeight, hasExtents, ascender,
                   descender, lines);
          if (text.mOptions.Has(kTO_WordSeparation)) {
            break;
          }
        }
      }
      handle_char(character, text, info, font, builder, ascender, descender, bold, italic, shadow);
      break;
    }
    case kTET_NewLine:
      new_line(text, info, font, page, min, max, halfWidth, halfHeight, hasExtents, ascender, descender,
               lines);
      break;
    case kTET_Ruby:
      handle_ruby_text(static_cast< const CRubyElement& >(*element), text, info, font, builder, page, min,
                       max, bold, italic, shadow, lines);
      break;
    case kTET_FontSize:
      info.mScale = static_cast< const CFontSizeElement& >(*element).GetScale();
      info.mScaledOffset = info.mScale * info.mOffset;
      break;
    case kTET_FontColor:
      if (!shadow) {
        if (info.mColorChanged) {
          info.mColor = text.mColors.mFont;
          info.mColorChanged = false;
        } else {
          info.mColor = static_cast< const CFontColorElement& >(*element).GetColor();
          // Red and violet are hard to see for some.
          if (text.mOptions.Has(kTO_ColorAssist1) || text.mOptions.Has(kTO_ColorAssist2)) {
            if (IsSameColor(CColor4i::FromColor4f(info.mColor), CColor4i(uchar(0xff), 0x0a, 0x0a, 0xff))) {
              info.mColor = skYellow;
            }
          } else if (text.mOptions.Has(kTO_ColorAssist3)) {
            if (IsSameColor(CColor4i::FromColor4f(info.mColor), CColor4i(uchar(0x8a), 0x2b, 0xe2, 0xff))) {
              static const CColor4f blue = CColor4f::FromBytes(0, 0x44, 0xbb, 0xff);
              info.mColor = blue;
            }
          }
          info.mColorChanged = true;
        }
      }
      break;
    case kTET_Image:
      handle_image(static_cast< const CImageElement& >(*element), text, info, font, bold, italic, shadow);
      break;
    case kTET_CharSpacing: {
      const CSpacingElement& spacing = static_cast< const CSpacingElement& >(*element);
      info.mCharSpacing = spacing.IsBegin() ? spacing.GetSpacing() : text.mSpacing.GetX();
      break;
    }
    case kTET_LineSpacing: {
      const CSpacingElement& spacing = static_cast< const CSpacingElement& >(*element);
      info.mLineSpacing = spacing.IsBegin() ? spacing.GetSpacing() : text.mSpacing.GetY();
      break;
    }
    }
  }

  Accumulate(info, min, max);
  if (lines != nullptr && !complete_line(info, lines) && lines->size() > 1) {
    lines->pop_back();
  }
}

static inline void AddPage(STextMesh& mesh, const STextMesh::SPage& page) {
  rstl::reserve_by_doubling(mesh.mPages, ulong(long(mesh.mPages.size()) + 1), 1);
  mesh.mPages.push_back(page);
}

static inline void MoveImages(SRenderTextInfo& text, const CVector3f& offset) {
  for (STaggedImage* image = text.mImages.data(), *end = image + text.mImages.size(); image != end; ++image) {
    image->mPosition += offset;
  }
}

static inline void MoveImagesOfLine(SRenderTextInfo& text, int line, const CVector3f& offset) {
  for (STaggedImage* image = text.mImages.data(), *end = image + text.mImages.size(); image != end; ++image) {
    if (image->mLine == line) {
      image->mPosition += offset;
    }
  }
}

bool create_text_meshes(SRenderTextInfo& text, TCachedToken< CFont > font) {
  if (!font.TryToCache()) {
    return false;
  }
  const bool shadow = HasShadow(text);
  CVector3f min(FLT_MAX, FLT_MAX, 0.0f);
  CVector3f max(-FLT_MAX, -FLT_MAX, 0.0f);
  CVector3f shadowMin(FLT_MAX, FLT_MAX, 0.0f);
  CVector3f shadowMax(-FLT_MAX, -FLT_MAX, 0.0f);
  TTextLines shadowLines;
  TTextLines lines;
  text.mImages.clear();
  calculate_ruby_vertical_offset(text, font.GetLast());

  CGraphicsStreamBuilder textBuilder;
  CGraphicsStreamBuilder shadowBuilder;
  if (shadow) {
    build_text_stream(text, font.GetLast(), shadowBuilder, shadowMin, shadowMax, &shadowLines);
  }
  text.mOptions.Set(kTO_Shadow, false);
  build_text_stream(text, font.GetLast(), textBuilder, min, max, &lines);
  text.mOptions.Set(kTO_Shadow, shadow);

  const bool hasExtents = HasExtents(text);
  float moveX = 0.0f;
  float moveY = 0.0f;
  if (text.mOptions.Has(kTO_AlignCenter) || text.mOptions.Has(kTO_AlignRight)) {
    const float part = text.mOptions.Has(kTO_AlignCenter) ? 0.5f : 1.0f;
    const float left = min.GetX();
    moveX = hasExtents ? part * (text.mExtents.GetX() - (max.GetX() - left)) : (max.GetX() - left) * -part;
    CVector3f offset(0.0f, 0.0f, 0.0f);
    const int count = lines.size();
    for (int i = 0; i < count; ++i) {
      offset.SetX(hasExtents ? part * (text.mExtents.GetX() - lines[i].mWidth)
                             : lines[i].mWidth * -part - left);
      if (shadow) {
        shadowBuilder.OffsetVerts(offset, shadowLines[i].mFirstQuad * 4, shadowLines[i].mNumQuads * 4);
      }
      textBuilder.OffsetVerts(offset, lines[i].mFirstQuad * 4, lines[i].mNumQuads * 4);
      MoveImagesOfLine(text, i, offset);
    }
  }
  if (text.mOptions.Has(kTO_AlignMiddle) || text.mOptions.Has(kTO_AlignBottom) ||
      (!hasExtents && text.mOptions.Has(kTO_AlignTop))) {
    float part = 0.0f;
    if (text.mOptions.Has(kTO_AlignBottom)) {
      part = 1.0f;
    }
    if (text.mOptions.Has(kTO_AlignMiddle)) {
      part = 0.5f;
    }
    moveY = hasExtents ? (text.mExtents.GetY() - (max.GetY() - min.GetY())) * -part
                       : part * (max.GetY() - min.GetY()) - max.GetY();
    const CVector3f offset(0.0f, moveY, 0.0f);
    if (shadow) {
      shadowBuilder.OffsetAllVerts(offset);
    }
    textBuilder.OffsetAllVerts(offset);
    MoveImages(text, offset);
  }

  const CVector3f move(moveX, moveY, 0.0f);
  min.SetX(CMath::FastMin(min.GetX(), shadowMin.GetX()));
  min.SetY(CMath::FastMin(min.GetY(), shadowMin.GetY()));
  min += move;
  max.SetX(CMath::FastMax(max.GetX(), shadowMax.GetX()));
  max.SetY(CMath::FastMax(max.GetY(), shadowMax.GetY()));
  max += move;

  const bool noDepthTest = text.mOptions.Has(kTO_NoDepthTest);
  EBlendMode blendMode = kBM_Alpha;
  if (text.mOptions.Has(kTO_BlendMode9)) {
    blendMode = EBlendMode(9);
  }
  if (text.mOptions.Has(kTO_Additive)) {
    blendMode = kBM_Additive;
  }
  if (shadow) {
    STextMesh& mesh = text.mShadowMesh;
    mesh.mVertexBuffer = shadowBuilder.BuildVertexBuffer(EBufferType(0));
    if (mesh.mVertexBuffer.get() != nullptr) {
      mesh.mIndexBuffer = shadowBuilder.BuildIndexBuffer(EBufferType(0));
      mesh.mBounds = CAABox(min, max);
      mesh.mState.SetCullMode(kCM_None);
      mesh.mState.SetDepthMode(SDepthModeState(noDepthTest ? kDM_Always : kDM_Test));
      mesh.mState.SetBlendMode(SBlendModeState(blendMode));
    }
  }
  uint numIndices = 0;
  {
    STextMesh& mesh = text.mTextMesh;
    mesh.mVertexBuffer = textBuilder.BuildVertexBuffer(EBufferType(0));
    if (mesh.mVertexBuffer.get() != nullptr) {
      mesh.mIndexBuffer = textBuilder.BuildIndexBuffer(EBufferType(0));
      mesh.mBounds = CAABox(min, max);
      mesh.mState.SetCullMode(kCM_None);
      // Only one of the two leaves its depth behind.
      mesh.mState.SetDepthMode(SDepthModeState(noDepthTest ? (shadow ? kDM_Write : kDM_Always)
                                                           : (shadow ? kDM_TestAndWrite : kDM_Test)));
      mesh.mState.SetBlendMode(SBlendModeState(blendMode));
      numIndices = mesh.mIndexBuffer->GetIndexCount();
    }
  }
  text.mTextMesh.mPages.clear();
  text.mShadowMesh.mPages.clear();

  if (hasExtents) {
    STextMesh::SPage page = {0, 0, 0, 0};
    int image = 0;
    for (int i = 0; i < lines.size(); ++i) {
      page.mNumIndices += uint(lines[i].mNumQuads) * 6;
      page.mNumCharacters += lines[i].mNumQuads;
      const uint number = uint(text.mTextMesh.mPages.size());
      if (i != lines.size() - 1 && number >= lines[i + 1].mPage) {
        continue;
      }
      while (image < text.mImages.size() && text.mImages[image].mLine <= i) {
        text.mImages[image].mPage = number;
        ++image;
        ++page.mNumCharacters;
      }
      if (shadow) {
        AddPage(text.mShadowMesh, page);
      }
      AddPage(text.mTextMesh, page);
      page.mFirstCharacter += page.mNumCharacters;
      page.mFirstIndex += page.mNumIndices;
      page.mNumCharacters = 0;
      page.mNumIndices = 0;
    }
  } else {
    const int numCharacters = text.mImages.size() + int(numIndices / 6);
    if (shadow) {
      const STextMesh::SPage page = {0, numCharacters, 0, text.mShadowMesh.mIndexBuffer->GetIndexCount()};
      AddPage(text.mShadowMesh, page);
    }
    const STextMesh::SPage page = {0, numCharacters, 0, numIndices};
    AddPage(text.mTextMesh, page);
    for (STaggedImage* image = text.mImages.data(), *end = image + text.mImages.size(); image != end;
         ++image) {
      image->mPage = 0;
    }
  }
  return true;
}

} // namespace NRenderText
