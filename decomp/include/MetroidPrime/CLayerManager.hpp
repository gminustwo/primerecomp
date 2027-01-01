#pragma once

#include "Kyoto/CGuid.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/iterator.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/owned_memory.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGameArea;
class CGameAreaResource;
class CGameObjectComponent;
class CLoadUnitManager;
class CScriptLayer;
class CStateManager;
template < typename Id, uint Count >
class CValueVersionIdManagerProxy;

namespace NGeneration {
struct SGenerationInfo;
} // namespace NGeneration

// The layers of an area. The names of the fields are guesses.
class CLayerManager {
public:
  typedef rstl::vector< CGuid, rstl::shared_owned_memory_allocator< rstl::rmemory_allocator > > TScriptGuids;
  typedef rstl::vector< CGuid >::const_iterator TGuidIterator;
  typedef rstl::growable_reserved_vector< CGameObjectComponent*, 16 > TObjects;
  typedef CValueVersionIdManagerProxy< TUniqueId, 65534 > TIdManager;

  struct SGeneratedObjectToLayerPair {
    CGuid mObject;
    CGuid mLayer;
  };
  struct SSortByObjectIdPredicate {
    bool operator()(const CGuid& id, const SGeneratedObjectToLayerPair& pair) const;
    bool operator()(const SGeneratedObjectToLayerPair& pair, const CGuid& id) const;
  };

  CLayerManager();

  void ConstructLayers(const CObjectId& area, const CToken& resource);
  const CScriptLayer* GetLayer(const CGuid& id) const;
  CScriptLayer* Layer(const CGuid& id) const;
  void GetLayerList(rstl::vector< CGuid >& out) const;
  void GetLayersForReloadSets(const TScriptGuids& sets, rstl::vector< CGuid >& out) const;
  void GetAllLayersForLoadUnits(const rstl::vector< CGuid >& units, rstl::vector< CGuid >& out) const;
  void GetLayersToUnloadForUnloadingLoadUnits(const CLoadUnitManager& loadUnits, const rstl::vector< CGuid >& units,
                                              rstl::vector< CGuid >& out) const;
  void LoadLayersIfUnloaded(const CObjectId& area, TIdManager& ids, const rstl::vector< CGuid >& layers);
  // These two return where they stopped.
  TGuidIterator LoadLayersIfUnloaded_MaxTime(const CObjectId& area, TIdManager& ids, const TGuidIterator& first,
                                             const TGuidIterator& last, float seconds, rstl::vector< CGuid >& loaded);
  TGuidIterator ProcessUnregisteredLayerComponents(CStateManager& mgr, CGameArea& area, const TGuidIterator& first,
                                                   const TGuidIterator& last, float seconds);
  void BuildLoadedEntityList(rstl::vector< TUniqueId >& out, const TGuidIterator& first, const TGuidIterator& last);
  bool UnloadLayersIfLoaded(CStateManager& mgr, const rstl::vector< CGuid >& layers); // whether all are gone
  bool IsGeneratedObject(const CGuid& id) const;
  void GenerateScriptObject(CStateManager& mgr, CGameArea& area, TUniqueId originator,
                            const NGeneration::SGenerationInfo& info, const CGuid& id, bool a, bool b, TObjects& out);
  void AddOnRequestToLayers(CStateManager& mgr, CGameArea& area, const rstl::vector< CGuid >& layers,
                            rstl::vector< TUniqueId >& out);
  void AddOffRequestToLayers(CStateManager& mgr, const rstl::vector< CGuid >& layers);
  void NotifyAreaActiveStateChanged(CStateManager& mgr, bool active);

private:
  void InternalConstructLayers();

  rstl::vector< rstl::single_ptr< CScriptLayer > > mLayers;
  rstl::vector< CGuid > mReloadSets; // that the layers are in
  rstl::optional_object< CToken > mResource; // the CGameAreaResource
};
CHECK_SIZEOF(CLayerManager, 0x38);
