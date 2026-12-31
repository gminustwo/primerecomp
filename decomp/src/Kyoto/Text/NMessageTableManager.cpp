#include "Kyoto/Text/NMessageTableManager.hpp"

namespace NMessageTableManager {

// The marks: group and kind.
enum ETextTag {
  kTT_Ruby = 0,
  kTT_FontSize = 2,
  kTT_FontColor = 3,
  kTT_Image = 0x10000,
  kTT_NamedImage = 0x10001,
  kTT_CharSpacing = 0x10002,
  kTT_LineSpacing = 0x10003,
};

static const char16_t skTagBegin = 0xe;
static const char16_t skTagEnd = 0xf;

CCharElement::CCharElement(char16_t c) : mChar(c) {}

CRubyElement::CRubyElement(const rstl::u16string& ruby, const rstl::u16string& base)
: mRuby(ruby), mBase(base) {}

CFontSizeElement::CFontSizeElement(float scale) : mScale(scale) {}

CFontColorElement::CFontColorElement(CColor4f color) : mColor(color) {}

CImageElement::CImageElement(CObjectId id, int count) : mId(id), mCount(count) {}

CImageElement::CImageElement(const rstl::string& name, int count)
: mId(CObjectId::Invalid()), mName(name), mCount(count) {}

CSpacingElement::CSpacingElement(ETextElementType type, float spacing, bool begin)
: mType(type), mSpacing(spacing), mBegin(begin) {}

uint read_text_tag_header(TTextIterator& it, const TTextIterator& end, bool begin,
                          char16_t& size) {
  ++it;
  const char16_t group = *it;
  ++it;
  const char16_t kind = *it;
  size = 0;
  if (begin) {
    ++it;
    size = *it / 2;
  }
  return group << 16 | kind;
}

void add_text_tag_element(TTextIterator& it, const TTextIterator& end,
                          const rstl::ncrc_ptr< rstl::vector< CObjectId > >& images,
                          rstl::vector< rstl::ncrc_ptr< ITextElement > >& elements) {
  const bool begin = *it == skTagBegin;
  char16_t size;
  const uint tag = read_text_tag_header(it, end, begin, size);
  switch (tag) {
  case kTT_Ruby: {
    ++it;
    const char16_t baseLength = *it / 2;
    ++it;
    const char16_t rubyLength = *it / 2;
    ++it;
    rstl::u16string ruby;
    ruby.reserve(rubyLength);
    for (char16_t i = 0; i < rubyLength && it != end; ++i) {
      ruby += *it;
      ++it;
    }
    // The letters it is for come after the mark, as letters like all others.
    rstl::u16string base;
    base.reserve(baseLength);
    TTextIterator baseIt = it;
    for (char16_t i = 0; i < baseLength && baseIt != end; ++i) {
      base += *baseIt;
      ++baseIt;
    }
    elements.push_back(rstl::make_ncrc_ptr< CRubyElement >(ruby, base));
    --it;
    break;
  }
  case kTT_FontSize: {
    ++it;
    const float percent = *it;
    elements.push_back(rstl::make_ncrc_ptr< CFontSizeElement >(percent / 100.0f));
    break;
  }
  case kTT_FontColor: {
    ++it;
    const char16_t redGreen = *it;
    ++it;
    const char16_t blueAlpha = *it;
    elements.push_back(rstl::make_ncrc_ptr< CFontColorElement >(
        CColor4f((redGreen & 0xff) / 255.0f, (redGreen >> 8) / 255.0f, (blueAlpha & 0xff) / 255.0f,
                 (blueAlpha >> 8) / 255.0f)));
    break;
  }
  case kTT_Image: {
    ++it;
    CObjectId id = CObjectId::Invalid();
    if (images) {
      const int index = *it & 0xff;
      if (index < images->size()) {
        id = (*images)[index];
      }
    }
    elements.push_back(rstl::make_ncrc_ptr< CImageElement >(id, 1));
    break;
  }
  case kTT_NamedImage: {
    ++it;
    const char16_t length = *it / 2;
    rstl::string name;
    name.reserve(length);
    for (int i = 0; i < length; ++i) {
      ++it;
      name += char(*it);
    }
    name += '\0';
    ++it;
    const int count = *it;
    elements.push_back(rstl::make_ncrc_ptr< CImageElement >(name, count));
    break;
  }
  case kTT_CharSpacing:
  case kTT_LineSpacing: {
    float spacing = 0.0f;
    if (begin) {
      ++it;
      spacing = *it;
    }
    elements.push_back(rstl::make_ncrc_ptr< CSpacingElement >(
        tag == kTT_CharSpacing ? kTET_CharSpacing : kTET_LineSpacing, spacing, begin));
    break;
  }
  }
}

CTextElementInfo::CTextElementInfo() : mNumCharacters(0) {}

CTextElementInfo::CTextElementInfo(const rstl::u16string& text,
                                   const rstl::ncrc_ptr< rstl::vector< CObjectId > >& images)
: mNumCharacters(0) {
  TTextIterator it = text.begin();
  const TTextIterator end = text.end();
  mElements.reserve(text.size());
  TTextIterator previous = end;
  for (; it != end; ++it) {
    const char16_t c = *it;
    if (c == skTagBegin || c == skTagEnd) {
      add_text_tag_element(it, end, images, mElements);
    } else if (c == '\r' || c == '\n') {
      if (c == '\n' && previous != end && *previous == '\r') {
        continue;
      }
      mElements.push_back(rstl::make_ncrc_ptr< CNewLineElement >());
      previous = it;
    } else {
      mElements.push_back(rstl::make_ncrc_ptr< CCharElement >(*it));
      previous = it;
    }
  }
  for (const rstl::ncrc_ptr< ITextElement > element : mElements) {
    if (element->GetType() == kTET_Char || element->GetType() == kTET_Image) {
      ++mNumCharacters;
    }
  }
}

} // namespace NMessageTableManager
