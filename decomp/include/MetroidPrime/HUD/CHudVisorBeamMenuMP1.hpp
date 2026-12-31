#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CGuiFrame;
class CGuiModel;
class CGuiTextPane;
class CGuiWidget;

// The four visors or beams to pick from, with the picked one's name.
class CHudVisorBeamMenuMP1 {
public:
  enum EVisorBeamMenu { kVBM_Visor, kVBM_Beam };

  CHudVisorBeamMenuMP1(CGuiFrame& frame, EVisorBeamMenu type, const rstl::reserved_vector< bool, 4 >& enables);
  ~CHudVisorBeamMenuMP1();

  void Update(float dt, bool init);
  void ReinitializeStrings();
  void SetSelection(int selection, int pending, float interp);
  void SetPlayerHas(const rstl::reserved_vector< bool, 4 >& enables);
  void SetAlpha(float alpha, float decorAlpha);
  void SetIsVisibleDebug(bool visible);
  void SetIsVisibleGame(bool visible);
  inline void SetShowsDecor(bool shows) { mShowsDecor = shows; }

private:
  friend struct SHudVisorBeamMenuCheck;
  struct SMenuItem {
    inline SMenuItem() : mModelLoz(nullptr), mModelIcon(nullptr), mPositioner(0.0f), mOpacity(0.0f) {}

    CGuiModel* mModelLoz;
    CGuiModel* mModelIcon;
    float mPositioner;
    float mOpacity;
  };
  enum EAnimPhase { kAP_None, kAP_Steady, kAP_SelectFlash, kAP_Animate };

  void CalculateBaseWidgetXForm();
  void UpdateMenuWidgetTransform(int idx, CGuiWidget& widget, float t, bool switched);

  inline bool GetIsVisible() const { return mVisibleDebug && mVisibleGame; }

  CGuiFrame& mBaseHud;
  EVisorBeamMenu mShownType; // the other one when the player has the two switched
  EVisorBeamMenu mType;
  int mSelectedItem;
  int mPendingSelection;
  float mInterp;
  float mDecorAlpha;
  bool mVisibleDebug : 1;
  bool mVisibleGame : 1;
  bool mDirty : 1;
  bool mShowsDecor : 1;
  bool mClassicControls : 1;
  CGuiWidget* mBaseWidgetMenu;
  CGuiWidget* mBaseWidgetMenuIcons;
  CGuiWidget* mBaseWidgetMenuTitle;
  CGuiTextPane* mTextPaneMenu;
  CGuiModel* mModelGhost;
  CGuiWidget* mBaseWidgetMenuDecor;
  CGuiWidget* mModelDecor2;
  rstl::reserved_vector< SMenuItem, 4 > mMenuItems;
  EAnimPhase mAnimPhase;
  float xcc_;
  float xd0_;
  float mTextFader;
  float mAnimDur;
  float mDecorFader;
  float mDecorFadeTime;
  CTransform4f mBaseXf; // where the ghost is
};
CHECK_SIZEOF(CHudVisorBeamMenuMP1, 0x118);
struct SHudVisorBeamMenuCheck {
  CHECK_OFFSETOF(CHudVisorBeamMenuMP1, mBaseWidgetMenu, 0x28);
  CHECK_OFFSETOF(CHudVisorBeamMenuMP1, mMenuItems, 0x60);
  CHECK_OFFSETOF(CHudVisorBeamMenuMP1, mAnimPhase, 0xc8);
  CHECK_OFFSETOF(CHudVisorBeamMenuMP1, mBaseXf, 0xe4);
};
