#include "MetroidPrime/CComponentSpatialLookupManager.hpp"

#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "rstl/reserve_by_doubling.hpp"

using NComponentSpatialLookup::CComponentHandle;

CComponentSpatialLookupManager::CComponentSpatialLookupManager(CGameAreaManager& areas)
: mAreaIds(32, kInvalidAreaUniqueId), mAreaStates(32, CComponentSpatialLookup::kAS_Unloaded) {
  mAreaCreatedSlot = areas.ConnectToAreaCreatedSignal(
      TFunctorR< void, CGameArea& >(this, &CComponentSpatialLookupManager::GameAreaCreatedCallback),
      CGameAreaManager::kBCS_Yes);
}

void CComponentSpatialLookupManager::GameAreaCreatedCallback(CGameArea& area) {
  area.AddStateNotificationCallback(
      CGameArea::TStateCallback(this, &CComponentSpatialLookupManager::GameAreaStateChangedCallback));
  mAreaIds[area.GetId().Value()] = area.GetId();
  UpdateAreaState(area);
}

CComponentSpatialLookupManager::~CComponentSpatialLookupManager() {}

rstl::ncrc_ptr< CComponentSpatialLookup >
CComponentSpatialLookupManager::FindOrCreateComponentSpatialLookup(const CGuid& kind) {
  rstl::ncrc_ptr< CComponentSpatialLookup >* lookup = mLookups.find_sorted(kind);
  if (lookup == nullptr) {
    rstl::reserve_by_doubling(mLookups, ulong(long(mLookups.size())) + 1, 1);
    lookup = &mLookups.insert_sorted(kind, rstl::make_ncrc_ptr< CComponentSpatialLookup >());
    for (int i = 0; i < mAreaStates.size(); ++i) {
      if (mAreaStates[i] != CComponentSpatialLookup::kAS_Unloaded) {
        (*lookup)->MarkAreaState(mAreaIds[i], mAreaStates[i]);
      }
    }
  }
  return *lookup;
}

rstl::ncrc_ptr< CComponentSpatialLookup >
CComponentSpatialLookupManager::FindComponentSpatialLookup(const CGuid& kind) const {
  const rstl::ncrc_ptr< CComponentSpatialLookup >* const lookup = mLookups.find_sorted(kind);
  return lookup != nullptr ? *lookup : rstl::ncrc_ptr< CComponentSpatialLookup >();
}

CComponentHandle CComponentSpatialLookupManager::AddComponent(const CGuid& kind, TUniqueId component, TAreaId area,
                                                              const TPrimitiveShapeList* shapes,
                                                              const CTransform4f& xf, const CVector3f& scale) {
  const rstl::ncrc_ptr< CComponentSpatialLookup > lookup = FindOrCreateComponentSpatialLookup(kind);
  lookup->AddComponent(component, area, shapes, xf, scale);
  return CComponentHandle(lookup, component, area);
}

void CComponentSpatialLookupManager::Update(const CStateManager&) {
  for (const rstl::ncrc_ptr< CComponentSpatialLookup >& lookup : mLookups.values()) {
    lookup->Update();
  }
}

void CComponentSpatialLookupManager::Shutdown(CGameAreaManager& areas) {
  for (const TAreaId id : mAreaIds) {
    if (id != kInvalidAreaUniqueId) {
      MarkAreaState(id, CComponentSpatialLookup::kAS_Unloaded);
      const rstl::ncrc_ptr< CGameArea > area = areas.Area(id);
      if (area) {
        OnGameAreaUnloaded(*area);
      }
    }
  }
  mAreaCreatedSlot.reset();
}

void CComponentSpatialLookupManager::MarkAreaState(TAreaId area, CComponentSpatialLookup::EAreaState state) {
  mAreaStates[area.Value()] = state;
  for (const rstl::ncrc_ptr< CComponentSpatialLookup >& lookup : mLookups.values()) {
    lookup->MarkAreaState(area, state);
  }
}

void CComponentSpatialLookupManager::OnGameAreaUnloaded(CGameArea& area) {
  MarkAreaState(area.GetId(), CComponentSpatialLookup::kAS_Unloaded);
  mAreaIds[area.GetId().Value()] = kInvalidAreaUniqueId;
  area.RemoveStateNotificationCallback(
      CGameArea::TStateCallback(this, &CComponentSpatialLookupManager::GameAreaStateChangedCallback));
}

void CComponentSpatialLookupManager::GetComponentsInBounds(const CStateManager&, const CGuid& kind,
                                                           const TPrimitiveShapeList& shapes, const CTransform4f& xf,
                                                           const CVector3f& scale,
                                                           rstl::growable_reserved_vector< TUniqueId, 128 >& out) const {
  if (kind != CGuid::skInvalidGuidBase) {
    const rstl::ncrc_ptr< CComponentSpatialLookup > lookup = FindComponentSpatialLookup(kind);
    if (lookup) {
      lookup->GetComponentsInBounds(shapes, xf, scale, out);
    }
  }
}

void CComponentSpatialLookupManager::GetComponentsInAABox(const CStateManager&, const CGuid& kind, const CAABox& box,
                                                          rstl::growable_reserved_vector< TUniqueId, 128 >& out) const {
  if (kind != CGuid::skInvalidGuidBase) {
    const rstl::ncrc_ptr< CComponentSpatialLookup > lookup = FindComponentSpatialLookup(kind);
    if (lookup) {
      lookup->GetComponentsInAABox(box, out);
    }
  }
}

void CComponentSpatialLookupManager::GetComponentsInBoundsForArea(
    const CStateManager&, const CGuid& kind, const TPrimitiveShapeList& shapes, const CTransform4f& xf,
    const CVector3f& scale, TAreaId area, rstl::growable_reserved_vector< TUniqueId, 128 >& out) const {
  if (kind != CGuid::skInvalidGuidBase) {
    const rstl::ncrc_ptr< CComponentSpatialLookup > lookup = FindComponentSpatialLookup(kind);
    if (lookup) {
      lookup->GetComponentsInBoundsForArea(shapes, xf, scale, area, out);
    }
  }
}

void CComponentSpatialLookupManager::VisitAllComponents(const CGuid& kind, IComponentSpatialVisitorNc& visitor) const {
  if (kind != CGuid::skInvalidGuidBase) {
    const rstl::ncrc_ptr< CComponentSpatialLookup > lookup = FindComponentSpatialLookup(kind);
    if (lookup) {
      lookup->VisitAllComponents(visitor);
    }
  }
}

void CComponentSpatialLookupManager::VisitAllComponentsForArea(const CGuid& kind, TAreaId area,
                                                               IComponentSpatialVisitorNc& visitor) const {
  if (kind != CGuid::skInvalidGuidBase) {
    const rstl::ncrc_ptr< CComponentSpatialLookup > lookup = FindComponentSpatialLookup(kind);
    if (lookup) {
      lookup->VisitAllComponentsForArea(area, visitor);
    }
  }
}

void CComponentSpatialLookupManager::GameAreaStateChangedCallback(CStateManager&, CGameArea& area,
                                                                  const NGameArea::EAreaStateChange) {
  UpdateAreaState(area);
}

void CComponentSpatialLookupManager::UpdateAreaState(CGameArea& area) {
  if (area.IsLoading() || area.IsUnloading()) {
    MarkAreaState(area.GetId(), CComponentSpatialLookup::kAS_Loading);
  } else if (area.IsFullyLoaded()) {
    MarkAreaState(area.GetId(), CComponentSpatialLookup::kAS_Loaded);
  } else if (area.IsUnloaded()) {
    OnGameAreaUnloaded(area);
  }
}

// Not in line in the game.
typedef rstl::key_value_vector< CGuid, rstl::ncrc_ptr< CComponentSpatialLookup > > TLookupsByKind;
template rstl::ncrc_ptr< CComponentSpatialLookup >&
TLookupsByKind::insert_sorted(const CGuid&, rstl::ncrc_ptr< CComponentSpatialLookup >&&);
