#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "Kyoto/Graphics/CRenderSceneNodeProxy.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Text/CFont.hpp"
#include "Kyoto/Text/NMessageTableManager.hpp"
#include "Kyoto/Text/NRenderText.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/pair.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class IObjectStore;

// What a text in a scene is made from.
class CTextSceneNodeCreateData {
public:
  CTextSceneNodeCreateData(const CRenderSceneNodeCreateData& data, IObjectStore& store,
                           const NMessageTableManager::CTextElementInfo& text, float x28,
                           const CVector2f& extents, const CVector2f& spacing, const CObjectId& font,
                           const CObjectId& requester, const CFont::EAtlasTypes& atlas,
                           const NRenderText::SFontColors& colors, int outlineSize,
                           const CVector3f& shadowOffset, float fadeTime, float charsPerSecond,
                           const rstl::vector< rstl::pair< float, int > >& ageOffsets,
                           const NRenderText::TTextOptions& options);

private:
  friend class CTextSceneNode;
  friend class CTextSceneNodeProxy;

  CRenderSceneNodeCreateData mData;
  NMessageTableManager::CTextElementInfo mText;
  float x28_;
  CVector2f mExtents;
  CVector2f mSpacing;
  NRenderText::SResourceData mResources;
  CFont::EAtlasTypes mAtlas;
  NRenderText::SFontColors mColors;
  int mOutlineSize;
  CVector3f mShadowOffset;
  float mFadeTime;
  float mCharsPerSecond;
  rstl::vector< rstl::pair< float, int > > mAgeOffsets;
  NRenderText::TTextOptions mOptions;
};
CHECK_SIZEOF(CTextSceneNodeCreateData, 0xf0);

// What the game's side leaves for the node. The names of the fields are guesses.
class CTextSceneNodeData : public CRenderSceneNodeData {
public:
  // What is new. The node leaves the last three for the proxy.
  enum EChange {
    kC_Text,
    kC_Options,
    kC_Color,
    kC_Age,
    kC_AgeOffsets,
    kC_PageNo,
    kC_TypeWrite,
    kC_NumPages,
    kC_NumCharacters,
    kC_Bounds,
    kC_Count
  };
  typedef rstl::enum_bit_field< EChange, ushort, kC_Count > TChanges;

  CTextSceneNodeData();
  ~CTextSceneNodeData() override;

  TChanges mChanges;
  NMessageTableManager::CTextElementInfo mText;
  NRenderText::TTextOptions mOptions;
  CColor4f mDiffuseColor;
  float mAge;
  rstl::vector< rstl::pair< float, int > > mAgeOffsets;
  uint mPageNo;
  bool x8c_;
  float mFadeTime;
  float mCharsPerSecond;
  int mNumPages;
  int mNumCharacters; // of the page
  CAABox mBounds;
};
CHECK_SIZEOF(CTextSceneNodeData, 0xb8);
CHECK_OFFSETOF(CTextSceneNodeData, mPageNo, 0x88);

// A text in a scene. The names of the fields are guesses.
class CTextSceneNodeProxy : public CRenderSceneNodeProxy {
public:
  CTextSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                      const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                      const rstl::ncrc_ptr< CTextSceneNodeData >& data, const CTransform4f& xf, bool active,
                      const CTextSceneNodeCreateData& createData);
  ~CTextSceneNodeProxy() override;
  void PushTransferData() override;

  static CTextSceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                    const CTextSceneNodeCreateData& createData, const CTransform4f& xf,
                                    bool active);
  void SetTextElementInfo(const NMessageTableManager::CTextElementInfo& text);
  void SetTextOptions(const NRenderText::TTextOptions& options);
  void SetDiffuseColor(const CColor4f& color);
  void SetAge(float age);
  void SetAgeOffsets(const rstl::vector< rstl::pair< float, int > >& offsets);
  void SetPageNo(uint page);
  // Nothing when one of the two is 0.
  void SetTypeWriteOptions(bool typeWrite, float fadeTime, float charsPerSecond);
  bool GetBoundsIfChanged(CAABox& bounds);

  inline int GetNumPages() const { return mNumPages; }
  inline int GetNumCharacters() const { return mNumCharacters; }

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

private:
  CTextSceneNodeData::TChanges mChanges;
  NMessageTableManager::CTextElementInfo mText;
  NRenderText::TTextOptions mOptions;
  CColor4f mDiffuseColor;
  float mAge;
  rstl::vector< rstl::pair< float, int > > mAgeOffsets;
  uint xe0_;
  uint mPageNo;
  float mFadeTime;
  float mCharsPerSecond;
  int mNumPages;
  int mNumCharacters; // of the page
  CAABox mBounds;
};
CHECK_SIZEOF(CTextSceneNodeProxy, 0x110);
