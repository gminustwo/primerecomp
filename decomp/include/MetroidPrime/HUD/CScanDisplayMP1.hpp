#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "MetroidPrime/CStreamedGeometrySceneNodeMPTProxy.hpp"
#include "Kyoto/Text/CStringTableMPT.hpp"
#include "MetroidPrime/Factories/CScannableObjectInfoMP1.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CAuiImagePane;
class CColor4f;
class CGameRenderCommandState;
class CGuiFrame;
class CGuiTextPane;
class CGuiWidget;
class CStateManager;

// The pictures and the text of what is scanned.
class CScanDisplayMP1 {
public:
  enum EScanState {
    kSS_Inactive,
    kSS_Downloading,
    kSS_DownloadComplete,
    kSS_ViewingScan,
    kSS_Done,
    kSS_5,
  };

  // A light that looks for the place of a picture.
  class CDataDot {
  public:
    enum EDotState {
      kDS_Hidden,
      kDS_Seek,
      kDS_Hold,
      kDS_RevealPane,
      kDS_Done,
    };

    CDataDot();

    void Draw(CGameRenderCommandState& state, CStreamedGeometrySceneNodeMPTProxy& proxy,
              const CToken& texture, const SBlendModeState& blend, const SDepthModeState& depth,
              const CColor4f& color, float radius) const;
    void StartTransitionTo(const CVector2f& target, float duration);
    void Update(float dt);
    void SetDestPosition(const CVector2f& dest);

    inline void SetDesiredAlpha(float alpha) { mDesiredAlpha = alpha; }
    inline void SetAlpha(float alpha) { mAlpha = alpha; }
    inline void SetDotState(EDotState state) { mState = state; }
    inline EDotState GetDotState() const { return mState; }
    inline const CVector2f& GetCurrPosition() const { return mCurPos; }
    inline float GetTransitionFactor() const {
      return mTransitionDuration > 0.0f ? mRemainingTime / mTransitionDuration : 0.0f;
    }

  private:
    EDotState mState;
    CVector2f mStartPos;
    CVector2f mCurPos;
    CVector2f mDestPos;
    float mTransitionDuration;
    float mRemainingTime;
    float mAlpha;
    float mDesiredAlpha;
  };

  struct SBucketPane {
    inline SBucketPane() : mAlpha(0.0f), mImagePane(nullptr) {}

    float mAlpha;
    CAuiImagePane* mImagePane;
  };

  CScanDisplayMP1(const CStateManager& mgr, CGuiFrame& frame);
  ~CScanDisplayMP1();

  void StartScan(TUniqueId id, const CScannableObjectInfoMP1& info, CGuiTextPane* message,
                 CGuiTextPane* scrollMessage, CGuiWidget* textGroup, CGuiWidget* xMark,
                 CGuiWidget* button, CGuiWidget* dash, float scanTime);
  void StopScan();
  void Update(float dt, float scanningTime);
  void ProcessControllerInput(const CStateManager& mgr);
  void Draw(CGameRenderCommandState& state) const;

  float GetDownloadStartTime(int bucket) const;
  float GetDownloadFraction(int bucket, float time) const;
  float GetTotalDownloadTime() const;
  CScannableObjectInfoMP1::EPanelType GetPanelType(int bucket) const;

  inline TUniqueId GetScanTarget() const { return mObject; }
  inline EScanState GetScanState() const { return mState; }
  inline float GetBodyAlpha() const { return mBodyAlpha; }

private:
  friend struct CScanDisplayMP1Layout;

  rstl::optional_object< CToken > mDataDotTexture;
  rstl::single_ptr< CStreamedGeometrySceneNodeMPTProxy, NSceneNodeProxy::graveyard_traits > mProxy;
  EScanState mState;
  TUniqueId mObject;
  rstl::optional_object< CScannableObjectInfoMP1 > mScannableInfo;
  CGuiFrame& mFrame;
  CGuiWidget* mTextGroup;
  CGuiTextPane* mMessage;
  CGuiTextPane* mScrollMessage;
  CGuiWidget* mXMark;
  CGuiWidget* mButton;
  CGuiWidget* mDash;
  rstl::reserved_vector< CDataDot, 4 > mDataDots;
  rstl::reserved_vector< SBucketPane, 4 > mPaneStates;
  rstl::optional_object< CStringTableMPT > mScanString;
  float mXAlpha;
  float mBodyAlpha;
  int mPageCounter;
  float mButtonPulse;
  bool mScanComplete;
};
CHECK_SIZEOF(CScanDisplayMP1::CDataDot, 0x2c);
CHECK_SIZEOF(CScanDisplayMP1, 0x258);

struct CScanDisplayMP1Layout {
  CHECK_OFFSETOF(CScanDisplayMP1, mFrame, 0xf0);
  CHECK_OFFSETOF(CScanDisplayMP1, mDataDots, 0x128);
  CHECK_OFFSETOF(CScanDisplayMP1, mPaneStates, 0x1e0);
  CHECK_OFFSETOF(CScanDisplayMP1, mScanString, 0x228);
};
