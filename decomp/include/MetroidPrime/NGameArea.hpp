#pragma once

#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/SGameAreaHeader.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CGuid;
class CInputStream;
class CLayerManager;
class CLoadUnitManager;

namespace NGameArea {

struct SMetaData;

// The names of the values are guesses.
enum EAreaStateChange : int {
  kASC_LoadBegun,
  kASC_Loaded,
  kASC_UnloadBegun,
  kASC_Unloaded,
  kASC_SetAsCurrent,
  kASC_RemovedAsCurrent,
};

// Every kind of game has an area for what belongs to none of the others.
CObjectId GetGlobalAreaAssetId(NStateManager::EStateManagerType type);
bool IsGlobalAreaAssetId(const CObjectId& asset);
bool AreaHasMultipleInstances(const CObjectId& asset);
bool should_layer_be_loaded(const CGuid& layer, const CLayerManager& layers, const CLoadUnitManager& loadUnits);
bool are_area_and_neighbors_loaded_with_promoted_content(const CObjectId& asset, const CStateManager& mgr);
bool is_playable_room_type(ERoomType type);
bool is_ui_room_type(ERoomType type);
rstl::optional_object< SMetaData > get_meta_data_from_stream(CInputStream& in); // nothing for another version

} // namespace NGameArea
