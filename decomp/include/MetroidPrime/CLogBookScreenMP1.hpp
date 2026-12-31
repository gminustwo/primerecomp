#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Text/CStringTableMPT.hpp"
#include "MetroidPrime/CPauseScreenMP1.hpp"
#include "MetroidPrime/Factories/CScannableObjectInfoMP1.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/pair.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"

class CChozoArtifactsMP1;
class CPlayerStateMP1;

// The log book: everything there is to scan in five categories, and the artifacts' model.
class CLogBookScreenMP1 : public CPauseScreenMP1 {
public:
  enum { kNumCategories = 5, kArtifactCategory = 4 };

  // One scan of a category. The names are guesses.
  struct SScanEntry {
    CObjectId mScan;
    uchar mCategory;
    uchar mIndex; // in the category, as the game has them
    bool mDownloaded;
  };
  typedef rstl::vector< SScanEntry > TScanCategory;

  // What a scan says and its texts, once both are there.
  typedef rstl::pair< TCachedToken< CScannableObjectInfoMP1 >,
                      rstl::optional_object< CStringTableMPT > >
      TArticle;

  static int GetTotalNumLogBookSlideShowEntries();

  CLogBookScreenMP1(const CPauseScreenManagerMP1* manager, const CStateManager& mgr,
                    CGuiFrame& frame);
  ~CLogBookScreenMP1() override;

  void BeginTransitionOut() override;
  bool IsStateTransitioning() const override;
  void Touch() override;
  void Update(CRandom16& random, float dt, CArchitectureQueue& queue) override;
  void ProcessControllerInput(const CFinalInput& input) override;
  void PreRender() override;
  void Draw(CGuiRenderCommandState& state, CGameRenderCommandState& gameState, float transition,
            float frameAlpha, float outOfHelmet) const override;
  bool TryFinishLoad() override;
  void InitializeFrameScreenSpecific(CStateManager& mgr) override;
  void OnFocusMenuChanged(EFocusMenu old) override;
  void InitializeRightMenu() override;
  int GetNumRightMenuItems() const override;
  bool CanLeftMenuAdvance() const override;
  bool CanRightMenuAdvance() const override;
  void RightMenuSelectionChangedScreenSpecific(int oldSelection, int newSelection) override;

private:
  static bool IsAssetDownloaded(int type, const CObjectId& scan,
                                const CPlayerStateMP1& playerState);

  void InitializeScanIdVectors();
  void UpdateTokens();
  int GetNextScanTokenIndexToCheck(int current) const;
  bool IsInArtifactCategory() const;
  int GetSelectedArtifactIndex() const;
  bool DownloadTypeEnabled(CScannableObjectInfoMP1::EDownloadType type) const;
  void InitializeScanObjectView();
  void UpdateMessageTextPanes();
  void FillRightMenuStrings();

  rstl::reserved_vector< TScanCategory, kNumCategories > mScanCompletes;
  rstl::vector< TArticle > mCurViewScans;
  rstl::reserved_vector< rstl::vector< TArticle >, kNumCategories > mViewScans;
  float mViewInterp;
  rstl::single_ptr< CChozoArtifactsMP1 > mArtifacts;
  bool mArticlesLoaded : 1;
  bool mInTextScroll : 1;
  bool mExitTextScroll : 1;

  friend struct CLogBookScreenMP1Layout;
};
CHECK_SIZEOF(CLogBookScreenMP1::SScanEntry, 0x14);
CHECK_SIZEOF(CLogBookScreenMP1::TArticle, 0x38);
CHECK_SIZEOF(CLogBookScreenMP1, 0x3e8);

struct CLogBookScreenMP1Layout {
  CHECK_OFFSETOF(CLogBookScreenMP1, mCurViewScans, 0x368);
  CHECK_OFFSETOF(CLogBookScreenMP1, mViewScans, 0x378);
  CHECK_OFFSETOF(CLogBookScreenMP1, mViewInterp, 0x3d0);
  CHECK_OFFSETOF(CLogBookScreenMP1, mArtifacts, 0x3d8);
};
