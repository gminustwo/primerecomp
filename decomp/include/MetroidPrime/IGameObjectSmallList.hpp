#pragma once

#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGameObjectComponent;
class CStateManagerObject;
class ISlot;
template < typename R, typename... Args >
class TFunctorR;

// The names of the values are guesses, after the lists' own names.
namespace NGameObjectList {
enum EGameObjectSmallList {
  kSL_Entities,
  kSL_Touchables,
  kSL_LiquidVolumes,
  kSL_WaterRenderVolumes,
  kSL_RoomControllers,
  kSL_RoomPreloaders,
  kSL_OrbitTargets,
  kSL_Creatures,
  kSL_AiTargets,
  kSL_WanderPoints,
  kSL_ModCons,
  kSL_Projectiles,
  kSL_PlayerEventListeners,
  kSL_FlowPaths,
  kSL_CreatureContextInteractions,
  kSL_CoverPoints,
  kSL_FleePoints,
  kSL_SniperPoints,
  kSL_AttackManagers,
  kSL_PointsOfInterest,
  kSL_DockDoors,
  kSL_CollisionProbes,
  kSL_Count
};
enum EQualification { kQ_Fixed, kQ_CanChange };
enum EUpdate { kU_AlsoRemove, kU_OnlyAdd };
} // namespace NGameObjectList

// The components of one kind in an area; see CGameObjectSmallList.
class IGameObjectSmallList {
public:
  virtual ~IGameObjectSmallList() {}
  virtual bool GetObjectsCanChangeQualification() const = 0;
  virtual ulong Size() const = 0;
  virtual bool Empty() const = 0;
  virtual void Clear() = 0;
  virtual void AddObject(const CStateManagerObject& objects, CGameObjectComponent& component, bool b) = 0;
  virtual void RemoveObject(CGameObjectComponent& component) = 0;
  virtual void UpdateObjectInList(const CStateManagerObject& objects, CGameObjectComponent& component,
                                  NGameObjectList::EUpdate update) = 0;
  // Whether it belongs in the list as it is now.
  virtual bool IsQualified(const CStateManagerObject& objects, const CGameObjectComponent& component) const = 0;
  virtual bool IsObjectInList(const CGameObjectComponent* component) const = 0;
  virtual rstl::single_ptr< ISlot >
  AddObjectDeletedCallback(TFunctorR< void, CGameObjectComponent& > callback) = 0;
};

typedef rstl::vector< rstl::ncrc_ptr< IGameObjectSmallList > > TGameObjectSmallLists; // one for each area, or of an area
