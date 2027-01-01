#include "MetroidPrime/CPerformanceGroupManager.hpp"

#include "Kyoto/Streams/CInputStream.hpp"
#include "MetroidPrime/CLayerManager.hpp"
#include "MetroidPrime/CPerformanceGroupManagerResourceData.hpp"
#include "MetroidPrime/CScriptLayer.hpp"
#include "rstl/algorithm.hpp"

void CPerformanceGroupManagerResourceData::InitializeFromStream(CInputStream& in) {
  const ushort count = in.ReadUint16();
  mGroups.reserve(count);
  for (ushort i = 0; i < count; ++i) {
    mGroups.emplace_back(in);
  }
}

CPerformanceGroupManager::CPerformanceGroupManager() {}

void CPerformanceGroupManager::InitializeFromResourceData(const CPerformanceGroupManagerResourceData& data) {
  mGroups.clear();
  mGroups.reserve(uint(data.mGroups.size()));
  for (const CScriptPerformanceGroupResourceData& group : data.mGroups) {
    mGroups.push_back(CScriptPerformanceGroup(group));
  }
}

void CPerformanceGroupManager::InitializeLayerStateFromPerformanceGroups(CStateManager& mgr, CGameArea& area,
                                                                         CLayerManager& layers) {
  rstl::vector< TUniqueId > made;
  for (const CScriptPerformanceGroup& group : mGroups) {
    if (group.IsActive()) {
      layers.AddOnRequestToLayers(mgr, area, group.GetData().mLayers, made);
    }
  }
}

inline CScriptPerformanceGroup* CPerformanceGroupManager::Group(const CGuid& id) {
  for (CScriptPerformanceGroup& group : mGroups) {
    if (group.GetData().mId == id) {
      return &group;
    }
  }
  return nullptr;
}

void CPerformanceGroupManager::ActivatePerformanceGroup(CStateManager& mgr, CGameArea& area, CLayerManager& layers,
                                                        const CGuid& id, rstl::vector< TUniqueId >& out) {
  CScriptPerformanceGroup* const group = Group(id);
  if (group != nullptr && !group->IsActive()) {
    group->SetActive(true);
    layers.AddOnRequestToLayers(mgr, area, group->GetData().mLayers, out);
  }
}

void CPerformanceGroupManager::DeactivatePerformanceGroup(CStateManager& mgr, CLayerManager& layers,
                                                          const CGuid& id) {
  CScriptPerformanceGroup* const group = Group(id);
  if (group != nullptr && group->IsActive()) {
    group->SetActive(false);
    layers.AddOffRequestToLayers(mgr, group->GetData().mLayers);
  }
}
