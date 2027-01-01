#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CGraphicsIndexBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsState.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Graphics/CMeshRenderable.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/NMaterialFont.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "Kyoto/Text/CFont.hpp"
#include "Kyoto/Text/NMessageTableManager.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/pair.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGraphicsStreamBuilder;
class CGraphicsTextureToken;
class IObjectStore;

// Makes meshes of a text: two triangles for each letter, with the letters' place in the font's texture.
namespace NRenderText {

// The names are guesses.
enum ETextOptions {
  kTO_Bold = 0,
  kTO_Italic,
  kTO_AlignLeft,
  kTO_AlignCenter,
  kTO_AlignRight,
  kTO_AlignTop = 6,
  kTO_AlignMiddle,
  kTO_AlignBottom,
  kTO_Gradient,
  kTO_Outline,
  kTO_Outline11, // known by what it gives the material only
  kTO_OutlineGradient,
  kTO_Shadow,
  kTO_NoDepthTest,
  kTO_Additive,
  kTO_BlendMode9,
  kTO_PixelPerfect,
  kTO_SnapToPixels,
  kTO_FaceCamera,
  kTO_Wrap,
  kTO_WordSeparation,
  kTO_RenderDuringRebuild,
  kTO_TypeWrite,
  kTO_ColorAssist1,
  kTO_ColorAssist2,
  kTO_ColorAssist3,
  kTO_Last
};
typedef rstl::enum_bit_field< ETextOptions, uint, kTO_Last > TTextOptions;

struct SFontColors {
  inline SFontColors(const CColor4f& font, const CColor4f& outline)
  : mFont(font)
  , mOutline(outline)
  , mFontBottom(1.0f, 1.0f, 1.0f, 1.0f)
  , mOutlineBottom(1.0f, 1.0f, 1.0f, 1.0f)
  , mShadow(0.0f, 0.0f, 0.0f, 1.0f) {}

  CColor4f mFont;
  CColor4f mOutline;
  // What the two turn into further down, with the gradient options.
  CColor4f mFontBottom;
  CColor4f mOutlineBottom;
  CColor4f mShadow;
};
CHECK_SIZEOF(SFontColors, 0x50);

// Where the font and the pictures come from.
struct SResourceData {
  IObjectStore* mStore;
  CObjectId mFont;
  CObjectId mRequester;
};
CHECK_SIZEOF(SResourceData, 0x28);

struct STextMesh {
  // The part of the mesh one page shows. The characters are those of the whole page, pictures included.
  struct SPage {
    int mFirstCharacter;
    int mNumCharacters;
    uint mFirstIndex;
    uint mNumIndices;
  };

  inline STextMesh() : mBounds(CAABox::skInvertedBox) {}

  CAABox mBounds;
  rstl::ncrc_ptr< CGraphicsVertexBufferToken > mVertexBuffer; // null when there are no letters
  rstl::ncrc_ptr< CGraphicsIndexBufferToken > mIndexBuffer;
  rstl::vector< SPage > mPages;
  rstl::auto_ptr< CMaterialInstanceData > mMaterial;
  CGraphicsState mState;
};
CHECK_SIZEOF(STextMesh, 0x170);

// A picture between the letters, which can have several frames next to each other.
struct STaggedImage {
  inline STaggedImage(const rstl::auto_ptr< CMaterialInstanceData >& material,
                      const CMeshRenderable& renderable, const CVector3f& position, int line,
                      int character, const rstl::vector< CVector4f >& frames)
  : mMaterial(material)
  , mRenderable(renderable)
  , mPosition(position)
  , mLine(line)
  , mCharacter(character)
  , mPage(0)
  , mFrame(0)
  , mFrames(frames) {}

  rstl::auto_ptr< CMaterialInstanceData > mMaterial;
  CMeshRenderable mRenderable;
  CVector3f mPosition;
  int mLine;
  int mCharacter; // how many come before it
  uint mPage;
  uint mFrame; // a guess: only set to 0 here
  rstl::vector< CVector4f > mFrames; // where each is in the texture
};
CHECK_SIZEOF(STaggedImage, 0x1f0);

struct SLineOfTextInfo {
  inline SLineOfTextInfo(uint page, int firstQuad)
  : mPage(page), mFirstQuad(firstQuad), mNumQuads(0), mWidth(0.0f) {}

  uint mPage;
  int mFirstQuad;
  int mNumQuads;
  float mWidth;
};
CHECK_SIZEOF(SLineOfTextInfo, 0x10);
typedef rstl::growable_reserved_vector< SLineOfTextInfo, 16 > TTextLines;

struct SGlyphColors {
  inline explicit SGlyphColors(const CColor4f& color) : mTop(color), mBottom(color) {}
  inline SGlyphColors(const CColor4f& top, const CColor4f& bottom) : mTop(top), mBottom(bottom) {}

  CColor4f mTop;
  CColor4f mBottom;
};
CHECK_SIZEOF(SGlyphColors, 0x20);

// How far a text has been laid out. Fields that nothing here tells more about have guessed names.
struct SParseTextInfo {
  SParseTextInfo(const CVector2f& spacing, const CVector3f& offset, const CColor4f& color);

  float mCharSpacing;
  float mLineSpacing;
  CVector3f mMin; // of the line so far
  CVector3f mMax;
  float mScale;
  CVector2f mPosition;
  CVector3f mOffset;
  CVector3f mScaledOffset;
  float mRubyEnd; // where the last small letters ended, the next ones start after them
  ushort mPreviousCharacter;
  CColor4f mColor;
  bool mColorChanged;
  bool mLineStart;
  int mLine;
  int mNumCharacters;
  int mNumQuads;
};
CHECK_SIZEOF(SParseTextInfo, 0x6c);

struct SRenderTextInfo {
  SRenderTextInfo(const rstl::vector< rstl::ncrc_ptr< NMessageTableManager::ITextElement > >& elements,
                  const CVector2f& extents, const CVector2f& spacing, const SResourceData& resources,
                  const SFontColors& colors, int outlineSize, const CVector3f& shadowOffset, float xa8,
                  float fadeTime, float charsPerSecond,
                  const rstl::vector< rstl::pair< float, int > >& ageOffsets,
                  const TTextOptions& options, CFont::EAtlasTypes atlas);
  ~SRenderTextInfo();

  rstl::vector< rstl::ncrc_ptr< NMessageTableManager::ITextElement > > mElements;
  CVector2f mExtents; // without limits when they are 0
  CVector2f mSpacing; // between letters and lines
  SResourceData mResources;
  SFontColors mColors;
  int mOutlineSize;
  CVector3f mShadowOffset;
  float xa8_;
  float mFadeTime;
  float mCharsPerSecond;
  float mSecondsPerChar;
  rstl::vector< rstl::pair< float, int > > mAgeOffsets;
  TTextOptions mOptions;
  rstl::ncrc_ptr< CGraphicsTextureToken > xd0_; // what it points to is a guess: nothing here sets it
  float mRubyOffset; // how far the small letters are above the others
  STextMesh mTextMesh;
  STextMesh mShadowMesh;
  rstl::growable_reserved_vector< STaggedImage, 4 > mImages;
  CAABox mBounds;
  CFont::EAtlasTypes mAtlas;
};
CHECK_SIZEOF(SRenderTextInfo, 0xbd0);

typedef rstl::vector< rstl::ncrc_ptr< NMessageTableManager::ITextElement > >::const_iterator
    TTextElementIterator;

TCachedToken< CGraphicsTextureToken > resolve_texture_token(const SResourceData& resources,
                                                            const CObjectId& texture);
TCachedToken< CFont > resolve_font_token(const SResourceData& resources);
rstl::auto_ptr< CMaterialInstanceData >
create_text_material(const TMaterialFlags& flags, const NMaterialFont::TFeatureFlags& features,
                     int outlineSize, TCachedToken< CGraphicsTextureToken > texture);

// Its height is scale times the texture's, or scale itself while the texture isn't loaded.
CMeshRenderable create_tagged_renderable(TCachedToken< CGraphicsTextureToken >& texture,
                                         const rstl::auto_ptr< CMaterialInstanceData >& material,
                                         float scale, uint numFrames);
// Its height doesn't count for the line's with the last one.
STaggedImage create_tagged_image(TCachedToken< CGraphicsTextureToken >& texture, SParseTextInfo& info,
                                 CVector3f position, uint numFrames, bool blendMode9, bool fixedHeight);
// The textures of all pictures in the text, each once.
void build_tagged_image_tokens(
    const SRenderTextInfo& text,
    rstl::growable_reserved_vector< TCachedToken< CGraphicsTextureToken >, 4 >& textures);

// False when there is nothing in the line.
bool complete_line(const SParseTextInfo& info, TTextLines* lines);
// False when the letter has no size, or an outline without a color or the other way around.
bool add_glyph_to_stream(const CFont::SGlyphInfo& glyph, CGraphicsStreamBuilder& builder,
                         SParseTextInfo& info, const SGlyphColors& colors, bool fixedHeight,
                         const rstl::optional_object< CFont::SGlyphInfo >& outline,
                         const rstl::optional_object< SGlyphColors >& outlineColors);
SGlyphColors calculate_gradient_colors(CFont::SGlyphInfo glyph, CColor4f top, CColor4f bottom,
                                       float ascender, float descender);
// Up to the next space, or only the next letter when lines can break anywhere.
float calculate_word_width(const SRenderTextInfo& text, const SParseTextInfo& info, const CFont* font,
                           TTextElementIterator it, TTextElementIterator end);
// Puts the first letter of a line right at its start.
void remove_char_offset(SParseTextInfo& info, const CFont* font, char16_t character, float offset,
                        bool bold, bool italic, bool shadow);
void handle_char(const NMessageTableManager::CCharElement& element, SRenderTextInfo& text,
                 SParseTextInfo& info, const CFont* font, CGraphicsStreamBuilder& builder,
                 float ascender, float descender, bool bold, bool italic, bool shadow);
void adjust_for_ruby_offset(SRenderTextInfo& text, SParseTextInfo& info, const CFont* font);
void new_line(SRenderTextInfo& text, SParseTextInfo& info, const CFont* font, uint& page, CVector3f& min,
              CVector3f& max, float halfWidth, float halfHeight, bool hasExtents, float ascender,
              float descender, TTextLines* lines);
void calculate_ruby_vertical_offset(SRenderTextInfo& text, const CFont* font);
void handle_ruby_text(const NMessageTableManager::CRubyElement& element, SRenderTextInfo& text,
                      SParseTextInfo& info, const CFont* font, CGraphicsStreamBuilder& builder,
                      uint& page, CVector3f& min, CVector3f& max, bool bold, bool italic, bool shadow,
                      TTextLines* lines);
void handle_image(const NMessageTableManager::CImageElement& element, SRenderTextInfo& text,
                  SParseTextInfo& info, const CFont* font, bool bold, bool italic, bool shadow);
void build_text_stream(SRenderTextInfo& text, const CFont* font, CGraphicsStreamBuilder& builder,
                       CVector3f& min, CVector3f& max, TTextLines* lines);
// False while the font isn't loaded.
bool create_text_meshes(SRenderTextInfo& text, TCachedToken< CFont > font);

} // namespace NRenderText
