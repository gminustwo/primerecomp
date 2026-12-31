#include "MetroidPrime/CYesNoMenu.hpp"

#include "GuiSys/CGuiTableGroup.hpp"
#include "GuiSys/CGuiTextPane.hpp"
#include "GuiSys/CGuiTextSupport.hpp"
#include "GuiSys/CGuiWidgetDrawParms.hpp"
#include "GuiSys/NGuiUtils.hpp"

#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NControlMapper.hpp"
#include "MetroidPrime/NInputConverterMP1.hpp"
#include "MetroidPrime/NMP1AudioSounds.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "rstl/TSignal.hpp"

namespace {

const float skFrameOffsets[] = {0.f, 1.6f, -0.25f, 1.f};

const char* const skTitles[] = {
    "[0552A456]_QuitGame",
    "[0552A456]_Continue",
    "[0552A456]_RestoreDefaultsMenu",
    "[0552A456]_NesSaveGame",
};

const int skDefaultSelections[] = {1, 0, 1, 1};

inline void play_sound(const CObjectId& id) {
  NMP1AudioUtils::CSfxManager::SfxStart(id, 127, 64, true, 127, false, 0);
}

} // namespace

CYesNoMenu::CYesNoMenu(EMenu menu)
: mMenu(menu)
, mFrameToken(gpResourceStore->GetObj("FRME_QuitScreen"))
, mFrame(nullptr)
, mTableGroupQuitGame(nullptr)
, mResult(kR_Continue)
, mTextPaneTitle(nullptr)
, mTextPaneYes(nullptr)
, mTextPaneNo(nullptr) {
  mFrameToken.Lock();
}

CYesNoMenu::~CYesNoMenu() {
  if (mFrame != nullptr) {
    mFrame->ReleaseSceneNodeProxies();
  }
}

void CYesNoMenu::ProcessControllerInput(const CStateManager& mgr, const CFinalInput& input) {
  const NGuiUtils::SWidgetInput widgetInput =
      NInputConverterMP1::ConvertFinalInputToWidgetInput(mgr, input);
  if (widgetInput.mController != 0 || mFrame == nullptr) {
    return;
  }
  mFrame->ProcessControllerInput(widgetInput);
  if (widgetInput.mCancel && mMenu != kM_Continue) {
    play_sound(NMP1AudioSounds::SFXui_x_invback_00_oneshot);
    mResult = kR_No;
  }
}

void CYesNoMenu::Touch(const CStateManager& mgr) {
  if (mFrame != nullptr) {
    const CObjectId id = CObjectId::Invalid();
    const rstl::ncrc_ptr< CSceneProxy >& scene = mgr.SceneManager()->GetMasterScene();
    const rstl::ncrc_ptr< rstl::vector< CObjectId > >& images =
        NControlMapper::GetCommandImageVector(mgr.GetFinalInput());
    mFrame->Touch(*gpResourceStore, *gpResourceFactory, id, scene, images);
  }
}

CYesNoMenu::EResult CYesNoMenu::Update(float dt) {
  if (mFrame == nullptr && mFrameToken.TryToCache()) {
    InitializeFrame();
  }
  return mResult;
}

void CYesNoMenu::InitializeFrame() {
  mFrame = mFrameToken.GetLast();
  mTableGroupQuitGame = static_cast< CGuiTableGroup* >(mFrame->FindWidget("tablegroup_quitgame"));
  mTableGroupQuitGame->SetVertical(false);
  mTableGroupQuitGame->SetMenuAdvanceCallback(
      TFunctorR< void, CGuiTableGroup* const >(this, &CYesNoMenu::OnMenuAdvance));
  mTableGroupQuitGame->SetMenuSelectionChangeCallback(
      TFunctorR< void, CGuiTableGroup* const, const int >(this,
                                                          &CYesNoMenu::OnMenuSelectionChange));

  mTextPaneTitle = static_cast< CGuiTextPane* >(mFrame->FindWidget("textpane_title"));
  mTextPaneTitle->TextSupport().SetTextByStringId(skTitles[mMenu], false,
                                                  CGuiTextSupport::kFR_No);
  mTextPaneYes = static_cast< CGuiTextPane* >(mFrame->FindWidget("textpane_yes"));
  mTextPaneYes->TextSupport().SetTextByStringId("[0552A456]_Yes", false, CGuiTextSupport::kFR_No);
  mTextPaneNo = static_cast< CGuiTextPane* >(mFrame->FindWidget("textpane_no"));
  mTextPaneNo->TextSupport().SetTextByStringId("[0552A456]_No", false, CGuiTextSupport::kFR_No);

  mTableGroupQuitGame->SetUserSelection(skDefaultSelections[mMenu]);
  UpdateSelectionHighlights();
}

void CYesNoMenu::Draw(CGuiRenderCommandState& state) const {
  if (mFrame != nullptr && mFrame->GetSceneNodeProxy() != nullptr) {
    mFrame->Draw(state, 0.f, 0.0006103497f,
                 CGuiWidgetDrawParms(1.f, CVector3f(0.f, 0.f, skFrameOffsets[mMenu]), false));
  }
}

void CYesNoMenu::OnMenuAdvance(CGuiTableGroup* const table) {
  const bool yes = table->GetUserSelection() == 0;
  play_sound(yes ? NMP1AudioSounds::SFXui_x_invchoos_00_oneshot
                 : NMP1AudioSounds::SFXui_x_invback_00_oneshot);
  mResult = yes ? kR_Yes : kR_No;
}

void CYesNoMenu::OnMenuSelectionChange(CGuiTableGroup* const table, const int oldSelection) {
  UpdateSelectionHighlights();
  play_sound(NMP1AudioSounds::SFXui_x_quitsel_00_oneshot);
}

void CYesNoMenu::UpdateSelectionHighlights() {
  const CColor4f selected = CColor4f::FromBytes(200, 200, 200, 255);
  const CColor4f unselected = CColor4f::FromBytes(50, 50, 50, 255);
  const int selection = mTableGroupQuitGame->GetUserSelection();
  mTableGroupQuitGame->GetWorkerWidget(0)->SetColor(selection == 0 ? selected : unselected);
  mTableGroupQuitGame->GetWorkerWidget(1)->SetColor(selection == 1 ? selected : unselected);
}
