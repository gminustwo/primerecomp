#pragma once

#include "GuiSys/CGuiTextProperties.hpp"
#include "GuiSys/CTextSceneNodeProxyMPT.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Text/NRenderText.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/pair.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CObjectId;
class CSceneProxy;
class IFactory;
class IObjectStore;

enum EColorAssistMode : int; // 1 to 3 are the kinds of color blindness

// A text and what it is drawn with.
class CGuiTextSupport {
public:
  enum EForceRefresh { kFR_No, kFR_Yes }; // the names are guesses

  CGuiTextSupport(CInputStream& in);
  CGuiTextSupport(const CGuiTextProperties& properties);
  ~CGuiTextSupport();

  bool GetIsTextSupportFinishedLoading() const;
  bool HaveValidTextSceneNode() const;
  bool TextSceneNodeReady() const;
  void ReleaseSceneNodeProxies();
  void CheckAndRebuildTextSceneNode(IObjectStore& store, const IFactory& factory,
                                    const CObjectId& id,
                                    const rstl::ncrc_ptr< CSceneProxy >& scene,
                                    const rstl::ncrc_ptr< rstl::vector< CObjectId > >& images);
  void Update(float dt);

  void SetText(const rstl::u16string& text, const char* id, bool xf0, EForceRefresh force);
  void SetTextByStringId(const char* id, bool xf0, EForceRefresh force);
  void AddText(const rstl::u16string& text);
  void ClearBuffer();

  void SetFontName(rstl::string name);
  void SetIsWrap(bool wrap);
  void SetIsAdjustLineToImageHeight(bool adjust);
  void SetShouldRenderDuringRebuild(bool render);
  void SetIsLeftToRight(bool leftToRight);
  void SetJustification(NGuiUtils::EJustificationH justification);
  void SetVerticalJustification(NGuiUtils::EJustificationV justification);
  void SetTextScale(float scale);
  void SetFontColor(const CColor4f& color);
  void SetOutlineColor(const CColor4f& color);
  void SetGeometryColor(const CColor4f& color);
  void SetTypeWriteEffectOptions(bool typeWrite, float fadeTime, float charsPerSecond);
  void SetScrollPageIndex(int page);

  void HUDRender(CGuiRenderCommandState& state, const CTransform4f& xf, const CColor4f& color,
                 const SDepthModeState& depth, const SBlendModeState& blend) const;
  void HUDRenderOrtho(CGuiRenderCommandState& state, const CAABox& box, const CTransform4f& xf,
                      const CColor4f& color, const SDepthModeState& depth,
                      const SBlendModeState& blend) const;

  float GetCurrentAnimationOverAge() const;
  float GetTotalAnimationTime() const;
  float GetNumCharactersPrinted() const;
  float GetTotalNumCharacters() const;
  const CAABox& GetTextBounds() const;
  int GetNumScrollPages() const;
  inline int GetScrollPageIndex() const { return mPage; }

  inline float GetTextScale() const { return mProperties.mScale; }
  inline int GetExtentX() const { return mProperties.mExtents.GetX(); }
  inline int GetExtentY() const { return mProperties.mExtents.GetY(); }
  inline void SetExtentX(int extent) {
    mProperties.mExtents.SetX(extent);
    ClearBuffer();
  }
  inline void SetExtentY(int extent) {
    mProperties.mExtents.SetY(extent);
    ClearBuffer();
  }
  inline void SetX6cX(int x) { mProperties.x6c_.SetX(x); }
  inline void SetNoDepthTest(bool noDepthTest) { mNoDepthTest = noDepthTest; }
  inline void SetColorAssistMode(EColorAssistMode mode) { mColorAssist = mode; }
  inline float GetCurTime() const { return mAge; }
  inline void SetCurTime(float age) { mAge = age; }
  inline const rstl::u16string& GetText() const { return mText; }
  inline rstl::string GetFontName() const { return mProperties.mFont; }

private:
  void BuildTextOptions(NRenderText::TTextOptions& options) const;
  void UpdateTextOptions();

  CGuiTextProperties mProperties;
  rstl::u16string mText;
  float mAnimationAge;
  bool mAdjustLineToImageHeight;
  float mAge;
  rstl::vector< rstl::pair< float, int > > mAgeOffsets; // when it was added to, after how many
  bool mTypeWrite;
  float mFadeTime;
  float mCharsPerSecond;
  rstl::ncrc_ptr< CTextSceneNodeProxyMPT > mSceneNodeProxy;
  bool mTextChanged;
  mutable CAABox mBounds;
  int mPage;
  bool xf0_;
  bool mNoDepthTest;
  EColorAssistMode mColorAssist;
};
CHECK_SIZEOF(CGuiTextSupport, 0xf8);
