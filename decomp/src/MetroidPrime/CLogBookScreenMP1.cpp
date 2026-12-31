#include "MetroidPrime/CLogBookScreenMP1.hpp"

#include "GuiSys/CAuiImagePane.hpp"
#include "GuiSys/CGuiCamera.hpp"
#include "GuiSys/CGuiFrame.hpp"
#include "GuiSys/CGuiModel.hpp"
#include "GuiSys/CGuiTableGroup.hpp"
#include "GuiSys/CGuiTextPane.hpp"
#include "GuiSys/CGuiTextSupport.hpp"
#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/NCompileTimeCRC32.hpp"
#include "MetroidPrime/CChozoArtifactsMP1.hpp"
#include "MetroidPrime/CGuiRenderCommandState.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CUniverseInfoMP1.hpp"
#include "MetroidPrime/NControlMapper.hpp"
#include "MetroidPrime/NMP1AudioSounds.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/NUIRelayGOC.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiMP1.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/string.hpp"

#define TEXT_ID(name) "[500EC6A0]_" name

namespace {

// At which place of the log book each scan of a category is, as the game has them.
const uchar skSpacePirateOrder[] = {15, 14, 9,  7, 24, 22, 1,  20, 11, 18, 5,  4, 25,
                                    19, 12, 6,  21, 23, 17, 3, 13, 2,  10, 8,  16};
const uchar skChozoLoreOrder[] = {15, 11, 7, 8, 4, 1, 2, 9, 14, 3, 5, 6, 10, 16, 12, 17};
const uchar skCreaturesOrder[] = {
    54, 28, 2,  22, 37, 36, 66, 7,  51, 31, 30, 55, 1,  42, 8,  17, 48, 25, 10, 5,  40, 20, 52, 58, 4,
    41, 57, 45, 29, 15, 12, 67, 38, 46, 0,  50, 19, 48, 65, 26, 14, 64, 23, 71, 59, 53, 43, 6,  9,  44,
    21, 62, 18, 61, 73, 39, 68, 60, 70, 33, 27, 69, 16, 63, 32, 13, 72, 47, 11, 35, 3,  34, 24, 56};
const uchar skGameplayOrder[] = {7, 15, 8, 11, 3, 1, 0, 5, 17, 9, 12, 6, 13, 18, 2, 10, 19, 16, 14, 4};
const uchar skArtifactsOrder[] = {7, 5, 10, 0, 3, 2, 4, 1, 11, 8, 6, 9};

struct SCategoryOrder {
  int mCount;
  const uchar* mOrder;
};

const SCategoryOrder skCategoryOrders[] = {
    {int(sizeof(skSpacePirateOrder)), skSpacePirateOrder},
    {int(sizeof(skChozoLoreOrder)), skChozoLoreOrder},
    {int(sizeof(skCreaturesOrder)), skCreaturesOrder},
    {int(sizeof(skGameplayOrder)), skGameplayOrder},
    {int(sizeof(skArtifactsOrder)), skArtifactsOrder},
};

struct CScanEntryLess {
  inline bool operator()(const CLogBookScreenMP1::SScanEntry& a,
                         const CLogBookScreenMP1::SScanEntry& b) const {
    const SCategoryOrder& order = skCategoryOrders[a.mCategory];
    return a.mIndex <= order.mCount && b.mIndex <= order.mCount &&
           order.mOrder[a.mIndex] < order.mOrder[b.mIndex];
  }
};

const char* const skCategoryNames[] = {
    TEXT_ID("SpacePirate"), TEXT_ID("ChozoLore"), TEXT_ID("Creatures"),
    TEXT_ID("Gameplay"),    TEXT_ID("Artifacts"),
};

const int skViewRows = 6;

inline void play_sound(const CObjectId& id) {
  NMP1AudioUtils::CSfxManager::SfxStart(id, 127, 64, true, 127, false, 0);
}

inline bool is_pressed(const CStateManager& mgr, const CFinalInput& input,
                       NControlCommands::ECommand command) {
  return mgr.GetCommandFrame().GetDigitalPressedInput(
      NControlCommands::GetDataEnumValueForCommand(command), input, CCommandFrame::kFM_Filtered);
}

inline CToken get_scan(const CObjectId& scan) {
  return gpResourceStore->GetObj(CObjectTag('LSCN', scan, CObjectId::Invalid(), nullptr));
}

// Loads the texts of an article whose scan is there.
[[gnu::always_inline]] inline void load_texts(CLogBookScreenMP1::TArticle& article) {
  const CStringTableMPT table(article.first.GetLast()->GetStringTableId());
  rstl::optional_object< CStringTableMPT > texts(table);
  if (texts.valid()) {
    article.second.assign(static_cast< CStringTableMPT&& >(*texts));
  } else {
    article.second.clear();
  }
}

} // namespace

int CLogBookScreenMP1::GetTotalNumLogBookSlideShowEntries() { return 135; }

CLogBookScreenMP1::CLogBookScreenMP1(const CPauseScreenManagerMP1* manager,
                                     const CStateManager& mgr, CGuiFrame& frame)
: CPauseScreenMP1(manager, mgr, frame)
, mScanCompletes(kNumCategories, TScanCategory())
, mViewScans(kNumCategories, rstl::vector< TArticle >())
, mViewInterp(0.f)
, mArtifacts(NEW CChozoArtifactsMP1())
, mArticlesLoaded(false)
, mInTextScroll(false)
, mExitTextScroll(false) {
  InitializeScanIdVectors();
}

void CLogBookScreenMP1::InitializeScanIdVectors() {
  for (int i = 0; i < kNumCategories; ++i) {
    mScanCompletes[i].reserve(gpUniverseInfo->GetScanCounts()[i + 1]);
  }

  const CUniverseInfoMP1::TScanInfos& scans = gpUniverseInfo->GetScanInfos();
  const CPlayerStateMP1& playerState = *GameLogicMP1(mStateManager).GetPlayerState();
  for (const CUniverseInfoMP1::TScanInfo& scan : scans) {
    if (scan.second == CScannableObjectInfoMP1::kDT_None) {
      continue;
    }
    const int category = scan.second - 1;
    const bool downloaded = IsAssetDownloaded(scan.second, scan.first, playerState);
    SScanEntry entry;
    entry.mScan = scan.first;
    entry.mCategory = uchar(category);
    entry.mIndex = uchar(mScanCompletes[category].size());
    entry.mDownloaded = downloaded;
    mScanCompletes[category].push_back(entry);
  }

  for (TScanCategory& category : mScanCompletes) {
    rstl::sort(category.begin(), category.end(), CScanEntryLess());
  }

  for (int i = 0; i < mScanCompletes.size(); ++i) {
    const int count = rstl::min_val(mScanCompletes[i].size(), 5);
    [[clang::always_inline]] mViewScans[i].reserve(count);
    for (int j = 0; j < count; ++j) {
      mViewScans[i].push_back(TArticle(
          TArticle::SMoved(),
          TCachedToken< CScannableObjectInfoMP1 >(get_scan(mScanCompletes[i][j].mScan)),
          rstl::optional_object< CStringTableMPT >()));
      mViewScans[i][j].first.Lock();
    }
  }
}

CLogBookScreenMP1::~CLogBookScreenMP1() {
  mArtifacts->FinishArtifactTransition(const_cast< CStateManager& >(mStateManager));
  RightMenuScrollResetSoResetChozoIcons();
}

void CLogBookScreenMP1::BeginTransitionOut() { mTransitionState = kTS_Changing; }

bool CLogBookScreenMP1::IsStateTransitioning() const { return mTransitionState == kTS_Changing; }

void CLogBookScreenMP1::Touch() {
  mArtifacts->Touch(mStateManager.SceneManager()->GetMasterScene());
}

void CLogBookScreenMP1::Update(CRandom16& random, float dt, CArchitectureQueue& queue) {
  CPauseScreenMP1::Update(random, dt, queue);
  if (__builtin_fabsf(mLightingChangeCooldown) < 1e-05f) {
    mArtifacts->Update(const_cast< CStateManager& >(mStateManager), dt);
  }
  UpdateTokens();

  if (mFocusMenu == kFM_TextScroll) {
    if (mInTextScroll) {
      mViewInterp = CMath::NeonMin(dt * 4.f + mViewInterp, 1.f);
    } else {
      mViewInterp = CMath::NeonMax(mViewInterp - dt * 4.f, 0.f);
    }
    const CColor4f textColor(1.f, 1.f, 1.f, mViewInterp);
    mBaseWidgetLeftGauges->SetColor(textColor);
    mBaseWidgetRightGauges->SetColor(textColor);
    const CColor4f menuColor(1.f, 1.f, 1.f, 1.f - mViewInterp);
    mTableGroupLeftLog->SetColor(menuColor);
    mTableGroupRightLog->SetColor(menuColor);
    mModelTextAlpha->SetColor(menuColor);
    mTextPanePercent->SetColor(menuColor);
    mTextPaneBody->SetColor(textColor);
    for (int i = 0; i < mImagePanes.size(); ++i) {
      mImagePanes[i]->SetDeResFactor(1.f - mViewInterp);
    }
    if (mViewInterp == 0.f && mTransitionState == kTS_In) {
      SetFocusMenu(kFM_RightMenu);
    }
  }
  if (mTransitionState == kTS_Changing && mViewInterp == 0.f) {
    mTransitionState = kTS_Out;
  }
}

void CLogBookScreenMP1::UpdateTokens() {
  mArticlesLoaded = true;
  for (rstl::vector< TArticle >& category : mViewScans) {
    for (TArticle& article : category) {
      if (article.first.TryToCache()) {
        if (!article.second.valid()) {
          load_texts(article);
        }
      } else {
        mArticlesLoaded = false;
      }
    }
  }

  if (mCurViewScans.empty()) {
    return;
  }

  int remaining = skViewRows;
  for (TArticle& article : mCurViewScans) {
    if (article.first.GetLast() == nullptr && !article.first.HasLoaded()) {
      if (article.first.IsLocked()) {
        --remaining;
      }
    } else {
      article.first.Lock();
      article.first.TryToCache();
      if (article.second.valid()) {
        continue;
      }
      load_texts(article);
      --remaining;
    }
    if (remaining == 0) {
      break;
    }
  }

  if (!mCurViewScans.empty()) {
    int index = mFirstViewRightSelection;
    while (remaining > 0) {
      if (!mCurViewScans[index].first.IsLocked()) {
        mCurViewScans[index].first.Lock();
        --remaining;
      }
      index = GetNextScanTokenIndexToCheck(index);
      if (index == -1) {
        break;
      }
    }
  }

  for (int i = 0; i < mCurViewScans.size(); ++i) {
    if (mCurViewScans[i].first.TryToCache() && mCurViewScans[i].second.valid()) {
      FillRightMenuStrings();
      UpdateMessageTextPanes();
    }
  }
}

void CLogBookScreenMP1::ProcessControllerInput(const CFinalInput& input) {
  mInTextScroll = false;
  if (mTransitionState == kTS_Out) {
    return;
  }

  if (mFocusMenu == kFM_TextScroll) {
    const int oldPage = mTextPaneBody->GetTextSupport().GetScrollPageIndex();
    const int pageCount = mTextPaneBody->TextSupport().GetNumScrollPages();
    const bool lastPage = oldPage == pageCount - 1;
    const bool up = is_pressed(mStateManager, input, NControlCommands::ECommand(0x6c));
    const bool down = is_pressed(mStateManager, input, NControlCommands::ECommand(0x6d));
    const bool accept = is_pressed(mStateManager, input, NControlCommands::kC_MenuAccept);
    const bool cancel = is_pressed(mStateManager, input, NControlCommands::kC_MenuCancel);
    if (pageCount != -1) {
      int newPage = oldPage;
      if (up) {
        newPage = rstl::max_val(oldPage - 1, 0);
      } else if (down || (accept && !lastPage)) {
        newPage = rstl::min_val(oldPage + 1, pageCount - 1);
      }
      mTextPaneBody->TextSupport().SetScrollPageIndex(newPage);
      if (oldPage != newPage) {
        play_sound(NMP1AudioSounds::SFXui_x_invscrol_00_oneshot);
      }
      mPulseTextArrowTop = newPage > 0;
      mPulseTextArrowBottom = !lastPage;
    } else {
      mPulseTextArrowTop = false;
      mPulseTextArrowBottom = false;
    }
    if (!mExitTextScroll) {
      mExitTextScroll = cancel || (accept && lastPage);
    }
    mInTextScroll = gpTweakGui->GetLatchArticleText() ? !mExitTextScroll : accept;
  } else {
    mPulseTextArrowTop = false;
    mPulseTextArrowBottom = false;
  }

  if (mTransitionState == kTS_Changing) {
    mInTextScroll = false;
  }
  CPauseScreenMP1::ProcessControllerInput(input);
}

void CLogBookScreenMP1::PreRender() {
  CPauseScreenMP1::PreRender();
  mArtifacts->PreRender();
}

void CLogBookScreenMP1::Draw(CGuiRenderCommandState& state, CGameRenderCommandState& gameState,
                             float transition, float frameAlpha, float outOfHelmet) const {
  CPauseScreenMP1::Draw(state, gameState, transition, frameAlpha, outOfHelmet);
  if (!mReady) {
    return;
  }
  if (const CGuiCamera* const camera = mFrame.GetFrameCamera()) {
    state.SetPauseScreenModelTransformData(camera->GetProjectionState(),
                                           camera->GetViewToWorldTransform());
  }
  mArtifacts->Draw(gameState, mStateManager, mFocusMenu == kFM_RightMenu && IsInArtifactCategory(),
                   GetSelectedArtifactIndex(), (1.f - mViewInterp) * transition);
}

bool CLogBookScreenMP1::IsInArtifactCategory() const {
  return mTableGroupLeftLog->GetUserSelection() == kArtifactCategory;
}

int CLogBookScreenMP1::GetSelectedArtifactIndex() const {
  const TScanCategory& category = mScanCompletes[mTableGroupLeftLog->GetUserSelection()];
  if (mRightSelection < category.size()) {
    return CChozoArtifactsMP1::GetArtifactIndex(category[mRightSelection].mScan);
  }
  return -1;
}

bool CLogBookScreenMP1::TryFinishLoad() { return true; }

void CLogBookScreenMP1::InitializeFrameScreenSpecific(CStateManager& mgr) {
  for (int i = 0; i < kNumCategories; ++i) {
    CGuiTextPane* const pane = mTextPaneCategories[i];
    if (DownloadTypeEnabled(CScannableObjectInfoMP1::EDownloadType(i + 1))) {
      pane->TextSupport().SetTextByStringId(skCategoryNames[i], false, CGuiTextSupport::kFR_No);
    } else {
      pane->TextSupport().SetTextByStringId(TEXT_ID("QuestionMarks"), false,
                                            CGuiTextSupport::kFR_No);
      mTableGroupLeftLog->GetWorkerWidget(i)->SetIsEnabled(false);
    }
  }
  mTextPaneTitle->TextSupport().SetTextByStringId(TEXT_ID("LogScreenTitle"), false,
                                                  CGuiTextSupport::kFR_No);

  // The name is a guess: which lights the room of the pause screen has.
  static const CDataEnumValue skLogBookLights(
      NCOMPILE_TIME_CRC32::crc32guid("1d6d36d5-b15d-460c-a30b-659fa455a527"));
  NUIRelayGOC::SUIProxyEventData event;
  event.mEvent = NUIRelayGOC::EUIProxyEvent(13);
  event.mFilter.mValue = skLogBookLights;
  mgr.EmitUIProxyEvent(event);
  StartLightingChangeCooldown();
}

bool CLogBookScreenMP1::DownloadTypeEnabled(CScannableObjectInfoMP1::EDownloadType type) const {
  const CPlayerStateMP1& playerState = *GameLogicMP1(mStateManager).GetPlayerState();
  for (const CUniverseInfoMP1::TScanInfo& scan : gpUniverseInfo->GetScanInfos()) {
    if (scan.second == type && IsAssetDownloaded(type, scan.first, playerState)) {
      return true;
    }
  }
  return false;
}

void CLogBookScreenMP1::OnFocusMenuChanged(EFocusMenu old) {
  if (old == kFM_TextScroll) {
    mBaseWidgetLeftGauges->SetVisibility(false, NGuiUtils::kTM_Children);
    mBaseWidgetRightGauges->SetVisibility(false, NGuiUtils::kTM_Children);
    UpdateMessageTextPanes();
    mTextPaneBody->TextSupport().SetScrollPageIndex(0);
  } else if (mFocusMenu == kFM_TextScroll) {
    mBaseWidgetLeftGauges->SetVisibility(true, NGuiUtils::kTM_Children);
    mBaseWidgetRightGauges->SetVisibility(true, NGuiUtils::kTM_Children);
    mInTextScroll = true;
    InitializeScanObjectView();
  }
}

void CLogBookScreenMP1::UpdateMessageTextPanes() {
  if (mFocusMenu != kFM_TextScroll) {
    mTextPaneBody->TextSupport().SetText(rstl::u16string_l(u""), nullptr, false,
                                         CGuiTextSupport::kFR_No);
    return;
  }

  const TArticle& article = mCurViewScans[mRightSelection];
  if (!article.second.valid() || !mTextPaneBody->GetTextSupport().GetText().empty()) {
    return;
  }
  rstl::u16string text = article.second->GetString(0);
  if (article.second->GetNumStrings() > 2) {
    text += u"\n\n";
    text += article.second->GetString(2);
  }
  if (IsInArtifactCategory()) {
    const int artifact = GetSelectedArtifactIndex();
    if (artifact >= 0 && GameLogicMP1(mStateManager)
                             .GetPlayerState()
                             ->HasPowerUp(CPlayerStateMP1::EItemType(CPlayerStateMP1::kIT_Truth +
                                                                     artifact))) {
      const rstl::u16string space = rstl::u16string_l(u"\n\n\n\n\n\n");
      rstl::u16string acquired(space);
      acquired += CStringTableMPT::GetString("[0552A456]_ArtifactAcquired");
      text = acquired;
    }
  }
  mTextPaneBody->TextSupport().SetText(text, nullptr, true, CGuiTextSupport::kFR_No);
}

void CLogBookScreenMP1::InitializeScanObjectView() {
  const CScannableObjectInfoMP1* const scan = mCurViewScans[mRightSelection].first.GetLast();
  for (int i = 0; i < mImagePanes.size(); ++i) {
    CAuiImagePane* const pane = mImagePanes[i];
    pane->SetTextureID0(gkInvalidAssetId);
    pane->SetAnimationParms(CVector2f::skZeroVector, 0.f, 0.f);
  }
  for (int i = 0; i < 4; ++i) {
    const CScannableObjectInfoMP1::SBucket& bucket = scan->GetBucket(i);
    if (bucket.GetImagePosition() == CScannableObjectInfoMP1::kPT_Invalid) {
      continue;
    }
    CAuiImagePane* const pane = mImagePanes[bucket.GetImagePosition()];
    if (bucket.GetImageInterval() > 0.f) {
      pane->SetAnimationParms(CVector2f(static_cast< float >(bucket.GetImageSize().GetX()),
                                        static_cast< float >(bucket.GetImageSize().GetY())),
                              bucket.GetImageInterval(), bucket.GetImageFadeDuration());
    }
    pane->SetTextureID0(bucket.GetTextureId());
    pane->SetFlashFactor(0.f);
  }
  mExitTextScroll = false;
  UpdateMessageTextPanes();
}

void CLogBookScreenMP1::InitializeRightMenu() {
  CPauseScreenMP1::InitializeRightMenu();
  const TScanCategory& category = mScanCompletes[mTableGroupLeftLog->GetUserSelection()];
  mCurViewScans = rstl::vector< TArticle >();
  mCurViewScans.reserve(category.size());
  for (const SScanEntry& entry : category) {
    const TCachedToken< CScannableObjectInfoMP1 > scan = get_scan(entry.mScan);
    mCurViewScans.push_back(TArticle(scan, rstl::optional_object< CStringTableMPT >()));
  }
  UpdateTokens();
  FillRightMenuStrings();
}

void CLogBookScreenMP1::FillRightMenuStrings() {
  const TScanCategory& category = mScanCompletes[mTableGroupLeftLog->GetUserSelection()];
  for (int i = 0; i < mTextPaneTitles.size(); ++i) {
    rstl::u16string text;
    const int index = mFirstViewRightSelection + i;
    if (index < mCurViewScans.size()) {
      const TArticle& article = mCurViewScans[index];
      if (article.second.valid()) {
        if (!category[index].mDownloaded) {
          text = CStringTableMPT::GetString(TEXT_ID("QuestionMarks"));
        } else if (article.second->GetNumStrings() < 2) {
          text = article.second->GetErrorString();
        } else {
          text = article.second->GetString(1);
        }
      }
      if (text.empty()) {
        text = rstl::u16string_l(u"........");
      }
    }
    mTextPaneTitles[i]->TextSupport().SetText(text, nullptr, false, CGuiTextSupport::kFR_No);
  }
  RightMenuScrolledSoUpdateChozoIcons();
}

int CLogBookScreenMP1::GetNumRightMenuItems() const { return mCurViewScans.size(); }

bool CLogBookScreenMP1::CanLeftMenuAdvance() const {
  return mArticlesLoaded && !mCurViewScans.empty() &&
         DownloadTypeEnabled(
             CScannableObjectInfoMP1::EDownloadType(mTableGroupLeftLog->GetUserSelection() + 1));
}

bool CLogBookScreenMP1::CanRightMenuAdvance() const {
  TArticle& article = const_cast< TArticle& >(mCurViewScans[mRightSelection]);
  return article.first.TryToCache() && article.second.valid() && !mHandledInput &&
         mScanCompletes[mTableGroupLeftLog->GetUserSelection()][mRightSelection].mDownloaded;
}

void CLogBookScreenMP1::RightMenuSelectionChangedScreenSpecific(int oldSelection,
                                                                int newSelection) {
  FillRightMenuStrings();
}

bool CLogBookScreenMP1::IsAssetDownloaded(int type, const CObjectId& scan,
                                          const CPlayerStateMP1& playerState) {
  const float fraction = playerState.GetScanFraction(scan);
  return type == CScannableObjectInfoMP1::kDT_Artifacts ? fraction >= 0.5f : fraction >= 1.f;
}

int CLogBookScreenMP1::GetNextScanTokenIndexToCheck(int current) const {
  if (current < mFirstViewRightSelection) {
    const int next = mFirstViewRightSelection + (mFirstViewRightSelection - current) + skViewRows;
    return next < mCurViewScans.size() ? next : current - 1;
  }

  const int rowsLeft = mFirstViewRightSelection + skViewRows - current;
  if (rowsLeft > 0) {
    return current + 1 < mCurViewScans.size() ? current + 1 : mFirstViewRightSelection - 1;
  }
  const int before = mFirstViewRightSelection + rowsLeft;
  if (before > 0) {
    return before - 1;
  }
  return current < mCurViewScans.size() - 1 ? current + 1 : -1;
}
