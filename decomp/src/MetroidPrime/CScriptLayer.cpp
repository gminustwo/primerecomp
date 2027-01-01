#include "MetroidPrime/CScriptLayer.hpp"

#include "Kyoto/Basics/CStopwatch.hpp"
#include "Kyoto/Streams/CChunkDescriptor.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/NGeneration.hpp"
#include "MetroidPrime/ScriptLoader/NComponentLoader.hpp"

static const NScriptMsg::EScriptAction skLayerChanged = {'LACT'};
static const NScriptMsg::EScriptEvent skNoEvent = {0};

static const ulong skComponentSize = 12; // of one in the layer's data

CScriptLayer::CScriptLayer(rstl::owned_memory_arena_allocator&& memory, const CGuid& id, TGeneratedData&& generated,
                           ushort objects, const SDataInfo& data, rstl::vector< CGuid, allocator >&& loadUnits,
                           const CGuid& reloadSet, EResetOnActivation reset)
: mMemory(rstl::move(memory))
, mId(id)
, mGeneratedData(rstl::move(generated))
, mData(data)
, mObjects(allocator(&mMemory))
, mLoadUnits(rstl::move(loadUnits))
, mReloadSet(reloadSet)
, mResetOnActivation(reset == kROA_Yes)
, mActiveRequests(0)
, mLoaded(false)
, mConstructed(false)
, mEverConstructed(false)
, mUnloading(false)
, mAreaActive(true)
, mObjectsLeft(mObjects.data() + mObjects.size())
, mGeneratedLeft(mGeneratedData.keys().data() + mGeneratedData.size())
, mNextUnregistered(0) {
  mObjects.reserve(objects);
}

bool CScriptLayer::IsLoaded() const { return mLoaded; }

void CScriptLayer::LoadLayer(const CScriptDataCache& cache, const CObjectId& area,
                             NScriptLoader::ECloneInstanceData clone, const uchar* data, TIdManager& ids) {
  if (!mResetOnActivation || IsActive()) {
    ConstructScriptObjectsIfNecessary(cache, area, clone, data, ids, mUnregistered);
  }
  mLoaded = true;
}

bool CScriptLayer::IsActive() const { return mActiveRequests != 0 && mAreaActive; }

void CScriptLayer::ConstructScriptObjectsIfNecessary(const CScriptDataCache& cache, const CObjectId& area,
                                                     NScriptLoader::ECloneInstanceData clone, const uchar* data,
                                                     TIdManager& ids, TObjects& out) {
  if (data != nullptr && !mConstructed) {
    CMemoryInStream in(data + mData.mStart, mData.mSize);
    const CChunkDescriptor chunk(in);
    NScriptLoader::ConstructComponentFromStream(cache, area, ids, in, chunk.GetSize() / skComponentSize, clone,
                                                SGOComponentInfo::kAOC_Yes, out);
    mConstructed = true;
    mEverConstructed = true;
  }
}

// Whether it's done; at most the given number of objects goes each time.
bool CScriptLayer::UnloadLayer(CStateManager& mgr, uint most) {
  if (!mLoaded) {
    return true;
  }
  if (!mUnloading) {
    mUnloading = true;
    ResetDestructionProgressionMarkers();
  }
  if (DestructScriptObjects(mgr, most)) {
    mUnloading = false;
    mLoaded = false;
  }
  return !mLoaded;
}

void CScriptLayer::ResetDestructionProgressionMarkers() {
  mObjectsLeft = mObjects.data();
  mGeneratedLeft = mGeneratedData.keys().data();
}

bool CScriptLayer::DestructScriptObjects(CStateManager& mgr, uint most) {
  if (!mConstructed) {
    return true;
  }
  const uint count = rstl::min_val(uint(mObjects.data() + mObjects.size() - mObjectsLeft), most);
  const TUniqueId* const last = mObjectsLeft + count;
  for (const TUniqueId* it = mObjectsLeft; it != last; ++it) {
    mgr.ObjectManager().DeleteComponentRequest(*it);
  }
  mObjectsLeft = last;
  uint left = most - count;
  while (left != 0 && mGeneratedLeft != mGeneratedData.keys().data() + mGeneratedData.size()) {
    const CUniqueIdEnumerator::TRange objects = mgr.ObjectManager().GetUniqueIdListForEditorId(*mGeneratedLeft);
    uint all = 0;
    for (TEditorIdMap::const_iterator it = objects.first; it != objects.second; ++it) {
      ++all;
    }
    const uint now = rstl::min_val(all, left);
    uint i = now;
    for (TEditorIdMap::const_iterator it = objects.first; i != 0 && it != objects.second; ++it, --i) {
      mgr.ObjectManager().DeleteComponentRequest(it->second);
    }
    if (all <= left) {
      ++mGeneratedLeft;
    }
    left -= now;
  }
  if (mGeneratedLeft == mGeneratedData.keys().data() + mGeneratedData.size() &&
      mObjectsLeft == mObjects.data() + mObjects.size()) {
    mObjects.clear();
    mConstructed = false;
  }
  return !mConstructed;
}

// Makes one of the objects that don't come with the layer. The last of its components is the entity.
void CScriptLayer::GenerateObject(const CScriptDataCache& cache, CStateManager& mgr, CGameArea& area, TUniqueId id,
                                  const NGeneration::SGenerationInfo& generation, const CGuid& object,
                                  const uchar* data, bool generated, bool active, TObjects& out) const {
  if (!IsActive()) {
    return;
  }
  const SDataInfo* const info = mGeneratedData.find_sorted(object);
  if (info == nullptr) {
    return;
  }
  {
    CMemoryInStream in(data + info->mStart, info->mSize);
    const CChunkDescriptor chunk(in);
    const CGuid own(in);
    const ushort count = in.ReadUint16();
    NScriptLoader::ConstructComponentFromStream(cache, area.GetAssetId(), mgr.ObjectManager().IdManager(), in, count,
                                                NScriptLoader::kCID_Yes,
                                                SGOComponentInfo::EActiveOnConstruction(active), out);
  }
  if (out.size() == 0) {
    return;
  }
  NGOCUtils::remap_connections_to_uniqueIds(out, generation.mMode);
  for (int i = 0; i < out.size() - 1; ++i) {
    mgr.ObjectManager().RegisterComponent(*out[i]);
  }
  mgr.ObjectManager().RegisterGeneratedEntity(mgr, *CEntityGOC::CastToPtr(out[out.size() - 1]), area, this, id,
                                              generation, generated);
}

bool CScriptLayer::IsConstructed() const { return mConstructed; }

// Whether it wasn't active before.
bool CScriptLayer::AddActiveRequest(const CScriptDataCache& cache, CStateManager& mgr, CGameArea& area,
                                    const uchar* data) {
  const bool wasActive = IsActive();
  ++mActiveRequests;
  if (wasActive) {
    return false;
  }
  if (!mLoaded) {
    return true;
  }
  if (mResetOnActivation) {
    TObjects made;
    ConstructScriptObjectsIfNecessary(cache, area.GetAssetId(), NScriptLoader::kCID_No, data,
                                      mgr.ObjectManager().IdManager(), made);
    for (CGameObjectComponent* component : made) {
      CEntityGOC* const entity = CEntityGOC::CastToPtr(component);
      if (entity != nullptr) {
        mgr.ObjectManager().RegisterAreaEntity(mgr, *entity, area, this);
        mObjects.push_back(component->GetUniqueId());
      } else {
        mgr.ObjectManager().RegisterComponent(*component);
      }
    }
  } else {
    NotifyActiveStateChange(mgr, kNEA_No);
  }
  return true;
}

void CScriptLayer::NotifyActiveStateChange(CStateManager& mgr, ENotifyEntityActivationStateChanged notify) {
  if (!mLoaded) {
    return;
  }
  const bool active = IsActive();
  for (const TUniqueId& id : mObjects) {
    CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(id);
    if (component != nullptr && component->EntityGOC() != nullptr) {
      CEntityGOC& entity = *component->EntityGOC();
      entity.SetLayerActive(mgr.ObjectManager(), active);
      if (notify == kNEA_Yes) {
        entity.OnActivationStateChange(mgr, CScriptMsg::Invalid());
      }
    }
  }
  for (const CGuid& object : mGeneratedData.keys()) {
    const CUniqueIdEnumerator::TRange made = mgr.ObjectManager().GetUniqueIdListForEditorId(object);
    for (TEditorIdMap::const_iterator it = made.first; it != made.second; ++it) {
      CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(it->second);
      if (component != nullptr && component->EntityGOC() != nullptr) {
        CEntityGOC& entity = *component->EntityGOC();
        entity.SetLayerActive(mgr.ObjectManager(), active);
        if (notify == kNEA_Yes) {
          entity.OnActivationStateChange(mgr, CScriptMsg::Invalid());
        }
      }
    }
  }
}

// Whether it isn't active any more.
bool CScriptLayer::RemoveActiveRequest(CStateManager& mgr) {
  --mActiveRequests;
  if (IsActive()) {
    return false;
  }
  if (mResetOnActivation) {
    ResetDestructionProgressionMarkers();
    DestructScriptObjects(mgr, uint(-1));
  } else {
    NotifyActiveStateChange(mgr, kNEA_No);
  }
  return true;
}

// Tells the objects of a layer that was just turned on or off.
void CScriptLayer::RefreshEntityActiveState(CStateManager& mgr) {
  for (const TUniqueId& id : mObjects) {
    CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(id);
    if (component != nullptr && component->EntityGOC() != nullptr) {
      component->EntityGOC()->OnActivationStateChange(
          mgr, CScriptMsg::Create(skLayerChanged, kInvalidUniqueId, id, rstl::rc_ptr< const SLdrActionPayload >(),
                                  skNoEvent));
    }
  }
  for (const CGuid& object : mGeneratedData.keys()) {
    const CUniqueIdEnumerator::TRange made = mgr.ObjectManager().GetUniqueIdListForEditorId(object);
    for (TEditorIdMap::const_iterator it = made.first; it != made.second; ++it) {
      const TUniqueId id = it->second;
      CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(id);
      if (component != nullptr && component->EntityGOC() != nullptr) {
        component->EntityGOC()->OnActivationStateChange(
            mgr, CScriptMsg::Create(skLayerChanged, kInvalidUniqueId, id, rstl::rc_ptr< const SLdrActionPayload >(),
                                    skNoEvent));
      }
    }
  }
}

// Whether all that were made are in the game now.
bool CScriptLayer::ProcessUnregisteredComponents(CStateManager& mgr, CGameArea& area, float seconds) {
  const long start = CStopwatch::Now();
  if (mUnregistered.size() == 0) {
    return true;
  }
  do {
    CGameObjectComponent& component = *mUnregistered[mNextUnregistered];
    CEntityGOC* const entity = CEntityGOC::CastToPtr(&component);
    if (entity != nullptr) {
      mgr.ObjectManager().RegisterAreaEntity(mgr, *entity, area, this);
      mObjects.push_back(component.GetUniqueId());
    } else {
      mgr.ObjectManager().RegisterComponent(component);
    }
    ++mNextUnregistered;
  } while (mNextUnregistered < mUnregistered.size() &&
           CStopwatch::ToSeconds(CStopwatch::Now() - start) <= seconds);
  if (mNextUnregistered < mUnregistered.size()) {
    return false;
  }
  mUnregistered.clear();
  mNextUnregistered = 0;
  return true;
}

void CScriptLayer::NotifyAreaActiveStateChanged(CStateManager& mgr, bool active) {
  if (mAreaActive != active) {
    mAreaActive = active;
    NotifyActiveStateChange(mgr, kNEA_Yes);
  }
}

// Only where each of them is.
void CScriptLayer::ParseGeneratedData(ushort count, CInputStream& in, ulong size, TGeneratedData& out) {
  out.keys().clear();
  out.values().clear();
  out.reserve(count);
  for (uint i = 0; i < count; ++i) {
    SDataInfo info;
    info.mStart = in.GetReadPosition();
    const CChunkDescriptor chunk(in);
    const CGuid id(in);
    info.mSize = chunk.GetWholeSize();
    out.keys().push_back(id);
    out.values().push_back(info);
    in.SkipAhead(info.mStart + info.mSize - in.GetReadPosition());
  }
}

rstl::single_ptr< CScriptLayer > CScriptLayer::FromStream(CInputStream& in) {
  const CChunkDescriptor chunk(in);
  in.SkipAhead(in.ReadInt32()); // its name
  const CGuid id(in);
  const ushort objects = in.ReadUint16();
  const ushort generated = in.ReadUint16();
  const ushort loadUnitCount = in.ReadUint16();
  const rstl::memory_description room = rstl::calc_memory_size(
      {rstl::memory_description::of< CGuid >(loadUnitCount), rstl::memory_description::of< CGuid >(generated),
       rstl::memory_description::of< SDataInfo >(generated), rstl::memory_description::of< TUniqueId >(objects)});
  rstl::owned_memory_arena_allocator memory;
  if (room.mSize != 0) {
    memory = rstl::owned_memory_arena_allocator(room);
  }
  rstl::vector< CGuid, allocator > loadUnits((allocator(&memory)));
  loadUnits.reserve(loadUnitCount);
  for (uint i = 0; i < loadUnitCount; ++i) {
    loadUnits.push_back(CGuid(in));
  }
  const CGuid reloadSet(in);
  const bool reset = in.ReadUint8() != 0;
  const CFormDescriptor generatedForm(in);
  TGeneratedData generatedData((allocator(&memory)));
  ParseGeneratedData(generated, in, generatedForm.GetSize(), generatedData);
  const CFormDescriptor form(in);
  const SDataInfo data = {in.GetReadPosition(), form.GetSize()};
  in.SkipAhead(form.GetSize());
  return rstl::single_ptr< CScriptLayer >(NEW CScriptLayer(rstl::move(memory), id, rstl::move(generatedData), objects,
                                                           data, rstl::move(loadUnits), reloadSet,
                                                           EResetOnActivation(reset)));
}
