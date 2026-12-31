#include "GuiSys/CGuiTableGroup.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

CGuiWidget* CGuiTableGroup::Create(CInputStream& in, CGuiFrame* frame) {
  return NEW CGuiTableGroup(in, frame);
}

void CGuiTableGroup::PutTo(COutputStream& out, int elementCount, int defaultSelection,
                           bool wrapAround) {
  out.WriteInt32(elementCount);
  out.WriteInt32(defaultSelection);
  out.WriteBool(wrapAround);
}

CGuiTableGroup::CGuiTableGroup(CInputStream& in, CGuiFrame* frame)
: CGuiCompoundWidget(in, frame)
, mElementCount(in.ReadInt32())
, mDefaultUserSelection(in.ReadInt32())
, mUserSelection(mDefaultUserSelection)
, mPrevUserSelection(mDefaultUserSelection)
, mSelectWrapAround(in.ReadBool())
, mVertical(true)
, mMenuAdvance()
, mMenuCancel()
, mMenuSelectionChange() {}

CGuiTableGroup::~CGuiTableGroup() {}

void CGuiTableGroup::ProcessControllerInput(const NGuiUtils::SWidgetInput& input) {
  if (input.mAccept) {
    MAF_MenuAdvance();
    return;
  }
  if (input.mCancel) {
    MAF_MenuCancel();
    return;
  }
  const bool prev = mVertical ? input.mUp : input.mLeft;
  const bool next = mVertical ? input.mDown : input.mRight;
  if (mPrevRepeat.Update(input.mTime, prev) && prev) {
    MAF_SelectPrevRowSkipUnActivated();
    return;
  }
  if (!prev && mNextRepeat.Update(input.mTime, next) && next) {
    MAF_SelectNextRowSkipUnActivated();
  }
}

bool CGuiTableGroup::MAF_MenuAdvance() {
  if (mMenuAdvance) {
    mMenuAdvance(this);
  }
  return true;
}

bool CGuiTableGroup::MAF_MenuCancel() {
  if (mMenuCancel) {
    mMenuCancel(this);
  }
  return true;
}

bool CGuiTableGroup::MAF_SelectPrevRowSkipUnActivated() {
  const int previous = mUserSelection;
  if (!DoSelectPrevRowSkipUnactivated()) {
    return false;
  }
  if (mMenuSelectionChange) {
    mMenuSelectionChange(this, previous);
  }
  return true;
}

bool CGuiTableGroup::MAF_SelectNextRowSkipUnActivated() {
  const int previous = mUserSelection;
  if (!DoSelectNextRowSkipUnactivated()) {
    return false;
  }
  if (mMenuSelectionChange) {
    mMenuSelectionChange(this, previous);
  }
  return true;
}

bool CGuiTableGroup::DoSelectNextRowSkipUnactivated() {
  if (mSelectWrapAround) {
    for (int row = (mUserSelection + 1) % mElementCount; row != mUserSelection;
         row = (row + 1) % mElementCount) {
      if (IsEnabledWorkerInRow(row)) {
        DoSelectRowAtIndex(row);
        return true;
      }
    }
  } else {
    for (int row = mUserSelection + 1; row < mElementCount; ++row) {
      if (IsEnabledWorkerInRow(row)) {
        DoSelectRowAtIndex(row);
        return true;
      }
    }
  }
  return false;
}

bool CGuiTableGroup::IsEnabledWorkerInRow(int row) const {
  const CGuiWidget* widget = GetWorkerWidget(row);
  return widget != nullptr && widget->GetIsEnabled();
}

bool CGuiTableGroup::DoSelectPrevRowSkipUnactivated() {
  if (mSelectWrapAround) {
    for (int row = (mUserSelection + mElementCount - 1) % mElementCount; row != mUserSelection;
         row = (row + mElementCount - 1) % mElementCount) {
      if (IsEnabledWorkerInRow(row)) {
        DoSelectRowAtIndex(row);
        return true;
      }
    }
  } else {
    for (int row = mUserSelection - 1; row >= 0; --row) {
      if (IsEnabledWorkerInRow(row)) {
        DoSelectRowAtIndex(row);
        return true;
      }
    }
  }
  return false;
}

bool CGuiTableGroup::MAF_SelectRowAtIndex(int row) {
  const int previous = mUserSelection;
  if (previous != row) {
    DoSelectRowAtIndex(row);
    if (mMenuSelectionChange) {
      mMenuSelectionChange(this, previous);
    }
  }
  return true;
}

void CGuiTableGroup::DoSelectRowAtIndex(int row) {
  const int selection = row < 0 ? 0 : row < mElementCount ? row : mElementCount - 1;
  if (selection < mUserSelection) {
    while (selection != mUserSelection) {
      DoSelectPrevRow();
    }
  } else {
    while (selection != mUserSelection) {
      DoSelectNextRow();
    }
  }
}

void CGuiTableGroup::SetMenuAdvanceCallback(
    const TFunctorR< void, CGuiTableGroup* const >& callback) {
  mMenuAdvance = callback;
}

void CGuiTableGroup::SetMenuCancelCallback(
    const TFunctorR< void, CGuiTableGroup* const >& callback) {
  mMenuCancel = callback;
}

void CGuiTableGroup::SetMenuSelectionChangeCallback(
    const TFunctorR< void, CGuiTableGroup* const, const int >& callback) {
  mMenuSelectionChange = callback;
}

void CGuiTableGroup::UpdateWorkerHighlights(const CColor4f& selected, const CColor4f& unselected) {
  const int selection = mUserSelection;
  int row = 0;
  for (CGuiWidget* widget = GetWorkerWidget(row); widget != nullptr;
       widget = GetWorkerWidget(row)) {
    widget->SetColor(row == selection ? selected : unselected);
    ++row;
  }
}

void CGuiTableGroup::OnToggleActive() {
  CGuiWidget* widget = GetWorkerWidget(mUserSelection);
  widget->SetIsActive(GetIsActive());
}

void CGuiTableGroup::SelectItemWidget(CGuiWidget* widget) { widget->SetIsActive(true); }

void CGuiTableGroup::DeselectItemWidget(CGuiWidget* widget) { widget->SetIsActive(false); }

void CGuiTableGroup::DoSelectNextRow() {
  IncrementSelectedRow();
  DeselectItemWidget(GetWorkerWidget(mPrevUserSelection));
  SelectItemWidget(GetWorkerWidget(mUserSelection));
}

void CGuiTableGroup::IncrementSelectedRow() {
  mPrevUserSelection = mUserSelection;
  ++mUserSelection;
  if (mUserSelection >= mElementCount) {
    mUserSelection = mSelectWrapAround ? 0 : mElementCount - 1;
  }
}

void CGuiTableGroup::DoSelectPrevRow() {
  DecrementSelectedRow();
  DeselectItemWidget(GetWorkerWidget(mPrevUserSelection));
  SelectItemWidget(GetWorkerWidget(mUserSelection));
}

void CGuiTableGroup::DecrementSelectedRow() {
  mPrevUserSelection = mUserSelection;
  --mUserSelection;
  if (mUserSelection < 0) {
    mUserSelection = mSelectWrapAround ? mElementCount - 1 : 0;
  }
}

CGuiWidget::EWidgetType CGuiTableGroup::GetWidgetType() const { return kWT_TableGroup; }

bool CGuiTableGroup::AddWorkerWidget(CGuiWidget* worker) { return true; }
