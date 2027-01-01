#pragma once

#include "Kyoto/CGuid.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/CComponentSpatialLookup.hpp"
#include "MetroidPrime/NComponentSpatialLookup.hpp"
#include "MetroidPrime/TPrimitiveShapeList.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/key_value_vector.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"

class CAABox;
class CGameArea;
class CGameAreaManager;
class CStateManager;
class CTransform4f;
class CVector3f;

namespace NGameArea {
enum EAreaStateChange : int;
}

class IComponentSpatialVisitorNc {
public:
  virtual ~IComponentSpatialVisitorNc() {}
  virtual void Visit(TUniqueId id) = 0;
};

// Finds components of a kind by where they are.
class CComponentSpatialLookupManager {
public:
  CComponentSpatialLookupManager(CGameAreaManager& areas);
  ~CComponentSpatialLookupManager();

  void Update(const CStateManager& mgr);
  void Shutdown(CGameAreaManager& areas);
  void GetComponentsInBounds(const CStateManager& mgr, const CGuid& kind,
                             const TPrimitiveShapeList& shapes, const CTransform4f& xf, const CVector3f& scale, rstl::growable_reserved_vector< TUniqueId, 128 >& out) const;
  NComponentSpatialLookup::CComponentHandle
  AddComponent(const CGuid& kind, TUniqueId component, TAreaId area,
               const TPrimitiveShapeList* shapes, const CTransform4f& xf, const CVector3f& scale);
  void GetComponentsInBoundsForArea(const CStateManager& mgr, const CGuid& kind, const TPrimitiveShapeList& shapes,
                                    const CTransform4f& xf, const CVector3f& scale, TAreaId area,
                                    rstl::growable_reserved_vector< TUniqueId, 128 >& out) const;
  void VisitAllComponents(const CGuid& kind, IComponentSpatialVisitorNc& visitor) const;
  void VisitAllComponentsForArea(const CGuid& kind, TAreaId area, IComponentSpatialVisitorNc& visitor) const;
  void GetComponentsInAABox(const CStateManager& mgr, const CGuid& kind, const CAABox& box,
                            rstl::growable_reserved_vector< TUniqueId, 128 >& out) const;

private:
  rstl::ncrc_ptr< CComponentSpatialLookup > FindOrCreateComponentSpatialLookup(const CGuid& kind);
  rstl::ncrc_ptr< CComponentSpatialLookup > FindComponentSpatialLookup(const CGuid& kind) const;
  void GameAreaCreatedCallback(CGameArea& area);
  void GameAreaStateChangedCallback(CStateManager& mgr, CGameArea& area, const NGameArea::EAreaStateChange change);
  void OnGameAreaUnloaded(CGameArea& area);
  void UpdateAreaState(CGameArea& area);
  void MarkAreaState(TAreaId area, CComponentSpatialLookup::EAreaState state);

  // The names are guesses.
  rstl::key_value_vector< CGuid, rstl::ncrc_ptr< CComponentSpatialLookup > > mLookups; // by kind
  rstl::reserved_vector< TAreaId, 32 > mAreaIds;
  rstl::reserved_vector< CComponentSpatialLookup::EAreaState, 32 > mAreaStates;
  rstl::single_ptr< ISlot > mAreaCreatedSlot;
};
CHECK_SIZEOF(CComponentSpatialLookupManager, 0x138);
