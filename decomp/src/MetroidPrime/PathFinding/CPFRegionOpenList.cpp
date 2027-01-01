#include "MetroidPrime/PathFinding/CPFRegionOpenList.hpp"

CPFRegionOpenList::CPFRegionOpenList() {
  mRegion.SetData(&mRegionData);
  Clear();
}

void CPFRegionOpenList::Clear() {
  mRegion.Data()->SetOpenNext(&mRegion);
  mRegion.Data()->SetOpenPrevious(&mRegion);
  mIds.Clear();
}

void CPFRegionOpenList::Push(CPFRegion* region) {
  mIds.Add(region->GetIndex());
  CPFRegion* at = mRegion.Data()->GetOpenNext();
  while (at != &mRegion && region->Data()->GetCost() > at->Data()->GetCost()) {
    at = at->Data()->GetOpenNext();
  }
  at->Data()->GetOpenPrevious()->Data()->SetOpenNext(region);
  region->Data()->SetOpenPrevious(at->Data()->GetOpenPrevious());
  at->Data()->SetOpenPrevious(region);
  region->Data()->SetOpenNext(at);
}

inline void CPFRegionOpenList::Unlink(CPFRegion* region) {
  mIds.Remove(region->GetIndex());
  region->Data()->GetOpenNext()->Data()->SetOpenPrevious(region->Data()->GetOpenPrevious());
  region->Data()->GetOpenPrevious()->Data()->SetOpenNext(region->Data()->GetOpenNext());
  region->Data()->SetOpenNext(nullptr);
  region->Data()->SetOpenPrevious(nullptr);
}

CPFRegion* CPFRegionOpenList::Pop() {
  CPFRegion* const region = mRegion.Data()->GetOpenNext();
  if (region == &mRegion) {
    return nullptr;
  }
  Unlink(region);
  return region;
}

void CPFRegionOpenList::Pop(CPFRegion* region) { Unlink(region); }

bool CPFRegionOpenList::Test(CPFRegion* region) { return mIds.Test(region->GetIndex()); }
