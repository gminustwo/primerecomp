#pragma once

#include "Kyoto/CGuid.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGameArea;
class CLayerManager;
class CStateManager;
struct CPerformanceGroupManagerResourceData;
struct CScriptPerformanceGroupResourceData;

// Layers that are turned on and off together. The names of the fields are guesses.
class CScriptPerformanceGroup {
public:
  explicit CScriptPerformanceGroup(const CScriptPerformanceGroupResourceData& data);

  bool IsActive() const;
  void SetActive(bool active);
  inline const CScriptPerformanceGroupResourceData& GetData() const { return *mData; }

private:
  const CScriptPerformanceGroupResourceData* mData;
  bool mActive;
};
CHECK_SIZEOF(CScriptPerformanceGroup, 0x10);

class CPerformanceGroupManager {
public:
  CPerformanceGroupManager();

  void InitializeFromResourceData(const CPerformanceGroupManagerResourceData& data);
  void InitializeLayerStateFromPerformanceGroups(CStateManager& mgr, CGameArea& area, CLayerManager& layers);
  void ActivatePerformanceGroup(CStateManager& mgr, CGameArea& area, CLayerManager& layers, const CGuid& id,
                                rstl::vector< TUniqueId >& out);
  void DeactivatePerformanceGroup(CStateManager& mgr, CLayerManager& layers, const CGuid& id);

private:
  CScriptPerformanceGroup* Group(const CGuid& id);

  rstl::vector< CScriptPerformanceGroup > mGroups;
};
CHECK_SIZEOF(CPerformanceGroupManager, 0x10);
