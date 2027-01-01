#include "GuiSys/CGuiGroup.hpp"

#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

CGuiWidget* CGuiGroup::Create(CInputStream& in, CGuiFrame* frame) {
  return NEW CGuiGroup(in, frame);
}

void CGuiGroup::PutTo(COutputStream& out, int selectedWorker) { out.WriteInt32(selectedWorker); }

CGuiGroup::CGuiGroup(CInputStream& in, CGuiFrame* frame)
: CGuiCompoundWidget(in, frame), mWorkerCount(0), mSelectedWorker(in.ReadInt32()) {}

void CGuiGroup::OnToggleActive() {
  CGuiWidget* selected = GetWorkerWidget(mSelectedWorker);
  if (selected != nullptr) {
    selected->SetIsActive(GetIsActive());
  }
}

bool CGuiGroup::AddWorkerWidget(CGuiWidget* worker) {
  ++mWorkerCount;
  return true;
}

CGuiWidget* CGuiGroup::GetSelectedWidget() const { return GetWorkerWidget(mSelectedWorker); }

void CGuiGroup::SelectWorkerWidget(int id, bool setActive, bool setVisible) {
  CGuiWidget* widget = CGuiCompoundWidget::GetWorkerWidget(id);
  if (widget == nullptr) {
    return;
  }
  CGuiWidget* previous = GetSelectedWidget();
  mSelectedWorker = id;
  if (setActive) {
    if (previous != nullptr) {
      previous->SetIsActive(false);
    }
    widget->SetIsActive(true);
  }
  if (setVisible) {
    if (previous != nullptr) {
      previous->SetVisibility(false, NGuiUtils::kTM_Single);
    }
    widget->SetVisibility(true, NGuiUtils::kTM_Single);
  }
}

CGuiWidget::EWidgetType CGuiGroup::GetWidgetType() const { return kWT_Group; }
