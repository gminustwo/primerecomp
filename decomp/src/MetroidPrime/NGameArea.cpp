#include "MetroidPrime/NGameArea.hpp"

#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CLayerManager.hpp"
#include "MetroidPrime/CLoadUnitManager.hpp"
#include "MetroidPrime/CScriptLayer.hpp"
#include "MetroidPrime/CScriptLoadUnit.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/SMetaData.hpp"
#include "rstl/reserve_by_doubling.hpp"

namespace NGameArea {

static const ushort skMetaDataVersion = 25;

static const CObjectId skAreaWithMultipleInstances(CGuid("4998ebe1-4656-423a-8e69-809bcd492382"));

// By the type of the state manager.
static const CObjectId skGlobalAreas[] = {
    CObjectId(CGuid("a4a6eaa5-f445-4427-8bc0-aa8ee36908bf")), CObjectId(CGuid("9d0399ba-7fde-4580-a821-206bc4ecdad3")),
    CObjectId(CGuid("2c948f41-c193-4f5b-a9ec-08fba94a6f74")), CObjectId(CGuid("7d6b0aac-1450-499f-a9fb-c4da332897f6")),
    CObjectId(CGuid("94086b39-8cf7-4380-b80a-51d85e956dbd")), CObjectId(CGuid("fa191f47-2c2c-400b-8a35-0716c9aa5148")),
    CObjectId(CGuid("7cd1c0c6-940f-4dc0-9c5b-dce3bc33044d"))};

bool IsGlobalAreaAssetId(const CObjectId& asset) {
  for (const CObjectId& area : skGlobalAreas) {
    if (area == asset) {
      return true;
    }
  }
  return false;
}

CObjectId GetGlobalAreaAssetId(NStateManager::EStateManagerType type) { return skGlobalAreas[type]; }

bool AreaHasMultipleInstances(const CObjectId& asset) { return skAreaWithMultipleInstances == asset; }

// Whether one of its load units is loaded. One without load units always is to be loaded.
bool should_layer_be_loaded(const CGuid& layer, const CLayerManager& layers, const CLoadUnitManager& loadUnits) {
  const CScriptLayer* const found = layers.GetLayer(layer);
  if (found == nullptr) {
    return false;
  }
  if (found->GetLoadUnits().empty()) {
    return true;
  }
  for (rstl::vector< CGuid, CScriptLayer::allocator >::const_iterator it = found->GetLoadUnits().begin();
       it != found->GetLoadUnits().end(); ++it) {
    const rstl::ncrc_ptr< const CScriptLoadUnit > unit = loadUnits.GetLoadUnit(*it);
    if (unit.get() != nullptr && unit->GetLoadState() == CScriptLoadUnit::kLS_Loaded) {
      return true;
    }
  }
  return false;
}

// The areas it is in count, too, all but the global one.
bool are_area_and_neighbors_loaded_with_promoted_content(const CObjectId& asset, const CStateManager& mgr) {
  const rstl::ncrc_ptr< const CGameArea > area = mgr.AreaManager()->GetLoadedOrLoadingAreaByAssetId(asset);
  if (area.get() == nullptr || !area->IsFullyLoadedIncludingPromotedContent()) {
    return false;
  }
  const rstl::vector< CObjectId >& neighbors = area->GetNeighborRooms();
  rstl::vector< CObjectId > parents;
  for (const CGameArea* parent = area->GetParentArea(mgr); parent != nullptr && !parent->IsGlobalArea();
       parent = parent->GetParentArea(mgr)) {
    rstl::reserve_by_doubling(parents, ulong(long(parents.size())) + 1, 1);
    parents.push_back(parent->GetAssetId());
  }

  rstl::vector< CObjectId > areas;
  areas.reserve(uint(neighbors.size() + parents.size()));
  areas.insert_into(areas.end(), ulong(long(neighbors.size())), neighbors.begin());
  areas.insert_into(areas.end(), ulong(long(parents.size())), parents.begin());
  for (const CObjectId& id : areas) {
    const rstl::ncrc_ptr< const CGameArea > other = mgr.AreaManager()->GetLoadedOrLoadingAreaByAssetId(id);
    if (other.get() == nullptr || !other->IsFullyLoadedIncludingPromotedContent()) {
      return false;
    }
  }
  return true;
}

bool is_playable_room_type(ERoomType type) { return type == kRT_Room || type == kRT_Room7; }

bool is_ui_room_type(ERoomType type) { return type >= kRT_Ui3 && type <= kRT_Ui5; }

SMetaData::SMetaData()
: mVersion(skMetaDataVersion)
, mRoomType(ERoomType(-1))
, mGameType('I', 'N', 'V', 'L')
, mParentAssetId(CObjectId::Invalid())
, mMemoryBuckets(1)
, mBounds(CAABox::skInvertedBox)
, x38_(true)
, x39_(false)
, x3a_(true)
, mPersistenceStates(rstl::make_ncrc_ptr< TPersistenceStates >())
, mLoadUnits(rstl::make_ncrc_ptr< TLoadUnits >()) {}

rstl::optional_object< SMetaData > get_meta_data_from_stream(CInputStream& in) {
  const ushort version = in.ReadUint16();
  if (version != skMetaDataVersion) {
    return rstl::optional_object< SMetaData >();
  }

  SMetaData meta;
  meta.mVersion = version;
  meta.mRoomType = ERoomType(in.ReadUint16());
  meta.mGameType = CFourCC(in);
  meta.mParentAssetId = CObjectId(in);
  meta.mMemoryBuckets = in.ReadUint16();
  meta.x38_ = in.ReadUint8() != 0;
  meta.x39_ = in.ReadUint8() != 0;
  meta.x3a_ = in.ReadUint8() != 0;

  const int states = in.ReadInt32();
  if (states > 0) {
    meta.mPersistenceStates->reserve(ulong(uint(states)));
    for (ulong i = 0; i < ulong(uint(states)); ++i) {
      const CGuid id(in);
      const rstl::string name(in);
      const CGuid other(in);
      CObjectId asset(gkInvalidAssetId);
      asset = CObjectId(in);
      meta.mPersistenceStates->emplace_back(id, other, asset, name);
      SGameAreaPersistenceState& state = meta.mPersistenceStates->data()[i];
      state.x0_ = in.ReadUint8() != 0;
      state.x1_ = in.ReadUint8() != 0;
      const int variables = in.ReadInt32();
      state.mEnvironmentVars.reserve(ulong(long(variables)));
      for (int j = 0; j < variables; ++j) {
        const rstl::string variable(in);
        const int value = in.ReadInt32();
        state.mEnvironmentVars.push_back(SGameAreaPersistenceStateEnvVar{value, variable});
      }
    }
  }

  meta.mBounds = CAABox(in);
  if (__builtin_fabsf(meta.mBounds.GetVolume()) < 1e-5f) {
    meta.mBounds = CAABox::skInvertedBox;
  }

  const int units = in.ReadInt32();
  if (units > 0) {
    meta.mLoadUnits->reserve(ulong(uint(units)));
    for (int i = 0; i < units; ++i) {
      const CGuid id(in);
      const CGuid variable(in);
      const ushort flags = in.ReadUint16();
      rstl::ncrc_ptr< rstl::vector< uchar > > logic;
      const uint size = in.ReadUint32();
      if (size != 0) {
        logic = rstl::make_ncrc_ptr< rstl::vector< uchar > >();
        logic->resize_uninitialized(size);
        in.ReadBytes(logic->data(), size);
      }
      meta.mLoadUnits->push_back(SScriptLoadUnitMetaData{id, variable, CScriptLoadUnit::TFlags(flags), logic});
    }
  }

  const ushort variables = in.ReadUint16();
  meta.mEnvironmentVars.resize(variables, CEnvironmentVariableManager::SEnvironmentVar());
  for (ulong i = 0; i < variables; ++i) {
    CEnvironmentVariableManager::SEnvironmentVar& variable = meta.mEnvironmentVars[i];
    variable.mId = CGuid(in);
    variable.mName = rstl::string(in);
    in.SkipAhead(in.ReadInt32()); // what it is for
    variable.mValue = variable.mDefault = in.ReadInt32();
    variable.mFlags = in.ReadUint32();
    if (variable.mFlags & CEnvironmentVariableManager::SEnvironmentVar::kF_HasMinimum) {
      variable.mMinimum = in.ReadInt32();
    }
    if (variable.mFlags & CEnvironmentVariableManager::SEnvironmentVar::kF_HasMaximum) {
      variable.mMaximum = in.ReadInt32();
    }
  }

  const int cinematics = in.ReadInt32();
  if (cinematics > 0) {
    meta.mCinematics.reserve(ulong(uint(cinematics)));
    for (int i = 0; i < cinematics; ++i) {
      CObjectId id(gkInvalidAssetId);
      id = CObjectId(in);
      const int number = in.ReadInt32();
      const rstl::string name(in);
      meta.mCinematics.push_back(SCinematic{id, number, name});
    }
  }

  const int size = in.ReadInt32();
  meta.mData.resize_uninitialized(size);
  if (size != 0) {
    in.Get(meta.mData.data(), size, CInputStream::kRA_Advance);
  }
  return rstl::optional_object< SMetaData >(rstl::move(meta));
}

} // namespace NGameArea
