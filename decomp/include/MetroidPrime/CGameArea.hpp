#pragma once

#include "Kyoto/CGuid.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CGameAreaBakedLightingManager.hpp"
#include "MetroidPrime/CGameAreaDecalManager.hpp"
#include "MetroidPrime/CGameAreaDockManager.hpp"
#include "MetroidPrime/CGameAreaInstanceState.hpp"
#include "MetroidPrime/CLayerManager.hpp"
#include "MetroidPrime/CLoadUnitManager.hpp"
#include "MetroidPrime/CPerformanceGroupManager.hpp"
#include "MetroidPrime/CScriptMsgQueue.hpp"
#include "MetroidPrime/IGameObjectSmallList.hpp"
#include "MetroidPrime/SGameAreaCacheData.hpp"
#include "MetroidPrime/SGameAreaHeader.hpp"
#include "MetroidPrime/SGameAreaSignals.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/blocked_queue.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/list.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAreaGameLogicMP1;
class CDataEnumValue;
class CEffectsManager;
class CEntityGOC;
class CGameAreaLoader;
class CGameAreaObject;
class CGameAreaResource;
class CGameAreaUnloader;
class CGameObjectComponent;
class CPFArea;
class CSceneProxy;
class CScriptMsg;
class CStateManager;
class IAreaGameLogic;

namespace NGameArea {
enum EAreaStateChange : int;
} // namespace NGameArea
namespace NGeneration {
struct SGenerateOptions;
} // namespace NGeneration
namespace NScriptMsg {
struct SOriginator;
} // namespace NScriptMsg

// A part of a level: a room, or something that rooms are in. Loads and unloads itself bit by bit, and has everything
// that comes and goes with it. The names of the fields and of the enums' values are guesses.
enum EAreaLoadType { kALT_Preload, kALT_Load }; // names are guesses

class CGameArea {
public:
  enum EAreaActiveState { kAAS_Active, kAAS_Inactive };
  enum ELoadResult { kLR_Busy, kLR_Canceled, kLR_Preloaded, kLR_Loaded };

  typedef TFrameSignal TUpdateSignal;
  typedef TFunctorR< void, CStateManager&, CGameArea&, const NGameArea::EAreaStateChange > TStateCallback;
  typedef TFunctorR< void, CStateManager& > TManagerCallback;
  typedef TFunctorR< bool, CStateManager&, const float > TLoadRequestCallback;
  typedef TFunctorR< void, CStateManager&, const NGeneration::SGenerateOptions&,
                     const rstl::memory_array< const TUniqueId >& >
      TGeneratedCallback;
  typedef rstl::growable_reserved_vector< TUniqueId, 32 > TIds;
  typedef TFunctorR< void, CStateManager&, const TIds& > TEntitiesGeneratedCallback;
  typedef TFunctorR< void, CStateManager&, const CGuid&, const int, const int, const NScriptMsg::SOriginator& >
      TEnvironmentVarChangedCallback;
  typedef TFunctorR< void, CStateManager&, const CGuid&, const NScriptMsg::SOriginator& > TEnvironmentVarPingedCallback;
  typedef TFunctorR< void, CStateManager&, const CDataEnumValue&, const NScriptMsg::SOriginator& >
      TDataEnumPingedCallback;
  typedef CLayerManager::TScriptGuids TScriptGuids;
  typedef CLayerManager::TObjects TObjects;
  typedef rstl::growable_reserved_vector< CTransform4f, 16 > TTransforms;

  CGameArea(const TAreaId& id, const CObjectId& asset, uint seed);
  ~CGameArea();

  // Loading and unloading.
  void SetUnloadWhenLoadComplete(bool unload);
  bool GetUnloadWhenLoadComplete() const;
  void SetLoadWhenUnloadingComplete(bool load);
  bool GetLoadWhenUnloadComplete() const;
  void SetPreloadWhenUnloadingComplete(bool preload);
  bool GetPreloadWhenUnloadComplete() const;
  ELoadResult LoadAreaAsync(CStateManager& mgr, float dt, int& budget);
  bool UnloadAreaAsync(CStateManager& mgr, float dt); // whether it is done
  void NotifyBeginUnload();
  void FinishAreaLoad(CStateManager& mgr);
  void OnCancelAreaLoad();
  void OnCancelPreload();
  bool CanBeginUnloadImmediately();
  bool HaveLoadUnitsChangedSinceLastLoad(CStateManager& mgr) const;
  bool IsPreloaded() const;
  bool IsFullyLoadedIncludingPromotedContent() const;
  bool IsFullyLoaded() const;
  bool IsUnloaded() const;
  bool IsUnloading() const;
  bool IsLoading() const;
  bool IsLoadingWaitingToFinalize() const;
  bool IsActive() const;
  void SetActiveState(CStateManager& mgr, EAreaActiveState state);

  // Its objects. Each kind of component has a list; see CGameObjectSmallList.
  void AddEntity(CStateManager& mgr, CEntityGOC& entity);
  IGameObjectSmallList* GameObjectSmallList(NGameObjectList::EGameObjectSmallList list);
  const IGameObjectSmallList* GetGameObjectSmallList(NGameObjectList::EGameObjectSmallList list) const;
  IGameObjectSmallList* GameObjectSmallListByIndex(uint index);
  const IGameObjectSmallList* GetGameObjectSmallListByIndex(uint index) const;
  const TGameObjectSmallLists& GetGameObjectSmallLists() const;
  void RegisterEntity(const CDataEnumValue& value, const CEntityGOC& entity);
  void DeregisterEntity(const CDataEnumValue& value, TUniqueId id);
  TUniqueId GetFirstEntityUniqueIdForDataEnum(const CDataEnumValue& value) const;
  ulong GetObjectCount() const;

  // Objects that are only made during the game, or taken from a pool of finished ones.
  bool IsGeneratedObject(const CGuid& id) const;
  void GenerateScriptObject(CStateManager& mgr, const CGuid& id, const rstl::optional_object< CTransform4f >& place,
                            const NGeneration::SGenerateOptions& options, TObjects& out);
  void GenerateScriptObjectSet(CStateManager& mgr, const rstl::vector< CGuid >& ids, const TTransforms& places,
                               const NGeneration::SGenerateOptions& options, const TGeneratedCallback& callback,
                               rstl::vector< TUniqueId >& out);
  void GenerateScriptObject_Pooled(CStateManager& mgr, TUniqueId id, const rstl::optional_object< CTransform4f >& place,
                                   const NGeneration::SGenerateOptions& options, TObjects& out);
  void GenerateScriptObjectSet_Pooled(CStateManager& mgr, const rstl::vector< TUniqueId >& ids,
                                      const TTransforms& places, const NGeneration::SGenerateOptions& options,
                                      rstl::vector< TUniqueId >& out);
  rstl::single_ptr< ISlot > ConnectEntitiesGeneratedCallback(const TEntitiesGeneratedCallback& callback);

  // Parts of it that come and go while it stays.
  void LoadReloadSets(CStateManager& mgr, const TScriptGuids& sets);
  void UnloadReloadSets(CStateManager& mgr, const TScriptGuids& sets);
  void TurnOnPerformanceGroups(CStateManager& mgr, const TScriptGuids& groups);
  void TurnOffPerformanceGroups(CStateManager& mgr, const TScriptGuids& groups);
  void BeginLoadUnitLoad(CStateManager& mgr, const TScriptGuids& units, TUniqueId controller);
  void BeginLoadUnitUnload(CStateManager& mgr, const TScriptGuids& units, TUniqueId controller);
  void ProcessLoadUnitCommand(CStateManager& mgr, float dt);

  // Every frame.
  void UpdateEffectsManager(CStateManager& mgr, float dt);
  void UpdateDecalManager(CStateManager& mgr, float dt);
  void AfterUpdateHandler(CStateManager& mgr, float dt);

  // What it is, and what is around it.
  int GetProductionWorkStage() const;
  const SLdrProductionWorkStages& GetProductionWorkStages() const;
  const CObjectId& GetParentAssetId() const;
  const CObjectId& GetLegacyPathfindingId() const; // the parent's where there is one
  NGameArea::ERoomType GetRoomType() const;
  const CGameArea* GetParentArea(const CStateManager& mgr) const; // null when it isn't loaded
  bool IsRootOfArea(const CStateManager& mgr, const CGameArea& area) const;
  void SetNeighborRooms(rstl::vector< CObjectId >&& rooms);
  const rstl::vector< CObjectId >& GetNeighborRooms() const;
  const CGuid* GetPairedDock(const CGuid& dock) const;
  const CGuid* GetDockToRoom(const CGuid& from, const CGuid& to) const;
  void GetNeighboringRoomControllers(const CGuid& room, CGameAreaDockManager::TRooms& out) const;

  // Where it is.
  const CAABox& GetStaticCollisionBounds() const;
  void SetStaticCollisionBounds(const CAABox& bounds);
  void AccumulateStaticCollisionBounds(const CAABox& bounds);
  bool IsInStaticCollisionBounds(const CVector3f& point) const;
  CAABox GetZoneLightProbeBounds(const CStateManager& mgr) const;
  void SetAreaTransform(const CTransform4f& xf);
  void UpdatePathFindAreaTransform();
  void MoveArea(CStateManager& mgr, const CVector3f& offset);
  void SetPathFindArea(rstl::optional_object< TLockedToken< CPFArea > >& area);

  void AddStateNotificationCallback(const TStateCallback& callback);
  void RemoveStateNotificationCallback(const TStateCallback& callback);
  void NotifySetAsCurrentArea(CStateManager& mgr);
  void NotifyRemovedAsCurrentArea(CStateManager& mgr);

  // Variables that belong to the area or to one that it is in. Whether there is such a one.
  rstl::optional_object< int > GetEnvironmentVarValue(const CStateManager& mgr, const CGuid& id) const;
  bool SetEnvironmentVarValue(CStateManager& mgr, const CGuid& id, int value,
                              const NScriptMsg::SOriginator& originator);
  bool AddToEnvironmentVarValue(CStateManager& mgr, const CGuid& id, int value,
                                const NScriptMsg::SOriginator& originator);
  bool PingEnvironmentVar(CStateManager& mgr, const CGuid& id, const NScriptMsg::SOriginator& originator);
  void PingDataEnum(CStateManager& mgr, const CDataEnumValue& value, const NScriptMsg::SOriginator& originator);
  rstl::single_ptr< ISlot > ConnectEnvironmentVarChangedCallback(const TEnvironmentVarChangedCallback& callback);
  rstl::single_ptr< ISlot > ConnectEnvironmentVarPingedcallback(const TEnvironmentVarPingedCallback& callback);
  rstl::single_ptr< ISlot > ConnectDataEnumPingedcallback(const TDataEnumPingedCallback& callback);

  // Messages among its objects. While it loads they wait in a queue of its own.
  void QueueScriptMsg(const CScriptMsg& msg);
  void ConnectOneTimePumpScriptMsgsCallback(const TManagerCallback& callback);
  bool ProcessAreaScriptMessages(CStateManager& mgr); // whether all are through
  bool HasPendingAreaScriptMessages() const;

  // Called once, when it is loaded. Those of the first kind can ask to be called again, and hold up the others.
  void ConnectAdditionalLoadRequestCallback(const TLoadRequestCallback& callback);
  void ConnectAreaLoadedCallback(const TManagerCallback& callback);
  bool HandleAdditionalLoadRequestCallbacks(CStateManager& mgr, float seconds); // whether all are done
  void HandleAreaLoadedCallbacks(CStateManager& mgr);

  // The game inlines these; the names are guesses.
  inline TAreaId GetId() const { return mId; }
  inline const CObjectId& GetAssetId() const { return mAssetId; }
  inline const CTransform4f& GetTransform() const { return mTransform; }
  inline const rstl::optional_object< TLockedToken< CPFArea > >& GetPathFindArea() const { return mPathFindArea; }
  inline const rstl::ncrc_ptr< CSceneProxy >& GetSceneProxy() const { return mSceneProxy; }
  inline CRandom16& Random() { return mRandom; }
  inline const CGameAreaInstanceState& GetInstanceState() const { return mInstanceState; }
  inline CGameAreaBakedLightingManager& BakedLightingManager() { return mBakedLighting; }
  inline CGameAreaDecalManager& DecalManager() { return mDecals; }
  inline CEffectsManager* EffectsManager() const { return mEffects.get(); }
  inline bool IsGlobalArea() const { return mIsGlobalArea; } // belongs to no level
  inline void SetLoadType(EAreaLoadType type) { mLoadType = type; }
  inline EAreaLoadType GetLoadType() const { return mLoadType; }
  inline void SetLoadPriority(float priority) { mLoadPriority = priority; }
  inline float GetLoadPriority() const { return mLoadPriority; }

  // What its components listen to.
  inline TUpdateSignal& BeginFrame() { return mSignals.mBeginFrame; }
  inline TUpdateSignal& BeforeThink() { return mSignals.mBeforeThink; }
  inline TUpdateSignal& Think() { return mSignals.mThink; }
  inline TUpdateSignal& AfterThink() { return mSignals.mAfterThink; }
  inline TUpdateSignal& PrePhysicsUpdate() { return mSignals.mBeforePhysics; }
  inline TUpdateSignal& PostPhysicsUpdate() { return mSignals.mUpdatePhysics; }
  inline TUpdateSignal& AfterPhysics() { return mSignals.mAfterPhysics; }
  inline TTouchVisitorSignal& SpecialTouches() { return mSignals.mSpecialCaseTouch; }
  inline TStateSignal& BeforeTouch() { return mSignals.mBeforeTouch; }
  inline TStateSignal& AfterTouch() { return mSignals.mAfterTouch; }
  inline TStateSignal& CinematicStarted() { return mSignals.mCinematicStarted; }
  inline TUpdateSignal& BeforeUpdateDisplayManager() { return mSignals.mBeforeUpdateDisplayManager; }
  inline TUpdateSignal& AfterUpdateDisplayManager() { return mSignals.mAfterUpdateDisplayManager; }
  inline TRenderFrameSignal& UpdateEffects() { return mSignals.mUpdateEffects; }
  inline TRenderFunctorSignal& UpdateCharacterEffects() { return mSignals.mUpdateCharacterEffects; }
  inline TStateSignal& BeforeRenderState() { return mSignals.mBeforeUpdateRenderState; }
  inline TRenderStateSignal& RenderState() { return mSignals.mUpdateRenderState; }
  inline TInventorySignal& InventoryAmount() { return mSignals.mInventory; }
  inline TInventorySignal& InventoryCapacity() { return mSignals.mInventoryCapacity; }
  inline TVisibilitySignal& SceneVisibility() { return mSignals.mSceneVisibility; }

  inline const rstl::ncrc_ptr< IAreaGameLogic >& GameLogic() const { return mGameLogic; }
  // In Prime's rooms it is always this one, whose only base is the other.
  inline const rstl::ncrc_ptr< CAreaGameLogicMP1 >& GameLogicMP1() const {
    return reinterpret_cast< const rstl::ncrc_ptr< CAreaGameLogicMP1 >& >(mGameLogic);
  }

private:
  enum ELoadState {
    kLS_Loading,
    kLS_Canceled,
    kLS_WaitingToFinalize,
    kLS_Loaded,
    kLS_Unloading,
    kLS_UnloadingGameLogic,
    kLS_Unloaded
  };
  enum ECommandType { kCT_Load, kCT_Unload };

  // Load units to load or unload, for a component that waits for it.
  struct SLoadUnitCommand {
    rstl::vector< CGuid > mUnits;
    TUniqueId mController;
    ECommandType mType;
  };
  struct SCurrentCommand {
    rstl::vector< CGuid > mLayers;
    SLoadUnitCommand mCommand;
  };

  inline const NGameArea::SGameAreaHeader& GetHeader() const;
  TGameObjectSmallLists BuildSmallLists() const;
  void EmitStateChangedCallbacks(CStateManager& mgr, NGameArea::EAreaStateChange change);
  void GenerateScriptObject_ResetPooledSet(CStateManager& mgr, const rstl::vector< TUniqueId >& ids,
                                           const NGeneration::SGenerateOptions& options);
  void SetGeneratedScriptObjectTransform(CStateManager& mgr, CEntityGOC& entity,
                                         const rstl::optional_object< CTransform4f >& place,
                                         const NGeneration::SGenerateOptions& options);
  void AddLoadUnitCommand(CStateManager& mgr, ECommandType type, const TScriptGuids& units, TUniqueId controller);
  void StartQueuedCommand(CStateManager& mgr);
  void BroadcastEnvironmentVarChanged(CStateManager& mgr, const CGuid& id, int from, int to,
                                      const NScriptMsg::SOriginator& originator) const;
  void BroadcastEnvironmentVarPinged(CStateManager& mgr, const CGuid& id,
                                     const NScriptMsg::SOriginator& originator) const;
  void BroadcastDataEnumPinged(CStateManager& mgr, const CDataEnumValue& value,
                               const NScriptMsg::SOriginator& originator) const;

  TAreaId mId;
  CObjectId mAssetId;
  rstl::optional_object< TToken< CGameAreaResource > > mResource;
  CTransform4f mTransform;
  rstl::single_ptr< CGameAreaLoader > mLoader; // while it loads
  rstl::single_ptr< CGameAreaUnloader > mUnloader;
  rstl::single_ptr< CGameAreaObject > mObjects;
  rstl::ncrc_ptr< CSceneProxy > mSceneProxy;
  rstl::single_ptr< CEffectsManager > mEffects;
  SGameAreaSignals mSignals;
  CLoadUnitManager mLoadUnits;
  CLayerManager mLayers;
  CGameAreaDockManager mDocks;
  alignas(8) CGameAreaBakedLightingManager mBakedLighting;
  CGameAreaDecalManager mDecals;
  CPerformanceGroupManager mPerformanceGroups;
  rstl::optional_object< SCurrentCommand > mCurrentCommand;
  alignas(8) rstl::list< SLoadUnitCommand > mCommands; // that wait for it
  alignas(8) NGameArea::SGameAreaHeader mHeader; // the loader's counts as long as there is one
  ELoadState mLoadState;
  float mLoadPriority; // those with more go first
  CAABox mStaticCollisionBounds;
  rstl::single_ptr< ISlot > mLoadUnitSlot; // these two are of the state manager's signals
  rstl::single_ptr< ISlot > mFrameEndedSlot;
  rstl::single_ptr< ISlot > mTouchableDeletedSlot;
  TSignalR< void, CStateManager&, const CGuid&, const int, const int, const NScriptMsg::SOriginator& >
      mEnvironmentVarChanged;
  TSignalR< void, CStateManager&, const CGuid&, const NScriptMsg::SOriginator& > mEnvironmentVarPinged;
  TSignalR< void, CStateManager&, const CDataEnumValue&, const NScriptMsg::SOriginator& > mDataEnumPinged;
  rstl::list< TStateCallback > mStateCallbacks;
  rstl::optional_object< TLockedToken< CPFArea > > mPathFindArea;
  CRandom16 mRandom;
  rstl::vector< CObjectId > mNeighborRooms;
  NGameArea::SGameAreaCacheData mCacheData;
  CGameAreaInstanceState mInstanceState;
  bool mUnloadWhenLoadComplete;
  bool mLoadWhenUnloadComplete;
  bool mPreloadWhenUnloadComplete;
  bool mIsGlobalArea;
  EAreaActiveState mActiveState;
  EAreaLoadType mLoadType;
  rstl::blocked_queue< TLoadRequestCallback, 128 > mAdditionalLoadRequests;
  rstl::blocked_queue< TManagerCallback, 128 > mAreaLoadedCallbacks;
  CScriptMsgQueue mMsgQueue;
  TFunctorR< void, const CScriptMsg& > mQueueScriptMsg; // its own queue's, or the game's once the area is there
  TFunctorR< void, const TManagerCallback& > mConnectOneTimePump;
  rstl::ncrc_ptr< IAreaGameLogic > mGameLogic;
  TSignalR< void, CStateManager&, const TIds& > mEntitiesGenerated;

  friend struct SGameAreaLayout;
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SGameAreaLayout {
  CHECK_OFFSETOF(CGameArea, mTransform, 0x28);
  CHECK_OFFSETOF(CGameArea, mSceneProxy, 0x70);
  CHECK_OFFSETOF(CGameArea, mSignals, 0xc0);
  CHECK_OFFSETOF(CGameArea, mLoadUnits, 0x14c0);
  CHECK_OFFSETOF(CGameArea, mBakedLighting, 0x1538);
  CHECK_OFFSETOF(CGameArea, mPerformanceGroups, 0x35c0);
  CHECK_OFFSETOF(CGameArea, mCurrentCommand, 0x35d0);
  CHECK_OFFSETOF(CGameArea, mCommands, 0x3600);
  CHECK_OFFSETOF(CGameArea, mHeader, 0x3628);
  CHECK_OFFSETOF(CGameArea, mLoadState, 0x36a8);
  CHECK_OFFSETOF(CGameArea, mLoadUnitSlot, 0x36c8);
  CHECK_OFFSETOF(CGameArea, mStateCallbacks, 0x3758);
  CHECK_OFFSETOF(CGameArea, mPathFindArea, 0x3780);
  CHECK_OFFSETOF(CGameArea, mRandom, 0x379c);
  CHECK_OFFSETOF(CGameArea, mCacheData, 0x37b0);
  CHECK_OFFSETOF(CGameArea, mIsGlobalArea, 0x37e3);
  CHECK_OFFSETOF(CGameArea, mAdditionalLoadRequests, 0x37f0);
  CHECK_OFFSETOF(CGameArea, mMsgQueue, 0x3870);
  CHECK_OFFSETOF(CGameArea, mGameLogic, 0x3938);
  CHECK_OFFSETOF(CGameArea, mEntitiesGenerated, 0x3948);
};
#pragma clang diagnostic pop
CHECK_SIZEOF(CGameArea, 0x3980);
