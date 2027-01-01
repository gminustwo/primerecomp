#include "MetroidPrime/PathFinding/CPFAreaManager.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "MetroidPrime/PathFinding/CPFArea.hpp"
#include "rstl/reserve_more.hpp"

CPFAreaManager::CPFAreaManager() : mNextAreaId(0), mNextAreaLinkId(0) { mAreas.reserve(10); }

int CPFAreaManager::AllocateAreaId() { return mNextAreaId++; }

int CPFAreaManager::AllocateAreaLinkId() { return mNextAreaLinkId++; }

void CPFAreaManager::AddArea(CPFArea& area) {
  area.SetIndex(AllocateAreaId());
  rstl::reserve_more(mAreas, 1);
  mAreas.push_back(&area);
}

void CPFAreaManager::RemoveArea(int area, const IPathFindAreaUnloadedCallback& callback) {
  for (rstl::vector< CPFArea* >::iterator it = mAreas.begin(); it != mAreas.end(); ++it) {
    if ((*it)->GetIndex() == area) {
      RemoveAllAreaLinks(**it, callback);
      (*it)->SetIndex(-1);
      mAreas.erase(it);
      return;
    }
  }
}

void CPFAreaManager::RemoveAllAreaLinks(CPFArea& area, const IPathFindAreaUnloadedCallback& callback) {
  callback.Emit(area);
  for (int i = 0; i < area.AreaLinks().size(); ++i) {
    CPFArea* const target = FindArea(area.AreaLinks()[i].GetTargetArea());
    if (target != nullptr) {
      target->RemoveAllAreaLinksToAreaById(area.GetIndex());
    }
  }
  area.AreaLinks().clear();
}

void CPFAreaManager::RemoveAllAreas(const IPathFindAreaUnloadedCallback& callback) {
  for (rstl::vector< CPFArea* >::iterator it = mAreas.begin(); it != mAreas.end(); ++it) {
    RemoveAllAreaLinks(**it, callback);
    (*it)->SetIndex(-1);
  }
  mAreas.clear();
}

CPFArea* CPFAreaManager::AreaById(int area) { return FindArea(area); }

const CPFArea* CPFAreaManager::GetAreaById(int area) const { return FindArea(area); }
