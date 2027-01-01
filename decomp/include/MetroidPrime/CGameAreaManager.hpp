#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/PathFinding/CPFAreaManager.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/reserved_list.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CDataEnumValue;
class CGameObjectComponent;
class CSpecialCaseTouchVisitor;
class CStateManager;
template < typename T, typename... Args >
class TGOCSlotHandleMemFun;

// The areas of the running game: the one the player is in and those around it, up to 32 of each state.
class CGameAreaManager {
public:
  enum EIgnorePreloaded { kIP_No, kIP_Yes };
  enum EBroadcastCurrentState { kBCS_No, kBCS_Yes };

  typedef TGOCSlotHandleMemFun< CGameObjectComponent, CStateManager&, const float > TThinkSlot;
  typedef TGOCSlotHandleMemFun< CGameObjectComponent, const CStateManager&, const float > TEffectSlot;
  typedef rstl::enum_bit_field< NGameArea::ERoomType, uint, NGameArea::kRT_Max > TRoomTypes;
  typedef rstl::reserved_list< rstl::ncrc_ptr< CGameArea >, 32 > TAreas;
  typedef TFunctorR< void, CStateManager&, CGameArea& > TBeginLoadingCallback;

  static const int skMaxConcurrentLoads;

  CGameAreaManager();
  ~CGameAreaManager();

  // Null when there is no such area. An area is in one of three lists: loaded, loading or unloading.
  rstl::ncrc_ptr< const CGameArea > GetArea(const TAreaId& area) const;
  rstl::ncrc_ptr< CGameArea > Area(const TAreaId& area);
  rstl::ncrc_ptr< const CGameArea > GetAreaByAssetId(const CObjectId& asset) const;
  rstl::ncrc_ptr< const CGameArea > GetLoadedAreaByAssetId(const CObjectId& asset) const;
  rstl::ncrc_ptr< const CGameArea > GetLoadingAreaByAssetId(const CObjectId& asset) const;
  rstl::ncrc_ptr< const CGameArea > GetUnloadingAreaByAssetId(const CObjectId& asset) const;
  rstl::ncrc_ptr< const CGameArea > GetLoadedOrLoadingAreaByAssetId(const CObjectId& asset) const;
  rstl::ncrc_ptr< CGameArea > AreaByAssetId(const CObjectId& asset);
  rstl::ncrc_ptr< CGameArea > LoadedAreaByAssetId(const CObjectId& asset);
  rstl::ncrc_ptr< CGameArea > LoadingAreaByAssetId(const CObjectId& asset);
  rstl::ncrc_ptr< CGameArea > UnloadingAreaByAssetId(const CObjectId& asset);

  // The one the player is in.
  void SetCurrentArea(CStateManager& mgr, const TAreaId& area);
  rstl::ncrc_ptr< const CGameArea > GetCurrentArea() const;
  rstl::ncrc_ptr< CGameArea > CurrentArea();
  TAreaId GetCurrentAreaId() const;
  const CObjectId& GetCurrentAreaAssetId() const;
  bool IsOrParentOfCurrentAreaAssetId(const CObjectId& asset) const;
  bool IsOrParentOfComparisonAreaAssetId(const CObjectId& asset, const CObjectId& comparison) const;
  // Whether a door between the two is open; one of them has to be the current one.
  bool IsAreaConnectionOpen(const CStateManager& mgr, TAreaId a, TAreaId b) const;

  bool CanLoadArea(const CObjectId& asset) const;
  TAreaId BeginAreaLoad(const CObjectId& asset, EAreaLoadType type);
  void BeginAreaUnload(const TAreaId& area);
  void BeginUnloadAreasByType(const TRoomTypes& types, const rstl::growable_reserved_vector< CObjectId, 4 >& except,
                              EIgnorePreloaded ignore);
  void BeginUnloadAllPreloadedAreas();
  void ReloadAreaIfStateChanged(CStateManager& mgr, const CObjectId& asset);
  void UpdateAreaLoading(CStateManager& mgr, float dt);
  bool UpdateLoadedAreaList(CStateManager& mgr);
  bool UpdateAreaUnloading(CStateManager& mgr, float dt);  // whether any is left
  bool UpdateAllAreasUnload(CStateManager& mgr, float dt); // whether any area is left

  bool IsAreaAndNeighborAreaLoaded(const TAreaId& area) const;
  bool HasAnyActiveChildAreas(const CObjectId& area) const;
  bool HasAnyActiveAreasByType(const TRoomTypes& types, EIgnorePreloaded ignore) const;
  bool HasAnyLoadingAreaByType(TRoomTypes types) const;
  bool HasAnyUnloadingAreasByType(TRoomTypes types) const;
  TUniqueId GetFirstEntityUniqueIdForDataEnum(const CDataEnumValue& value) const;

  void AddBeginAreaLoadingCallback(const CObjectId& asset, const TBeginLoadingCallback& callback);
  void RemoveBeginAreaLoadingCallback(const CObjectId& asset, const TBeginLoadingCallback& callback);
  void NotifyBeginAreaLoading(CStateManager& mgr, const CObjectId& asset, TAreaId area);
  rstl::single_ptr< ISlot > ConnectToAreaCreatedSignal(TFunctorR< void, CGameArea& > callback,
                                                       EBroadcastCurrentState broadcast);
  rstl::single_ptr< ISlot > ConnectToCurrentAreaChangedSignal(TFunctorR< void, CStateManager& > callback);
  rstl::single_ptr< ISlot >
  ConnectPathFindAreaUnloaded(const TFunctorR< void, CStateManager&, const CPFArea& >& callback);
  void RemovePathFindArea(CStateManager& mgr, int area);
  void SetRandomSeed(uint seed);

  void ForEachArea_BeginFrame(CStateManager& mgr, float dt);
  void ForEachArea_BeforeThink(CStateManager& mgr, float dt);
  void ForEachArea_Think(CStateManager& mgr, float dt);
  void ForEachArea_Think_Composed(
      CStateManager& mgr, float dt, const TFunctorR< void, const TThinkSlot&, CStateManager&, const float >& callback);
  void ForEachArea_AfterThink(CStateManager& mgr, float dt);
  void ForEachArea_BeforePhysics(CStateManager& mgr, float dt);
  void ForEachArea_UpdatePhysics(CStateManager& mgr, float dt);
  void ForEachArea_AfterPhysics(CStateManager& mgr, float dt);
  void ForEachArea_SpecialCaseTouch(CStateManager& mgr, CSpecialCaseTouchVisitor& visitor);
  void ForEachArea_BeforeTouch(CStateManager& mgr);
  void ForEachArea_AfterTouch(CStateManager& mgr);
  void ForEachArea_CinematicStarted(CStateManager& mgr);
  void ForEachArea_BeforeUpdateDisplayManager(CStateManager& mgr, float dt);
  void ForEachArea_AfterUpdateDisplayManager(CStateManager& mgr, float dt);
  void ForEachArea_UpdateEffects(
      const CStateManager& mgr, float dt,
      const TFunctorR< void, const TEffectSlot&, const CStateManager&, const float >& callback);
  void ForEachArea_BeforeUpdateRenderState(CStateManager& mgr);
  void ForEachArea_UpdateRenderState(const CStateManager& mgr);
  void ForEachArea_UpdateEffectsManager(CStateManager& mgr, float dt);
  void ForEachArea_UpdateDecalManager(CStateManager& mgr, float dt);
  void ForEachArea_SetInventoryCallback(CStateManager& mgr, const CDataEnumValue& item, float before, float after);
  void ForEachArea_SetInventoryCapacityCallback(CStateManager& mgr, const CDataEnumValue& item, float before,
                                                float after);

  // The game inlines these; the names are guesses.
  inline const TAreas& GetLoadedAreas() const { return mLoadedAreas; }
  inline CPFAreaManager& PathFindAreaManager() { return mPathFindAreas; }
  inline int GetLastAreaLoadedFrame() const { return mLastAreaLoadedFrame; }

private:
  // Told when an area begins to load.
  struct SBeginLoadingCallbacks {
    CObjectId mAsset;
    rstl::vector< TBeginLoadingCallback > mCallbacks;
  };

  rstl::ncrc_ptr< const CGameArea > GetAreaFromListByAssetId(const TAreas& areas, const CObjectId& asset) const;
  rstl::ncrc_ptr< CGameArea > AreaFromListByAssetId(TAreas& areas, const CObjectId& asset);
  rstl::ncrc_ptr< const CGameArea > GetAreaFromListByAreaId(const TAreas& areas, TAreaId area) const;
  TAreaId AllocateAreaUniqueId();
  void DeallocateAreaUniqueId(TAreaId area);
  void UpdateAreaLoadingPriorities(CStateManager& mgr);

  static const int skMaxAreas = 32;

  rstl::ncrc_ptr< CGameArea > mCurrentArea;
  TAreas mLoadedAreas;
  TAreas mLoadingAreas; // the first ones first
  TAreas mUnloadingAreas;
  ushort mVersions[skMaxAreas]; // the ids, like CValueVersionIdManagerProxy's
  ushort mNextFree[skMaxAreas];
  ushort mFirstFree;
  ushort mLastFree;
  rstl::vector< SBeginLoadingCallbacks > mBeginLoadingCallbacks;
  CRandom16 mRandom;       // seeds each area's
  int mLastAreaLoadedFrame; // the frame's number; nothing here reads it
  CPFAreaManager mPathFindAreas;
  TSignalR< void, CStateManager&, const CPFArea& > mPathFindAreaUnloaded;
  TSignalR< void, CGameArea& > mAreaCreated;
  TSignalR< void, CStateManager& > mCurrentAreaChanged;

  friend struct SGameAreaManagerLayout;
};
CHECK_SIZEOF(CGameAreaManager, 0x10e8);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SGameAreaManagerLayout {
  CHECK_OFFSETOF(CGameAreaManager, mLoadedAreas, 0x10);
  CHECK_OFFSETOF(CGameAreaManager, mLoadingAreas, 0x548);
  CHECK_OFFSETOF(CGameAreaManager, mUnloadingAreas, 0xa80);
  CHECK_OFFSETOF(CGameAreaManager, mVersions, 0xfb8);
  CHECK_OFFSETOF(CGameAreaManager, mFirstFree, 0x1038);
  CHECK_OFFSETOF(CGameAreaManager, mBeginLoadingCallbacks, 0x1040);
  CHECK_OFFSETOF(CGameAreaManager, mPathFindAreas, 0x1058);
  CHECK_OFFSETOF(CGameAreaManager, mPathFindAreaUnloaded, 0x1070);
  CHECK_OFFSETOF(CGameAreaManager, mCurrentAreaChanged, 0x10c0);
};
#pragma clang diagnostic pop
