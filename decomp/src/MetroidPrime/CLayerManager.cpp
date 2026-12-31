#include "MetroidPrime/CLayerManager.hpp"

#include "Kyoto/Basics/CStopwatch.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaResource.hpp"
#include "MetroidPrime/CLoadUnitManager.hpp"
#include "MetroidPrime/CScriptLayer.hpp"
#include "MetroidPrime/CScriptLoadUnit.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/NGameArea.hpp"
#include "MetroidPrime/NGeneration.hpp"
#include "MetroidPrime/ScriptLoader/NComponentLoader.hpp"
#include "rstl/algorithm.hpp"

static inline bool IsOneOf(const CGuid& id, const rstl::vector< CGuid >& ids) {
  return rstl::find(ids.begin(), ids.end(), id) != ids.end();
}

CLayerManager::CLayerManager() {}

void CLayerManager::ConstructLayers(const CObjectId& area, const CToken& resource) {
  mResource.assign(resource);
  const TLockedToken< CGameAreaResource > loaded(*mResource);
  InternalConstructLayers();
}

void CLayerManager::InternalConstructLayers() {
  const TLockedToken< CGameAreaResource > resource(*mResource);
  const rstl::vector< uchar >& data = resource->mScriptData.GetLayerData();
  const ulong size = long(data.size());
  if (size == 0) {
    return;
  }
  ulong count = 0;
  {
    CMemoryInStream in(data.data(), size);
    while (in.GetReadPosition() < size) {
      const CFormDescriptor form(in);
      ++count;
      in.SkipAhead(form.GetSize());
    }
  }
  mLayers.reserve(count);
  CMemoryInStream in(data.data(), size);
  while (in.GetReadPosition() < size) {
    const CFormDescriptor form(in);
    rstl::single_ptr< CScriptLayer > layer = CScriptLayer::FromStream(in);
    const CGuid& reloadSet = layer->GetReloadSet();
    if (reloadSet != CGuid::skInvalidGuidBase && !IsOneOf(reloadSet, mReloadSets)) {
      mReloadSets.reserve(ulong(long(mReloadSets.size()) * 2 + 1));
      mReloadSets.push_back(reloadSet);
    }
    mLayers.push_back(rstl::move(layer));
  }
}

const CScriptLayer* CLayerManager::GetLayer(const CGuid& id) const {
  for (const rstl::single_ptr< CScriptLayer >& layer : mLayers) {
    if (layer->GetId() == id) {
      return layer.get();
    }
  }
  return nullptr;
}

CScriptLayer* CLayerManager::Layer(const CGuid& id) const { return const_cast< CScriptLayer* >(GetLayer(id)); }

void CLayerManager::GetLayerList(rstl::vector< CGuid >& out) const {
  out.clear();
  out.reserve(uint(mLayers.size()));
  for (rstl::vector< rstl::single_ptr< CScriptLayer > >::const_iterator it = mLayers.begin(); it != mLayers.end();
       ++it) {
    out.push_back((*it)->GetId());
  }
}

void CLayerManager::GetLayersForReloadSets(const TScriptGuids& sets, rstl::vector< CGuid >& out) const {
  out.clear();
  out.reserve(uint(mLayers.size()));
  for (rstl::vector< rstl::single_ptr< CScriptLayer > >::const_iterator it = mLayers.begin(); it != mLayers.end();
       ++it) {
    if (rstl::find(sets.begin(), sets.end(), (*it)->GetReloadSet()) != sets.end()) {
      out.push_back((*it)->GetId());
    }
  }
}

void CLayerManager::GetAllLayersForLoadUnits(const rstl::vector< CGuid >& units, rstl::vector< CGuid >& out) const {
  out.clear();
  out.reserve(uint(mLayers.size()));
  for (rstl::vector< rstl::single_ptr< CScriptLayer > >::const_iterator it = mLayers.begin(); it != mLayers.end();
       ++it) {
    for (const CGuid& unit : (*it)->GetLoadUnits()) {
      if (IsOneOf(unit, units)) {
        out.push_back((*it)->GetId());
        break;
      }
    }
  }
}

// Those that no other load unit needs, whether loaded or on its way.
void CLayerManager::GetLayersToUnloadForUnloadingLoadUnits(const CLoadUnitManager& loadUnits,
                                                           const rstl::vector< CGuid >& units,
                                                           rstl::vector< CGuid >& out) const {
  out.clear();
  out.reserve(uint(mLayers.size()));
  for (rstl::vector< rstl::single_ptr< CScriptLayer > >::const_iterator it = mLayers.begin(); it != mLayers.end();
       ++it) {
    const CScriptLayer& layer = **it;
    bool unloading = false;
    bool stillNeeded = false;
    for (rstl::vector< CGuid, CScriptLayer::allocator >::const_iterator unit = layer.GetLoadUnits().begin();
         unit != layer.GetLoadUnits().end(); ++unit) {
      if (IsOneOf(*unit, units)) {
        unloading = true;
      } else {
        const rstl::ncrc_ptr< CScriptLoadUnit > other = loadUnits.GetLoadUnit(*unit);
        if (other.get() != nullptr) {
          stillNeeded |= other->GetLoadState() != CScriptLoadUnit::kLS_Unloaded;
        }
      }
    }
    if (unloading && !stillNeeded) {
      out.push_back((*it)->GetId());
    }
  }
}

void CLayerManager::LoadLayersIfUnloaded(const CObjectId& area, TIdManager& ids,
                                         const rstl::vector< CGuid >& layers) {
  rstl::vector< CGuid > loaded;
  LoadLayersIfUnloaded_MaxTime(area, ids, layers.begin(), layers.end(), 0.f, loaded);
}

// Without a time it does all of them.
CLayerManager::TGuidIterator CLayerManager::LoadLayersIfUnloaded_MaxTime(const CObjectId& area, TIdManager& ids,
                                                                         const TGuidIterator& first,
                                                                         const TGuidIterator& last, float seconds,
                                                                         rstl::vector< CGuid >& loaded) {
  if (loaded.capacity() == 0) {
    loaded.reserve(ulong(last - first));
  }
  const TLockedToken< CGameAreaResource > resource(*mResource);
  const long start = CStopwatch::Now();
  TGuidIterator it = first;
  while (it != last) {
    CScriptLayer* const layer = Layer(*it);
    if (layer != nullptr && !layer->IsLoaded()) {
      layer->LoadLayer(resource->mScriptData, area,
                       NScriptLoader::ECloneInstanceData(NGameArea::AreaHasMultipleInstances(area)),
                       resource->mScriptData.GetLayerData().data(), ids);
      if (layer->IsConstructed()) {
        loaded.push_back(*it);
      }
    }
    ++it;
    if (seconds > 0.f && CStopwatch::ToSeconds(CStopwatch::Now() - start) >= seconds) {
      break;
    }
  }
  return it;
}

CLayerManager::TGuidIterator CLayerManager::ProcessUnregisteredLayerComponents(CStateManager& mgr, CGameArea& area,
                                                                               const TGuidIterator& first,
                                                                               const TGuidIterator& last,
                                                                               float seconds) {
  const long start = CStopwatch::Now();
  TGuidIterator it = first;
  for (; it != last; ++it) {
    CScriptLayer* const layer = Layer(*it);
    if (layer != nullptr) {
      const float before = seconds - CStopwatch::ToSeconds(CStopwatch::Now() - start);
      if (!layer->ProcessUnregisteredComponents(mgr, area, before)) {
        break;
      }
      // One more is only begun when there is more time than this one took.
      const float left = seconds - CStopwatch::ToSeconds(CStopwatch::Now() - start);
      if (left <= before - left) {
        break;
      }
    }
  }
  return it;
}

void CLayerManager::BuildLoadedEntityList(rstl::vector< TUniqueId >& out, const TGuidIterator& first,
                                          const TGuidIterator& last) {
  ulong count = 0;
  for (TGuidIterator it = first; it != last; ++it) {
    const CScriptLayer* const layer = GetLayer(*it);
    if (layer != nullptr) {
      count += long(layer->GetObjects().size());
    }
  }
  out.clear();
  out.reserve(count);
  for (TGuidIterator it = first; it != last; ++it) {
    const CScriptLayer* const layer = GetLayer(*it);
    if (layer != nullptr) {
      out.insert_into(out.end(), ulong(long(layer->GetObjects().size())), layer->GetObjects().begin());
    }
  }
}

bool CLayerManager::UnloadLayersIfLoaded(CStateManager& mgr, const rstl::vector< CGuid >& layers) {
  // Every object that goes sends messages: the queue must not get too full.
  const int atOnce = mgr.GetShutdownPhase() != CStateManager::kSP_Start ? 300 : 15;
  const int wanted = atOnce + mgr.ObjectManager().GetScriptMsgCount();
  const int most = mgr.ObjectManager().GetMaxPumpedMsgs() * 7 / 8;
  const int limit = wanted < most ? wanted : most;
  for (rstl::vector< CGuid >::const_iterator it = layers.begin(); it != layers.end(); ++it) {
    CScriptLayer* const layer = Layer(*it);
    if (layer != nullptr && layer->IsLoaded()) {
      const uint count = uint(limit - mgr.ObjectManager().GetScriptMsgCount());
      if (!layer->UnloadLayer(mgr, count > 5 ? count : 5)) {
        return false;
      }
    }
  }
  mResource.clear();
  return true;
}

bool CLayerManager::IsGeneratedObject(const CGuid& id) const {
  if (!mResource.valid()) {
    return false;
  }
  const TLockedToken< CGameAreaResource > resource(*mResource);
  const rstl::vector< SGeneratedObjectToLayerPair >& objects = resource->mGeneratedObjects;
  return rstl::binary_find(objects.begin(), objects.end(), id, SSortByObjectIdPredicate()) != objects.end();
}

void CLayerManager::GenerateScriptObject(CStateManager& mgr, CGameArea& area, TUniqueId originator,
                                         const NGeneration::SGenerationInfo& info, const CGuid& id, bool generated,
                                         bool active, TObjects& out) {
  const TLockedToken< CGameAreaResource > resource(*mResource);
  const rstl::vector< SGeneratedObjectToLayerPair >& objects = resource->mGeneratedObjects;
  const rstl::vector< SGeneratedObjectToLayerPair >::const_iterator at =
      rstl::binary_find(objects.begin(), objects.end(), id, SSortByObjectIdPredicate());
  if (at == objects.end()) {
    return;
  }
  const CScriptLayer* const layer = GetLayer(at->mLayer);
  if (layer != nullptr && layer->IsLoaded()) {
    layer->GenerateObject(resource->mScriptData, mgr, area, originator, info, id,
                          resource->mScriptData.GetLayerData().data(), generated, active, out);
  }
}

void CLayerManager::AddOnRequestToLayers(CStateManager& mgr, CGameArea& area, const rstl::vector< CGuid >& layers,
                                         rstl::vector< TUniqueId >& out) {
  rstl::vector< const rstl::vector< TUniqueId, CScriptLayer::allocator >* > made;
  made.reserve(ulong(long(layers.size())));
  rstl::vector< CScriptLayer* > activated;
  activated.reserve(ulong(long(layers.size())));
  const TLockedToken< CGameAreaResource > resource(*mResource);
  ulong count = 0;
  for (rstl::vector< CGuid >::const_iterator it = layers.begin(); it != layers.end(); ++it) {
    CScriptLayer* const layer = Layer(*it);
    if (layer == nullptr) {
      continue;
    }
    const bool constructed = layer->IsConstructed();
    if (!layer->AddActiveRequest(resource->mScriptData, mgr, area, resource->mScriptData.GetLayerData().data())) {
      continue;
    }
    if (constructed) {
      activated.push_back(layer);
    } else if (layer->IsConstructed()) {
      count += long(layer->GetObjects().size());
      made.push_back(&layer->GetObjects());
    }
  }
  for (CScriptLayer* const layer : activated) {
    layer->RefreshEntityActiveState(mgr);
  }
  out.clear();
  out.reserve(count);
  for (const rstl::vector< TUniqueId, CScriptLayer::allocator >* const objects : made) {
    out.insert_into(out.end(), ulong(long(objects->size())), objects->begin());
  }
}

void CLayerManager::AddOffRequestToLayers(CStateManager& mgr, const rstl::vector< CGuid >& layers) {
  rstl::vector< CScriptLayer* > changed;
  changed.reserve(ulong(long(layers.size())));
  for (rstl::vector< CGuid >::const_iterator it = layers.begin(); it != layers.end(); ++it) {
    CScriptLayer* const layer = Layer(*it);
    if (layer != nullptr && layer->RemoveActiveRequest(mgr) && layer->IsConstructed()) {
      changed.push_back(layer);
    }
  }
  for (CScriptLayer* const layer : changed) {
    layer->RefreshEntityActiveState(mgr);
  }
}

void CLayerManager::NotifyAreaActiveStateChanged(CStateManager& mgr, bool active) {
  for (rstl::vector< rstl::single_ptr< CScriptLayer > >::iterator it = mLayers.begin(); it != mLayers.end(); ++it) {
    if ((*it)->IsLoaded()) {
      (*it)->NotifyAreaActiveStateChanged(mgr, active);
    }
  }
}

bool CLayerManager::SSortByObjectIdPredicate::operator()(const CGuid& id,
                                                         const SGeneratedObjectToLayerPair& pair) const {
  return id < pair.mObject;
}

bool CLayerManager::SSortByObjectIdPredicate::operator()(const SGeneratedObjectToLayerPair& pair,
                                                         const CGuid& id) const {
  return pair.mObject < id;
}
