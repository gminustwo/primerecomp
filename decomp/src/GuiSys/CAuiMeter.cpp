#include "GuiSys/CAuiMeter.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "rstl/algorithm.hpp"

CGuiWidget* CAuiMeter::Create(CInputStream& in, CGuiFrame* frame) {
  return NEW CAuiMeter(in, frame);
}

void CAuiMeter::PutTo(COutputStream& out, int capacity) { out.WriteInt32(capacity); }

CAuiMeter::CAuiMeter(CInputStream& in, CGuiFrame* frame)
: CGuiGroup(in, frame), mCapacity(in.ReadInt32()), mValue(0), mWorkers(mCapacity, nullptr) {}

CAuiMeter::~CAuiMeter() {}

bool CAuiMeter::AddWorkerWidget(CGuiWidget* worker) {
  CGuiGroup::AddWorkerWidget(worker);
  const int id = worker->GetWorkerId();
  if (id >= 0 && id < mWorkers.size()) {
    mWorkers[id] = static_cast< CGuiGroup* >(worker);
    return true;
  }
  return false;
}

CGuiWidget* CAuiMeter::GetWorkerWidget(int id) const { return mWorkers[id]; }

void CAuiMeter::SetCapacity(int capacity) {
  mCapacity = CMath::Clamp(0, capacity, mWorkers.size());
  mValue = rstl::min_val(mValue, mCapacity);
  UpdateMeterWorkers();
}

void CAuiMeter::UpdateMeterWorkers() {
  const int count = mWorkers.size();
  for (int i = 0; i < count; ++i) {
    const CGuiGroup* group = mWorkers[i];
    if (group == nullptr) {
      continue;
    }
    CGuiWidget* full = group->GetWorkerWidget(0);
    if (full != nullptr) {
      full->SetIsVisible(i < mValue);
    }
    CGuiWidget* empty = group->GetWorkerWidget(1);
    if (empty != nullptr) {
      empty->SetIsVisible(i >= mValue && i < mCapacity);
    }
  }
}

void CAuiMeter::SetCurrValue(int value) {
  mValue = CMath::Clamp(0, value, mCapacity);
  UpdateMeterWorkers();
}

void CAuiMeter::OnToggleVisible() {
  if (GetIsVisible()) {
    UpdateMeterWorkers();
  }
}

CGuiWidget::EWidgetType CAuiMeter::GetWidgetType() const { return kWT_Meter; }
