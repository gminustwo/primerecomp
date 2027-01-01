#pragma once

#include "GuiSys/CGuiAutoRepeatData.hpp"
#include "GuiSys/CGuiCompoundWidget.hpp"
#include "rstl/TSignal.hpp"
#include "types.h"

// A menu: rows of which one is selected.
class CGuiTableGroup : public CGuiCompoundWidget {
public:
  CGuiTableGroup(CInputStream& in, CGuiFrame* frame);

  static CGuiWidget* Create(CInputStream& in, CGuiFrame* frame);
  static void PutTo(COutputStream& out, int elementCount, int defaultSelection, bool wrapAround);

  ~CGuiTableGroup() override;
  EWidgetType GetWidgetType() const override;
  void ProcessControllerInput(const NGuiUtils::SWidgetInput& input) override;
  bool AddWorkerWidget(CGuiWidget* worker) override;
  void OnToggleActive() override;

  bool MAF_MenuAdvance();
  bool MAF_MenuCancel();
  bool MAF_SelectPrevRowSkipUnActivated();
  bool MAF_SelectNextRowSkipUnActivated();
  bool MAF_SelectRowAtIndex(int row);

  void SetMenuAdvanceCallback(const TFunctorR< void, CGuiTableGroup* const >& callback);
  void SetMenuCancelCallback(const TFunctorR< void, CGuiTableGroup* const >& callback);
  void SetMenuSelectionChangeCallback(
      const TFunctorR< void, CGuiTableGroup* const, const int >& callback);

  void UpdateWorkerHighlights(const CColor4f& selected, const CColor4f& unselected);

  inline int GetElementCount() const { return mElementCount; }
  inline int GetUserSelection() const { return mUserSelection; }
  inline void SetVertical(bool vertical) { mVertical = vertical; }
  inline void SetUserSelection(int selection) {
    mPrevUserSelection = mUserSelection;
    mUserSelection = selection;
  }

private:
  bool DoSelectNextRowSkipUnactivated();
  bool DoSelectPrevRowSkipUnactivated();
  bool IsEnabledWorkerInRow(int row) const;
  void DoSelectRowAtIndex(int row);
  void DoSelectNextRow();
  void DoSelectPrevRow();
  void IncrementSelectedRow();
  void DecrementSelectedRow();
  void SelectItemWidget(CGuiWidget* widget);
  void DeselectItemWidget(CGuiWidget* widget);

  CGuiAutoRepeatData mPrevRepeat;
  CGuiAutoRepeatData mNextRepeat;
  int mElementCount;
  int mDefaultUserSelection;
  int mUserSelection;
  int mPrevUserSelection;
  bool mSelectWrapAround;
  bool mVertical;
  TFunctorR< void, CGuiTableGroup* const > mMenuAdvance;
  TFunctorR< void, CGuiTableGroup* const > mMenuCancel;
  TFunctorR< void, CGuiTableGroup* const, const int > mMenuSelectionChange;
};
CHECK_SIZEOF(CGuiTableGroup, 0x188);
