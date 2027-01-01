#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "rstl/iterator.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// Texts in pieces: letters, breaks, pictures and the marks between them. The marks are those of
// Nintendo's message files: 0xe, a group, a kind, the size of what follows, and what follows; 0xf
// ends a mark.
namespace NMessageTableManager {

typedef rstl::const_linear_iterator< char16_t, rstl::u16string, rstl::rmemory_allocator >
    TTextIterator;

// The names are guesses, from the elements.
enum ETextElementType {
  kTET_Char,
  kTET_NewLine,
  kTET_Ruby,
  kTET_FontSize,
  kTET_FontColor,
  kTET_Image,
  kTET_CharSpacing,
  kTET_LineSpacing,
};

class ITextElement {
public:
  virtual ~ITextElement() {}
  virtual ETextElementType GetType() const = 0;
};

class CCharElement : public ITextElement {
public:
  explicit CCharElement(char16_t c);
  ~CCharElement() override {}
  ETextElementType GetType() const override { return kTET_Char; }

  inline char16_t GetChar() const { return mChar; }

private:
  char16_t mChar;
};
CHECK_SIZEOF(CCharElement, 0x10);

class CNewLineElement : public ITextElement {
public:
  ~CNewLineElement() override {}
  ETextElementType GetType() const override { return kTET_NewLine; }
};

// Small letters over others: how to read them.
class CRubyElement : public ITextElement {
public:
  CRubyElement(const rstl::u16string& ruby, const rstl::u16string& base);
  ~CRubyElement() override {}
  ETextElementType GetType() const override { return kTET_Ruby; }

  inline const rstl::u16string& GetRuby() const { return mRuby; }
  inline const rstl::u16string& GetBase() const { return mBase; }

private:
  rstl::u16string mRuby;
  rstl::u16string mBase;
};
CHECK_SIZEOF(CRubyElement, 0x38);

class CFontSizeElement : public ITextElement {
public:
  explicit CFontSizeElement(float scale);
  ~CFontSizeElement() override {}
  ETextElementType GetType() const override { return kTET_FontSize; }

  inline float GetScale() const { return mScale; }

private:
  float mScale;
};
CHECK_SIZEOF(CFontSizeElement, 0x10);

class CFontColorElement : public ITextElement {
public:
  explicit CFontColorElement(CColor4f color);
  ~CFontColorElement() override {}
  ETextElementType GetType() const override { return kTET_FontColor; }

  inline const CColor4f& GetColor() const { return mColor; }

private:
  CColor4f mColor;
};
CHECK_SIZEOF(CFontColorElement, 0x18);

// A picture, by its id or by its name (a button of the pad, for one).
class CImageElement : public ITextElement {
public:
  CImageElement(CObjectId id, int count);
  CImageElement(const rstl::string& name, int count);
  ~CImageElement() override {}
  ETextElementType GetType() const override { return kTET_Image; }

  inline const CObjectId& GetId() const { return mId; }
  inline const rstl::string& GetName() const { return mName; }
  inline int GetCount() const { return mCount; }

private:
  CObjectId mId;
  rstl::string mName;
  int mCount;
};
CHECK_SIZEOF(CImageElement, 0x38);

// More or less room between letters or lines, until the mark that ends it.
class CSpacingElement : public ITextElement {
public:
  CSpacingElement(ETextElementType type, float spacing, bool begin);
  ~CSpacingElement() override {}
  ETextElementType GetType() const override { return mType; }

  inline float GetSpacing() const { return mSpacing; }
  inline bool IsBegin() const { return mBegin; }

private:
  ETextElementType mType;
  float mSpacing;
  bool mBegin;
};
CHECK_SIZEOF(CSpacingElement, 0x18);

class CTextElementInfo {
public:
  CTextElementInfo();
  // With the pictures the text has by number.
  CTextElementInfo(const rstl::u16string& text,
                   const rstl::ncrc_ptr< rstl::vector< CObjectId > >& images);
  virtual ~CTextElementInfo() {}

  inline const rstl::vector< rstl::ncrc_ptr< ITextElement > >& GetElements() const {
    return mElements;
  }
  inline uint GetNumCharacters() const { return mNumCharacters; }

private:
  rstl::vector< rstl::ncrc_ptr< ITextElement > > mElements;
  uint mNumCharacters;
};
CHECK_SIZEOF(CTextElementInfo, 0x20);

// The mark at an iterator: its group and kind in one. begin tells a mark with a size after it from
// one that ends another; size is in characters.
uint read_text_tag_header(TTextIterator& it, const TTextIterator& end, bool begin, char16_t& size);
// Leaves the iterator at the last character of the mark.
void add_text_tag_element(TTextIterator& it, const TTextIterator& end,
                          const rstl::ncrc_ptr< rstl::vector< CObjectId > >& images,
                          rstl::vector< rstl::ncrc_ptr< ITextElement > >& elements);

} // namespace NMessageTableManager
