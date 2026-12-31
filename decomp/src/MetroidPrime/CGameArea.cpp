#include "MetroidPrime/CGameArea.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Basics/CStopwatch.hpp"
#include "Kyoto/FileSystem/NGameFile.hpp"
#include "Kyoto/Graphics/CSceneProxy.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "MetroidPrime/CDependencyGroupManager.hpp"
#include "MetroidPrime/CEffectsManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameAreaLoader.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CGameAreaObject.hpp"
#include "MetroidPrime/CGameAreaUnloader.hpp"
#include "MetroidPrime/CGameObjectSmallList.hpp"
#include "MetroidPrime/CGameOcclusionManager.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CScriptLayer.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CLoadUnitControllerGOC.hpp"
#include "MetroidPrime/Components/CRoomControllerGOC.hpp"
#include "MetroidPrime/GameObjectSmallLists.hpp"
#include "MetroidPrime/IAreaGameLogic.hpp"
#include "MetroidPrime/IStateManagerGameLogic.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/NGameArea.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearch.hpp"
#include "MetroidPrime/Player/CGameState.hpp"
#include "MetroidPrime/SGenerateOptions.hpp"
#include "MetroidPrime/SStateManagerSignals.hpp"
#include "MetroidPrime/ScriptLoader/SLdrEntityProperties.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/reserve_by_doubling.hpp"

namespace NMultiGameSetupManager {
rstl::ncrc_ptr< IAreaGameLogic > CreateAreaGameLogic(CFourCC type, CGameArea& area);
} // namespace NMultiGameSetupManager

typedef CGameObjectSmallList< TSmallListAccessor< CEntityGOC, &CEntityGOC::mLinkGameObject > > TEntityList;
typedef CGameAreaManager::TAreas TAreaList;

static NScriptMsg::EScriptAction skActivate = {'ACTV'};
static NScriptMsg::EScriptEvent skNoEvent = {0};

static const float skNoTimeLimit = 86400.f; // a day

inline const NGameArea::SGameAreaHeader& CGameArea::GetHeader() const {
  return mLoader.get() != nullptr ? mLoader->GetHeader() : mHeader;
}

// Adds what one more object consists of.
static inline void Append(CGameArea::TObjects& all, const CGameArea::TObjects& objects) {
  rstl::reserve_by_doubling(all, ulong(long(all.size()) + objects.size()), ulong(long(objects.size())));
  all.insert(all.end(), objects.begin(), objects.end());
}

CGameArea::CGameArea(const TAreaId& id, const CObjectId& asset, uint seed)
: mId(id)
, mAssetId(asset)
, mTransform(CTransform4f::skIdentity)
, mEffects(NEW CEffectsManager())
, mLoadState(kLS_Loading)
, mLoadPriority(0.f)
, mStaticCollisionBounds(CAABox::skInvertedBox)
, mRandom(seed)
, mInstanceState(id)
, mUnloadWhenLoadComplete(false)
, mLoadWhenUnloadComplete(false)
, mPreloadWhenUnloadComplete(false)
, mIsGlobalArea(NGameArea::IsGlobalAreaAssetId(asset))
, mActiveState(kAAS_Active)
, mLoadType(kALT_Load)
, mMsgQueue(900, CScriptMsgQueue::kPMOT_Yes)
, mQueueScriptMsg(&mMsgQueue, &CScriptMsgQueue::QueueScriptMsg)
, mConnectOneTimePump(&mMsgQueue, &CScriptMsgQueue::ConnectOneTimePumpScriptMsgsCallback) {
  mLoadUnits.SetPreloadWorldModels(true);
}

CGameArea::~CGameArea() {}

void CGameArea::SetUnloadWhenLoadComplete(bool unload) {
  mUnloadWhenLoadComplete = unload;
  if (unload) {
    mLoadWhenUnloadComplete = false;
    mPreloadWhenUnloadComplete = false;
  }
}

bool CGameArea::GetUnloadWhenLoadComplete() const { return mUnloadWhenLoadComplete; }

void CGameArea::SetLoadWhenUnloadingComplete(bool load) {
  mLoadWhenUnloadComplete = load;
  if (load) {
    mUnloadWhenLoadComplete = false;
  }
}

bool CGameArea::GetLoadWhenUnloadComplete() const { return mLoadWhenUnloadComplete; }

void CGameArea::SetPreloadWhenUnloadingComplete(bool preload) {
  mPreloadWhenUnloadComplete = preload;
  if (preload) {
    mUnloadWhenLoadComplete = false;
  }
}

bool CGameArea::GetPreloadWhenUnloadComplete() const { return mPreloadWhenUnloadComplete; }

// The game makes the lists before the memory for the object.
static inline CGameAreaObject* MakeAreaObject(TGameObjectSmallLists&& lists) {
  return NEW CGameAreaObject(rstl::move(lists));
}

CGameArea::ELoadResult CGameArea::LoadAreaAsync(CStateManager& mgr, float dt, int& budget) {
  if (mLoadState == kLS_WaitingToFinalize) {
    return kLR_Loaded;
  }
  CMemory::COverrideAllocationHintPusher hint(IAllocator::kHI_Object);
  if (mIsGlobalArea) {
    if (mgr.HasGameState()) {
      mGameLogic = NMultiGameSetupManager::CreateAreaGameLogic(CFourCC(mgr.GameLogic()->GetGameLogicType()), *this);
      mGameLogic->SetObjectsLoaded(true);
    }
    EmitStateChangedCallbacks(mgr, NGameArea::kASC_LoadBegun);
    mHeader = NGameArea::SGameAreaHeader();
    mObjects.reset(MakeAreaObject(BuildSmallLists()));
    mObjects->SetLoaded();
    mLoadState = kLS_WaitingToFinalize;
    return kLR_Loaded;
  }

  if (mLoader.get() == nullptr) {
    mGameLogic = NMultiGameSetupManager::CreateAreaGameLogic(CFourCC(mgr.GameLogic()->GetGameLogicType()), *this);
    mObjects.reset(MakeAreaObject(BuildSmallLists()));
    mSceneProxy = rstl::make_ncrc_ptr< CSceneProxy >(mgr.SceneManager()->GetMasterScene(), false);
    mLoader.reset(NEW CGameAreaLoader(mId, mAssetId, mLoadUnits, mLayers, mPerformanceGroups, mDocks, mBakedLighting,
                                      mgr.ObjectManager().IdManager(), mCacheData, *mObjects, *mSceneProxy));
    EmitStateChangedCallbacks(mgr, NGameArea::kASC_LoadBegun);
  }

  const bool wasPreloaded = mLoader->IsPreloaded();
  const ELoadResult result = ELoadResult(mLoader->ContinueLoad(mgr, dt, budget));
  if (!wasPreloaded && result == kLR_Preloaded) {
    if (mGameLogic.get() != nullptr) {
      mGameLogic->AreaPreloaded(mgr);
    }
    return kLR_Preloaded;
  }
  if (result != kLR_Loaded) {
    return result;
  }
  mResource = mLoader->GetResource();
  mHeader = mLoader->GetHeader();
  mgr.OcclusionManager()->PostAreaLoadUpdate(mId);
  mBakedLighting.InitializeRenderNodes(mgr, *gpResourceStore, *this);
  mLoadState = kLS_WaitingToFinalize;
  return kLR_Loaded;
}

TGameObjectSmallLists CGameArea::BuildSmallLists() const {
  TGameObjectSmallLists more;
  if (mGameLogic.get() != nullptr) {
    more = mGameLogic->BuildAdditionalObjectSmallLists();
  }
  TGameObjectSmallLists lists;
  lists.reserve(ulong(long(more.size() + NGameObjectList::kSL_Count)));
  lists.resize(NGameObjectList::kSL_Count);
  lists[NGameObjectList::kSL_Entities] = rstl::make_ncrc_ptr< TEntityList >(NGameObjectList::kQ_Fixed);
  lists[NGameObjectList::kSL_Touchables] = rstl::make_ncrc_ptr< TTouchableList >(NGameObjectList::kQ_Fixed);
  lists[NGameObjectList::kSL_LiquidVolumes] = rstl::make_ncrc_ptr< TLiquidVolumeList >();
  lists[NGameObjectList::kSL_WaterRenderVolumes] = rstl::make_ncrc_ptr< TWaterRenderVolumeList >();
  lists[NGameObjectList::kSL_RoomControllers] = rstl::make_ncrc_ptr< TRoomControllerList >();
  lists[NGameObjectList::kSL_RoomPreloaders] = rstl::make_ncrc_ptr< TRoomPreloaderList >();
  lists[NGameObjectList::kSL_OrbitTargets] = rstl::make_ncrc_ptr< TOrbitTargetList >();
  lists[NGameObjectList::kSL_Creatures] = rstl::make_ncrc_ptr< TCreatureBaseList >();
  lists[NGameObjectList::kSL_AiTargets] = rstl::make_ncrc_ptr< TAiTargetList >();
  lists[NGameObjectList::kSL_WanderPoints] = rstl::make_ncrc_ptr< TWanderPointList >();
  lists[NGameObjectList::kSL_ModCons] = rstl::make_ncrc_ptr< TModConList >();
  lists[NGameObjectList::kSL_Projectiles] = rstl::make_ncrc_ptr< TProjectileList >();
  lists[NGameObjectList::kSL_PlayerEventListeners] = rstl::make_ncrc_ptr< TPlayerEventListenerList >();
  lists[NGameObjectList::kSL_FlowPaths] = rstl::make_ncrc_ptr< TFlowPathList >();
  lists[NGameObjectList::kSL_CreatureContextInteractions] = rstl::make_ncrc_ptr< TCreatureContextInteractionList >();
  lists[NGameObjectList::kSL_CoverPoints] = rstl::make_ncrc_ptr< TCoverPointList >();
  lists[NGameObjectList::kSL_FleePoints] = rstl::make_ncrc_ptr< TFleePointList >();
  lists[NGameObjectList::kSL_SniperPoints] = rstl::make_ncrc_ptr< TSniperPointList >();
  lists[NGameObjectList::kSL_AttackManagers] = rstl::make_ncrc_ptr< TAttackManagerList >();
  lists[NGameObjectList::kSL_PointsOfInterest] = rstl::make_ncrc_ptr< TPointOfInterestList >();
  lists[NGameObjectList::kSL_DockDoors] = rstl::make_ncrc_ptr< TDockDoorList >();
  lists[NGameObjectList::kSL_CollisionProbes] = rstl::make_ncrc_ptr< TCollisionProbeList >();
  lists.insert_into(lists.end(), ulong(long(more.size())), more.begin());
  return lists;
}

void CGameArea::EmitStateChangedCallbacks(CStateManager& mgr, NGameArea::EAreaStateChange change) {
  for (rstl::list< TStateCallback >::iterator it = mStateCallbacks.begin(); it != mStateCallbacks.end();) {
    const TStateCallback& callback = *it;
    ++it; // the callback may take itself out
    callback(mgr, *this, change);
  }
}

void CGameArea::NotifyBeginUnload() {
  mQueueScriptMsg = TFunctorR< void, const CScriptMsg& >(&mMsgQueue, &CScriptMsgQueue::QueueScriptMsg);
}

bool CGameArea::UnloadAreaAsync(CStateManager& mgr, float dt) {
  if (mUnloader.get() == nullptr) {
    switch (mLoadState) {
    case kLS_Loaded:
      if (mgr.PhysicsWorldIfAny() != nullptr) {
        mgr.PhysicsWorldIfAny()->SetAreaUnloaded(mId);
      }
      // fall through
    case kLS_Canceled:
    case kLS_Unloading: {
      mLoadState = kLS_Unloading;
      mQueueScriptMsg = TFunctorR< void, const CScriptMsg& >(&mMsgQueue, &CScriptMsgQueue::QueueScriptMsg);
      if (mSceneProxy.get() != nullptr) {
        mSceneProxy->SetActive(false);
      }
      mTouchableDeletedSlot.reset();
      TTouchableList* const touchables =
          static_cast< TTouchableList* >(mObjects->GameObjectSmallList(NGameObjectList::kSL_Touchables).get());
      if (touchables != nullptr) {
        for (ITouchableGOC* it = touchables->GetObjects().first(); it != nullptr; it = it->mLinkTouchableObject.mNext) {
          mgr.RemoveFromSortedList(*it);
        }
        static_cast< IGameObjectSmallList* >(touchables)->Clear();
      }
      mDecals.Shutdown(mgr);
      mgr.ObjectManager().RemoveGameObjectSmallLists(mObjects->GetGameObjectSmallLists());
      mLoadState = kLS_UnloadingGameLogic;
    }
      // fall through
    case kLS_UnloadingGameLogic:
      if (mGameLogic.get() != nullptr) {
        const bool done = mGameLogic->AreaUnloading(mgr);
        ProcessAreaScriptMessages(mgr);
        if (!done) {
          return false;
        }
      }
      break;
    default:
      break;
    }
    mUnloader.reset(NEW CGameAreaUnloader(TAreaId(mId), mAssetId, mResource, *mObjects, mLoadUnits, mLayers, *mEffects,
                                          mBakedLighting, mDocks, mCacheData, mGameLogic));
    mResource.clear();
    EmitStateChangedCallbacks(mgr, NGameArea::kASC_UnloadBegun);
  }

  ProcessAreaScriptMessages(mgr);
  mSceneProxy->UpdateForShutdown();
  if (mUnloader.get() == nullptr || mUnloader->ContinueUnload(mgr, dt)) {
    mLoadState = kLS_Unloaded;
    mUnloader.reset();
    mSceneProxy = rstl::ncrc_ptr< CSceneProxy >();
    EmitStateChangedCallbacks(mgr, NGameArea::kASC_Unloaded);
  }
  return mLoadState == kLS_Unloaded;
}

IGameObjectSmallList* CGameArea::GameObjectSmallList(NGameObjectList::EGameObjectSmallList list) {
  return mObjects->GameObjectSmallList(list).get();
}

const IGameObjectSmallList* CGameArea::GetGameObjectSmallList(NGameObjectList::EGameObjectSmallList list) const {
  return static_cast< const CGameAreaObject& >(*mObjects).GetGameObjectSmallList(list).get();
}

IGameObjectSmallList* CGameArea::GameObjectSmallListByIndex(uint index) {
  return mObjects->GameObjectSmallList(index).get();
}

const IGameObjectSmallList* CGameArea::GetGameObjectSmallListByIndex(uint index) const {
  return static_cast< const CGameAreaObject& >(*mObjects).GetGameObjectSmallList(index).get();
}

const TGameObjectSmallLists& CGameArea::GetGameObjectSmallLists() const { return mObjects->GetGameObjectSmallLists(); }

void CGameArea::RegisterEntity(const CDataEnumValue& value, const CEntityGOC& entity) {
  mObjects->EntityRegistration().RegisterEntity(value, entity);
}

void CGameArea::DeregisterEntity(const CDataEnumValue& value, TUniqueId id) {
  mObjects->EntityRegistration().DeregisterEntity(value, id);
}

TUniqueId CGameArea::GetFirstEntityUniqueIdForDataEnum(const CDataEnumValue& value) const {
  return mObjects->GetEntityRegistration().GetFirstEntityUniqueIdForDataEnum(value);
}

ulong CGameArea::GetObjectCount() const { return mObjects->GetObjectCount(); }

bool CGameArea::ProcessAreaScriptMessages(CStateManager& mgr) {
  const bool allowed = mgr.GetScriptMsgsAllowed();
  mgr.SetScriptMsgsAllowed(true);
  const bool more = mMsgQueue.PumpScriptMsgs(mgr, CScriptMsgQueue::kFAMP_Yes);
  mgr.SetScriptMsgsAllowed(allowed);
  if (more) {
    return false;
  }
  mMsgQueue.ShrinkToFit();
  return true;
}

bool CGameArea::HasPendingAreaScriptMessages() const { return mMsgQueue.GetCount() != 0; }

bool CGameArea::IsPreloaded() const { return mLoader.get() != nullptr && mLoader->IsPreloaded(); }

bool CGameArea::IsFullyLoadedIncludingPromotedContent() const {
  return mLoadState == kLS_Loaded &&
         (mCacheData.mPromotedContent.get() == nullptr || mCacheData.mPromotedContent->AreLoaded());
}

bool CGameArea::IsFullyLoaded() const { return mLoadState == kLS_Loaded; }

bool CGameArea::IsUnloaded() const { return mLoadState == kLS_Unloaded; }

bool CGameArea::IsUnloading() const { return mLoadState == kLS_Unloading; }

bool CGameArea::IsLoading() const { return mLoadState == kLS_Loading || mLoadState == kLS_WaitingToFinalize; }

bool CGameArea::IsLoadingWaitingToFinalize() const { return mLoadState == kLS_WaitingToFinalize; }

bool CGameArea::IsActive() const { return mActiveState == kAAS_Active; }

void CGameArea::SetActiveState(CStateManager& mgr, EAreaActiveState state) {
  if (mActiveState != state) {
    mActiveState = state;
    mLayers.NotifyAreaActiveStateChanged(mgr, state == kAAS_Active);
  }
}

void CGameArea::AddEntity(CStateManager& mgr, CEntityGOC& entity) {
  const rstl::memory_array< const TUniqueId > ids(&entity.GetUniqueId(), 1);
  if (mLoader.get() != nullptr) {
    mLoader->AddObjects(mgr, ids);
  } else {
    mObjects->AddObjects(mgr, *this, ids);
  }
}

bool CGameArea::IsGeneratedObject(const CGuid& id) const { return mLayers.IsGeneratedObject(id); }

void CGameArea::GenerateScriptObjectSet(CStateManager& mgr, const rstl::vector< CGuid >& ids, const TTransforms& places,
                                        const NGeneration::SGenerateOptions& options, const TGeneratedCallback& callback,
                                        rstl::vector< TUniqueId >& out) {
  TObjects all;
  TIds entities;
  entities.reserve(ulong(long(ids.size())));
  int next = 0;
  for (rstl::vector< CGuid >::const_iterator it = ids.begin(); it != ids.end(); ++it) {
    rstl::optional_object< CTransform4f > place;
    if (next < places.size()) {
      place = places[next];
      next = next + 1 == places.size() ? 0 : next + 1;
    }
    TObjects objects;
    GenerateScriptObject(mgr, *it, place, options, objects);
    if (!objects.empty()) {
      Append(all, objects);
      entities.push_back(all[all.size() - 1]->GetUniqueId());
    }
  }
  if (entities.size() > 1) {
    NGOCUtils::remap_connections_to_uniqueIds(all, options.mGeneration.mMode);
  }

  const rstl::memory_array< const TUniqueId > made(entities.data(), entities.size());
  if (callback) {
    callback(mgr, options, made);
  }
  if (mLoader.get() != nullptr) {
    mLoader->AddObjects(mgr, made);
  } else {
    mObjects->AddObjects(mgr, *this, made);
  }
  if (!options.x8a_ && options.mGeneration.mMode == NGeneration::kGM_Pooled) {
    for (TIds::iterator it = entities.begin(), last = entities.end(); it != last; ++it) {
      CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(*it);
      if (component != nullptr && component->EntityGOC() != nullptr) {
        component->EntityGOC()->PoolObject(mgr, CScriptMsg::Invalid(), CEntityGOC::kUI_No);
      }
    }
  }
  out.insert_into(out.end(), ulong(long(entities.size())), entities.begin());
  mEntitiesGenerated.Send(mgr, entities);
}

void CGameArea::GenerateScriptObject(CStateManager& mgr, const CGuid& id,
                                     const rstl::optional_object< CTransform4f >& place,
                                     const NGeneration::SGenerateOptions& options, TObjects& out) {
  if (mLoader.get() == nullptr && mLoadState != kLS_Loaded) {
    return;
  }
  mLayers.GenerateScriptObject(mgr, *this, options.mGeneratorId, options.mGeneration, id, options.x89_, options.x8a_,
                               out);
  if (out.empty()) {
    return;
  }
  if (CEntityGOC* entity = CEntityGOC::CastToPtr(out[out.size() - 1])) { // it comes after its components
    SetGeneratedScriptObjectTransform(mgr, *entity, place, options);
  }
}

void CGameArea::GenerateScriptObjectSet_Pooled(CStateManager& mgr, const rstl::vector< TUniqueId >& ids,
                                               const TTransforms& places, const NGeneration::SGenerateOptions& options,
                                               rstl::vector< TUniqueId >& out) {
  TObjects all;
  TObjects objects;
  int next = 0;
  for (rstl::vector< TUniqueId >::const_iterator it = ids.begin(), last = ids.end(); it != last; ++it) {
    const TUniqueId id = *it;
    rstl::optional_object< CTransform4f > place;
    if (next < places.size()) {
      place = places[next];
      next = next + 1 == places.size() ? 0 : next + 1;
    }
    objects.clear();
    GenerateScriptObject_Pooled(mgr, id, place, options, objects);
    if (!objects.empty()) {
      Append(all, objects);
      out.push_back(objects[objects.size() - 1]->GetUniqueId());
    }
  }
  if (out.size() > 1) {
    NGOCUtils::remap_connections_to_uniqueIds(all, NGeneration::kGM_Pooled);
  }
  GenerateScriptObject_ResetPooledSet(mgr, out, options);
}

void CGameArea::GenerateScriptObject_Pooled(CStateManager& mgr, TUniqueId id,
                                            const rstl::optional_object< CTransform4f >& place,
                                            const NGeneration::SGenerateOptions& options, TObjects& out) {
  if (mLoader.get() == nullptr && mLoadState != kLS_Loaded) {
    return;
  }
  CStateManagerObject& objects = mgr.ObjectManager();
  CEntityGOC* const entity = CEntityGOC::CastToPtr(objects.ComponentByIdEvenIfInLimbo(id));
  if (entity == nullptr) {
    return;
  }
  out.reserve(ulong(long(entity->GetComponentIds().size()) + out.size() + 1));
  for (long i = 0; i < entity->GetComponentIds().size(); ++i) {
    if (CGameObjectComponent* component = objects.ComponentByIdEvenIfInLimbo(entity->GetComponentIds()[i])) {
      out.push_back(component);
    }
  }
  out.push_back(entity);
  NGOCUtils::remap_connections_to_uniqueIds(out, NGeneration::kGM_Pooled);
  SetGeneratedScriptObjectTransform(mgr, *entity, place, options);
}

void CGameArea::GenerateScriptObject_ResetPooledSet(CStateManager& mgr, const rstl::vector< TUniqueId >& ids,
                                                    const NGeneration::SGenerateOptions& options) {
  typedef rstl::vector< TUniqueId >::const_iterator TIterator;
  if (mLoader.get() == nullptr && mLoadState != kLS_Loaded) {
    return;
  }
  CStateManagerObject& objects = mgr.ObjectManager();
  for (TIterator it = ids.begin(), last = ids.end(); it != last; ++it) {
    if (CEntityGOC* entity = CEntityGOC::CastToPtr(objects.ComponentByIdEvenIfInLimbo(*it))) {
      entity->SetLoadState(CGameObjectComponent::kLS_AreaLoaded);
    }
  }
  for (TIterator it = ids.begin(), last = ids.end(); it != last; ++it) {
    if (CEntityGOC* entity = CEntityGOC::CastToPtr(objects.ComponentByIdEvenIfInLimbo(*it))) {
      entity->ResetForGeneration(mgr, options);
    }
  }
  for (TIterator it = ids.begin(), last = ids.end(); it != last; ++it) {
    CEntityGOC* const entity = CEntityGOC::CastToPtr(objects.ComponentByIdEvenIfInLimbo(*it));
    if (entity != nullptr && static_cast< const SLdrEntityProperties& >(entity->GetProperties()).mActive) {
      entity->AcceptScriptMsg(mgr, CScriptMsg::Create(skActivate, options.mGeneratorId, entity->GetUniqueId(),
                                                      rstl::rc_ptr< const SLdrActionPayload >(), skNoEvent));
    }
  }
}

void CGameArea::SetGeneratedScriptObjectTransform(CStateManager&, CEntityGOC& entity,
                                                  const rstl::optional_object< CTransform4f >& given,
                                                  const NGeneration::SGenerateOptions& options) {
  CTransform4f place(given.valid() ? *given : entity.Placement().mTransform);
  if (given.valid()) {
    if (options.mRelativeToGenerator) {
      place = place * (options.mGeneratorTransform.GetInverse() * entity.Placement().mTransform);
    } else if (options.mRelativeToPlace) {
      place = place * entity.Placement().mTransform;
    }
    if (options.mAddRotation) {
      place = place * entity.Placement().mTransform.GetRotation();
    }
  }

  if (options.mFacingTarget.valid() || options.mFaceHorizontally) {
    const CVector3f from = place.GetColumn(3);
    const CVector3f target = options.mFacingTarget.valid() ? *options.mFacingTarget : from + place.GetColumn(2);
    if (!close_enough(target, from, 0.0001f)) {
      if (options.mFaceHorizontally) {
        place = CTransform4f::LookAt(from, CVector3f(target.GetX(), from.GetY(), target.GetZ()), CVector3f::skUpVector,
                                     1.9073486e-6f);
      } else {
        place = CTransform4f::LookAt(from, target, CVector3f::skUpVector, 1.9073486e-6f);
      }
    }
  }
  const CTransform4f rotation = CEulerAngles::ToTransform4f(options.mRotation, CVector3f::skZeroVector);
  place.SetRotation(options.mLocalOffset ? place * rotation : rotation * place);
  CVector3f offset = options.mOffset;
  if (options.mLocalOffset) {
    offset = place.Rotate(offset);
  }
  place.AddTranslation(offset);
  if (options.mKeepRotation && !options.mAddRotation) {
    place.SetRotation(entity.Placement().mTransform.GetRotation());
  }

  const CVector3f scale = place.ExtractAndRemoveAxisScale();
  entity.SetTransform(place);
  const float factor = mRandom.RangeF(options.mMinScale, options.mMaxScale);
  entity.SetScale(CVector3f::ByElementMultiply(scale, entity.Placement().mScale) * factor);
  if (options.mSetAreaTransform) {
    entity.SetAreaTransform(place);
  }
}

void CGameArea::LoadReloadSets(CStateManager& mgr, const TScriptGuids& sets) {
  CMemory::COverrideAllocationHintPusher hint(IAllocator::kHI_Object);
  rstl::vector< CGuid > inSets;
  mLayers.GetLayersForReloadSets(sets, inSets);
  rstl::vector< CGuid > layers;
  layers.reserve(ulong(long(inSets.size())));
  for (rstl::vector< CGuid >::const_iterator it = inSets.begin(); it != inSets.end(); ++it) {
    if (NGameArea::should_layer_be_loaded(*it, mLayers, mLoadUnits)) {
      layers.push_back(*it);
    }
  }
  mLayers.LoadLayersIfUnloaded(mAssetId, mgr.ObjectManager().IdManager(), layers);
  mLayers.ProcessUnregisteredLayerComponents(mgr, *this, layers.begin(), layers.end(), skNoTimeLimit);
  rstl::vector< TUniqueId > entities;
  mLayers.BuildLoadedEntityList(entities, layers.begin(), layers.end());
  mObjects->AddObjects(mgr, *this, rstl::memory_array< const TUniqueId >(entities.data(), entities.size()));
}

void CGameArea::UnloadReloadSets(CStateManager& mgr, const TScriptGuids& sets) {
  rstl::vector< CGuid > layers;
  mLayers.GetLayersForReloadSets(sets, layers);
  mLayers.UnloadLayersIfLoaded(mgr, layers);
}

void CGameArea::TurnOnPerformanceGroups(CStateManager& mgr, const TScriptGuids& groups) {
  for (TScriptGuids::const_iterator it = groups.begin(); it != groups.end(); ++it) {
    rstl::vector< TUniqueId > entities;
    mPerformanceGroups.ActivatePerformanceGroup(mgr, *this, mLayers, *it, entities);
    if (!entities.empty()) {
      mObjects->AddObjects(mgr, *this, rstl::memory_array< const TUniqueId >(entities.data(), entities.size()));
    }
  }
}

void CGameArea::TurnOffPerformanceGroups(CStateManager& mgr, const TScriptGuids& groups) {
  for (TScriptGuids::const_iterator it = groups.begin(); it != groups.end(); ++it) {
    mPerformanceGroups.DeactivatePerformanceGroup(mgr, mLayers, *it);
  }
}

void CGameArea::BeginLoadUnitLoad(CStateManager& mgr, const TScriptGuids& units, TUniqueId controller) {
  AddLoadUnitCommand(mgr, kCT_Load, units, controller);
}

template < typename A, typename B >
static inline bool SameItems(const A& a, const B& b) {
  if (a.size() != b.size()) {
    return false;
  }
  typename B::const_iterator other = b.begin();
  for (typename A::const_iterator it = a.begin(); it != a.end(); ++it, ++other) {
    if (!(*it == *other)) {
      return false;
    }
  }
  return true;
}

void CGameArea::AddLoadUnitCommand(CStateManager& mgr, ECommandType type, const TScriptGuids& units,
                                   TUniqueId controller) {
  typedef rstl::list< SLoadUnitCommand >::iterator TIterator;
  if (mCurrentCommand.valid() && mCurrentCommand->mCommand.mType == type &&
      SameItems(mCurrentCommand->mCommand.mUnits, units) && mCurrentCommand->mCommand.mController == controller) {
    // Already on its way: only what would undo it has to go.
    for (TIterator it = mCommands.begin(); it != mCommands.end(); ++it) {
      if (it->mType != type && it->mController == controller && SameItems(it->mUnits, units)) {
        mCommands.erase(it);
        break;
      }
    }
  } else {
    // Of three in a row that go back and forth the first two do nothing.
    for (TIterator it = mCommands.begin(); it != mCommands.end(); ++it) {
      if (it->mType == type && it->mController == controller && SameItems(it->mUnits, units)) {
        TIterator next = it;
        ++next;
        if (next != mCommands.end() && next->mType != type && next->mController == controller &&
            SameItems(next->mUnits, units)) {
          mCommands.erase(next);
          mCommands.erase(it);
          break;
        }
      }
    }
    const rstl::vector< CGuid > ids(units.begin(), units.end(), rstl::rmemory_allocator());
    mCommands.push_back(SLoadUnitCommand{ids, controller, type});
  }
  if (!mCurrentCommand.valid()) {
    StartQueuedCommand(mgr);
  }
}

void CGameArea::BeginLoadUnitUnload(CStateManager& mgr, const TScriptGuids& units, TUniqueId controller) {
  AddLoadUnitCommand(mgr, kCT_Unload, units, controller);
}

void CGameArea::UpdateEffectsManager(CStateManager& mgr, float dt) {
  if (mEffects.get() != nullptr) {
    mEffects->Update(dt, mgr);
  }
}

void CGameArea::UpdateDecalManager(CStateManager& mgr, float dt) { mDecals.Update(mgr, dt); }

void CGameArea::StartQueuedCommand(CStateManager& mgr) {
  if (mCommands.empty() || mCurrentCommand.valid()) {
    return;
  }
  const SLoadUnitCommand& command = *mCommands.begin();
  if (command.mType == kCT_Load) {
    rstl::vector< CGuid > units;
    mLoadUnits.FilterLoadUnitsForGameMode(command.mUnits, mgr.GetGameState(), units);
    mLoadUnits.BeginLoadingLoadUnits(units);
    rstl::vector< CGuid > layers;
    mLayers.GetAllLayersForLoadUnits(units, layers);
    mCurrentCommand = SCurrentCommand{layers, {units, command.mController, kCT_Load}};
  } else {
    rstl::vector< CGuid > layers;
    mLayers.GetLayersToUnloadForUnloadingLoadUnits(mLoadUnits, command.mUnits, layers);
    mLayers.UnloadLayersIfLoaded(mgr, layers);
    mCurrentCommand = SCurrentCommand{layers, {command.mUnits, command.mController, kCT_Unload}};
  }
  mCommands.erase(mCommands.begin());
}

void CGameArea::ProcessLoadUnitCommand(CStateManager& mgr, float) {
  if (!mCurrentCommand.valid()) {
    return;
  }
  if (mCurrentCommand->mCommand.mType == kCT_Load) {
    int budget = 0;
    if (mLoadUnits.ProcessLoads(CGameAreaManager::skMaxConcurrentLoads, budget)) {
      return;
    }
    const rstl::vector< CGuid >& layers = mCurrentCommand->mLayers;
    mLayers.LoadLayersIfUnloaded(mAssetId, mgr.ObjectManager().IdManager(), layers);
    mLayers.ProcessUnregisteredLayerComponents(mgr, *this, layers.begin(), layers.end(), skNoTimeLimit);
    rstl::vector< TUniqueId > entities;
    mLayers.BuildLoadedEntityList(entities, layers.begin(), layers.end());
    mObjects->AddObjects(mgr, *this, rstl::memory_array< const TUniqueId >(entities.data(), entities.size()));
    if (CLoadUnitControllerGOC* controller = CLoadUnitControllerGOC::CastToPtr(
            mgr.ObjectManager().ComponentById(mCurrentCommand->mCommand.mController))) {
      controller->NotifyLoadFinished(mgr);
    }
    mCurrentCommand.clear();
    StartQueuedCommand(mgr);
  } else {
    if (mLoadUnits.ProcessUnloads(mCurrentCommand->mCommand.mUnits)) {
      return;
    }
    if (CLoadUnitControllerGOC* controller = CLoadUnitControllerGOC::CastToPtr(
            mgr.ObjectManager().ComponentById(mCurrentCommand->mCommand.mController))) {
      controller->NotifyUnloadFinished(mgr);
    }
    mCurrentCommand.clear();
    StartQueuedCommand(mgr);
  }
}

void CGameArea::AfterUpdateHandler(CStateManager& mgr, float) {
  if (mCacheData.mPromotedContent.get() != nullptr && !mCacheData.mPromotedContent->AreLoaded() &&
      !mgr.AreaManager()->HasAnyLoadingAreaByType(CGameAreaManager::TRoomTypes(~0u))) {
    mCacheData.mPromotedContent->ResourceLimitedLockAndLoadAll(*gpResourceStore, 10);
  }
}

const SLdrProductionWorkStages& CGameArea::GetProductionWorkStages() const { return GetHeader().mWorkStages; }

const CObjectId& CGameArea::GetParentAssetId() const { return GetHeader().mParentAssetId; }

const CObjectId& CGameArea::GetLegacyPathfindingId() const { return GetHeader().mLegacyPathfindingId; }

const CGameArea* CGameArea::GetParentArea(const CStateManager& mgr) const {
  return mgr.AreaManager()->GetLoadedAreaByAssetId(GetHeader().mParentAssetId).get();
}

bool CGameArea::IsRootOfArea(const CStateManager& mgr, const CGameArea& area) const {
  if (this == &area) {
    return true;
  }
  const CGameArea* const parent = area.GetParentArea(mgr);
  return parent != nullptr && IsRootOfArea(mgr, *parent);
}

void CGameArea::SetNeighborRooms(rstl::vector< CObjectId >&& rooms) { mNeighborRooms = rstl::move(rooms); }

const rstl::vector< CObjectId >& CGameArea::GetNeighborRooms() const { return mNeighborRooms; }

NGameArea::ERoomType CGameArea::GetRoomType() const {
  return mLoader.get() != nullptr ? mLoader->GetRoomType() : mHeader.mRoomType;
}

const CAABox& CGameArea::GetStaticCollisionBounds() const {
  if (mStaticCollisionBounds.Invalid()) {
    static const CAABox skDefault(CVector3f(-100.f, -100.f, -100.f), CVector3f(100.f, 100.f, 100.f));
    return skDefault;
  }
  return mStaticCollisionBounds;
}

void CGameArea::SetStaticCollisionBounds(const CAABox& bounds) { mStaticCollisionBounds = bounds; }

void CGameArea::AccumulateStaticCollisionBounds(const CAABox& bounds) {
  mStaticCollisionBounds.AccumulateBounds(bounds.GetMinPoint());
  mStaticCollisionBounds.AccumulateBounds(bounds.GetMaxPoint());
}

bool CGameArea::IsInStaticCollisionBounds(const CVector3f& point) const {
  return mStaticCollisionBounds.PointInside(point);
}

void CGameArea::SetAreaTransform(const CTransform4f& xf) {
  mTransform = xf;
  UpdatePathFindAreaTransform();
}

void CGameArea::UpdatePathFindAreaTransform() {
  if (mPathFindArea.valid()) {
    TToken< CPFArea > area(*mPathFindArea);
    area.GetT()->SetTransform(mTransform);
  }
  mGameLogic->UpdatePathFindAreaTransform();
}

void CGameArea::MoveArea(CStateManager& mgr, const CVector3f& offset) {
  if (mLoadState != kLS_Loaded) {
    return;
  }
  mTransform.SetTranslation(offset + mTransform.GetColumn(3));
  UpdatePathFindAreaTransform();
  const TEntityList& entities =
      static_cast< const TEntityList& >(*mObjects->GameObjectSmallList(NGameObjectList::kSL_Entities));
  for (CEntityGOC* it = entities.GetObjects().first(); it != nullptr; it = it->mLinkGameObject.mNext) {
    it->AreaMoved(mgr, offset);
  }
  for (CEntityGOC* it = entities.GetObjects().first(); it != nullptr; it = it->mLinkGameObject.mNext) {
    it->PostAreaMoved(mgr, offset);
  }
}

void CGameArea::AddStateNotificationCallback(const TStateCallback& callback) {
  if (rstl::find(mStateCallbacks.begin(), mStateCallbacks.end(), callback) == mStateCallbacks.end()) {
    mStateCallbacks.push_back(callback);
  }
}

void CGameArea::RemoveStateNotificationCallback(const TStateCallback& callback) {
  const rstl::list< TStateCallback >::iterator at =
      rstl::find(mStateCallbacks.begin(), mStateCallbacks.end(), callback);
  if (at != mStateCallbacks.end()) {
    mStateCallbacks.erase(at);
  }
}

void CGameArea::SetPathFindArea(rstl::optional_object< TLockedToken< CPFArea > >& area) {
  mPathFindArea = area;
  UpdatePathFindAreaTransform();
}

const CGuid* CGameArea::GetPairedDock(const CGuid& dock) const { return mDocks.GetPairedDock(dock); }

const CGuid* CGameArea::GetDockToRoom(const CGuid& from, const CGuid& to) const { return mDocks.GetDockToRoom(from, to); }

void CGameArea::GetNeighboringRoomControllers(const CGuid& room, CGameAreaDockManager::TRooms& out) const {
  mDocks.GetNeighboringRoomControllers(room, out);
}

// The boxes of all rooms of the zone that it is in.
CAABox CGameArea::GetZoneLightProbeBounds(const CStateManager& mgr) const {
  const CUniverseInfo* const info = mgr.GetGameState().GetUniverseInfo().get();
  if (info == nullptr) {
    return CAABox::skInvertedBox;
  }

  const CGameArea* zone = nullptr;
  const NGameArea::ERoomType type = GetRoomType();
  if (type == NGameArea::kRT_Zone) {
    zone = this;
  } else if (!NGameArea::is_ui_room_type(type)) {
    if (!NGameArea::is_playable_room_type(type)) {
      return CAABox::skInvertedBox;
    }
    zone = GetParentArea(mgr);
    while (zone != nullptr && zone->GetRoomType() != NGameArea::kRT_Zone) {
      zone = zone->GetParentArea(mgr);
    }
  }
  if (zone == nullptr) {
    const CAreaInfo* const areaInfo = info->GetAreaInfo(mAssetId);
    return areaInfo != nullptr ? areaInfo->GetLightProbeBounds() : CAABox::skInvertedBox;
  }

  const TRoomControllerList* const rooms =
      static_cast< const TRoomControllerList* >(zone->GetGameObjectSmallList(NGameObjectList::kSL_RoomControllers));
  if (rooms == nullptr) {
    return CAABox::skInvertedBox;
  }
  CAABox bounds = CAABox::skInvertedBox;
  for (const CRoomControllerGOC* it = rooms->GetObjects().first(); it != nullptr; it = it->mLinkRoomController.mNext) {
    const CAreaInfo* const areaInfo = info->GetAreaInfo(it->GetRoomResourceId());
    if (areaInfo != nullptr && !(areaInfo->GetLightProbeBounds() == CAABox::skInvertedBox)) {
      bounds.AccumulateBounds(areaInfo->GetLightProbeBounds().GetMinPoint());
      bounds.AccumulateBounds(areaInfo->GetLightProbeBounds().GetMaxPoint());
    }
  }
  return bounds;
}

int CGameArea::GetProductionWorkStage() const { return int(GetHeader().mWorkStages.mProductionWorkStageEnum); }

void CGameArea::NotifySetAsCurrentArea(CStateManager& mgr) {
  EmitStateChangedCallbacks(mgr, NGameArea::kASC_SetAsCurrent);
}

void CGameArea::NotifyRemovedAsCurrentArea(CStateManager& mgr) {
  EmitStateChangedCallbacks(mgr, NGameArea::kASC_RemovedAsCurrent);
}

rstl::optional_object< int > CGameArea::GetEnvironmentVarValue(const CStateManager& mgr, const CGuid& id) const {
  const CUniverseStateManager& universe = mgr.GetGameState().GetUniverseState();
  const CGameAreaManager& areas = *mgr.AreaManager();
  for (const CGameArea* area = this; area != nullptr;
       area = areas.GetLoadedAreaByAssetId(area->GetHeader().mParentAssetId).get()) {
    if (const CAreaState* state = universe.GetAreaState(area->mAssetId)) {
      const rstl::optional_object< int > value = state->GetEnvironmentVars().GetValue(id);
      if (value.valid()) {
        return value;
      }
    }
  }
  return rstl::optional_object< int >();
}

bool CGameArea::SetEnvironmentVarValue(CStateManager& mgr, const CGuid& id, int value,
                                       const NScriptMsg::SOriginator& originator) {
  CUniverseStateManager& universe = mgr.GameState().UniverseState();
  CGameAreaManager& areas = *mgr.AreaManager();
  for (CGameArea* area = this; area != nullptr;
       area = areas.LoadedAreaByAssetId(area->GetHeader().mParentAssetId).get()) {
    if (CAreaState* state = universe.AreaState(area->mAssetId)) {
      int from = 0;
      int to = 0;
      if (state->EnvironmentVars().SetValue(id, value, &from, &to)) {
        area->BroadcastEnvironmentVarChanged(mgr, id, from, to, originator);
        return true;
      }
    }
  }
  return false;
}

void CGameArea::BroadcastEnvironmentVarChanged(CStateManager& mgr, const CGuid& id, int from, int to,
                                               const NScriptMsg::SOriginator& originator) const {
  mEnvironmentVarChanged.Send(mgr, id, from, to, originator);
  const TAreaList& areas = mgr.AreaManager()->GetLoadedAreas();
  for (TAreaList::iterator it = areas.begin(); it != areas.end(); ++it) {
    const CGameArea& area = **it;
    if (area.GetHeader().mParentAssetId == mAssetId) {
      area.BroadcastEnvironmentVarChanged(mgr, id, from, to, originator);
    }
  }
}

bool CGameArea::AddToEnvironmentVarValue(CStateManager& mgr, const CGuid& id, int value,
                                         const NScriptMsg::SOriginator& originator) {
  CUniverseStateManager& universe = mgr.GameState().UniverseState();
  CGameAreaManager& areas = *mgr.AreaManager();
  for (CGameArea* area = this; area != nullptr;
       area = areas.LoadedAreaByAssetId(area->GetHeader().mParentAssetId).get()) {
    if (CAreaState* state = universe.AreaState(area->mAssetId)) {
      int from = 0;
      int to = 0;
      if (state->EnvironmentVars().AddToValue(id, value, &from, &to)) {
        area->BroadcastEnvironmentVarChanged(mgr, id, from, to, originator);
        return true;
      }
    }
  }
  return false;
}

bool CGameArea::PingEnvironmentVar(CStateManager& mgr, const CGuid& id, const NScriptMsg::SOriginator& originator) {
  const CUniverseStateManager& universe = mgr.GetGameState().GetUniverseState();
  CGameAreaManager& areas = *mgr.AreaManager();
  for (CGameArea* area = this; area != nullptr;
       area = areas.LoadedAreaByAssetId(area->GetHeader().mParentAssetId).get()) {
    const CAreaState* const state = universe.GetAreaState(area->mAssetId);
    if (state != nullptr && state->GetEnvironmentVars().GetValue(id).valid()) {
      area->BroadcastEnvironmentVarPinged(mgr, id, originator);
      return true;
    }
  }
  return false;
}

void CGameArea::BroadcastEnvironmentVarPinged(CStateManager& mgr, const CGuid& id,
                                              const NScriptMsg::SOriginator& originator) const {
  mEnvironmentVarPinged.Send(mgr, id, originator);
  const TAreaList& areas = mgr.AreaManager()->GetLoadedAreas();
  for (TAreaList::iterator it = areas.begin(); it != areas.end(); ++it) {
    const CGameArea& area = **it;
    if (area.GetHeader().mParentAssetId == mAssetId) {
      area.BroadcastEnvironmentVarPinged(mgr, id, originator);
    }
  }
}

void CGameArea::PingDataEnum(CStateManager& mgr, const CDataEnumValue& value,
                             const NScriptMsg::SOriginator& originator) {
  const TAreaList& areas = mgr.AreaManager()->GetLoadedAreas();
  for (TAreaList::iterator it = areas.begin(), last = areas.end(); it != last; ++it) {
    (*it)->BroadcastDataEnumPinged(mgr, value, originator);
  }
}

void CGameArea::BroadcastDataEnumPinged(CStateManager& mgr, const CDataEnumValue& value,
                                        const NScriptMsg::SOriginator& originator) const {
  mDataEnumPinged.Send(mgr, value, originator);
}

rstl::single_ptr< ISlot >
CGameArea::ConnectEnvironmentVarChangedCallback(const TEnvironmentVarChangedCallback& callback) {
  return mEnvironmentVarChanged.Connect(callback);
}

rstl::single_ptr< ISlot >
CGameArea::ConnectEnvironmentVarPingedcallback(const TEnvironmentVarPingedCallback& callback) {
  return mEnvironmentVarPinged.Connect(callback);
}

rstl::single_ptr< ISlot > CGameArea::ConnectDataEnumPingedcallback(const TDataEnumPingedCallback& callback) {
  return mDataEnumPinged.Connect(callback);
}

void CGameArea::QueueScriptMsg(const CScriptMsg& msg) { mQueueScriptMsg(msg); }

void CGameArea::ConnectOneTimePumpScriptMsgsCallback(const TManagerCallback& callback) { mConnectOneTimePump(callback); }

void CGameArea::ConnectAdditionalLoadRequestCallback(const TLoadRequestCallback& callback) {
  mAdditionalLoadRequests.push_back(callback);
}

bool CGameArea::HandleAdditionalLoadRequestCallbacks(CStateManager& mgr, float seconds) {
  const long start = CStopwatch::Now();
  while (!mAdditionalLoadRequests.empty()) {
    if (!(CStopwatch::ToSeconds(CStopwatch::Now() - start) < seconds)) {
      return mAdditionalLoadRequests.empty();
    }
    const TLoadRequestCallback callback = *mAdditionalLoadRequests.begin();
    mAdditionalLoadRequests.pop_front();
    if (!callback(mgr, seconds - CStopwatch::ToSeconds(CStopwatch::Now() - start))) {
      mAdditionalLoadRequests.push_back(callback);
    }
  }
  return true;
}

void CGameArea::ConnectAreaLoadedCallback(const TManagerCallback& callback) { mAreaLoadedCallbacks.push_back(callback); }

void CGameArea::HandleAreaLoadedCallbacks(CStateManager& mgr) {
  typedef rstl::blocked_queue< TManagerCallback, 128 > TCallbacks;
  TCallbacks callbacks(rstl::move(mAreaLoadedCallbacks)); // those that come now wait for the next time
  for (TCallbacks::iterator it = callbacks.begin(), last = callbacks.end(); it != last; ++it) {
    (*it)(mgr);
  }
}

void CGameArea::FinishAreaLoad(CStateManager& mgr) {
  const bool hadLoader = mLoader.get() != nullptr;
  mLoader.reset();
  mObjects->SetLoaded();
  mTouchableDeletedSlot =
      mObjects->GameObjectSmallList(NGameObjectList::kSL_Touchables)
          ->AddObjectDeletedCallback(
              TFunctorR< void, CGameObjectComponent& >(&mgr, &CStateManager::RemoveFromSortedList));
  mgr.ObjectManager().AddGameObjectSmallLists(mObjects->GetGameObjectSmallLists());
  mLoadState = kLS_Loaded;
  if (mgr.PhysicsWorldIfAny() != nullptr) {
    mgr.PhysicsWorldIfAny()->SetAreaLoaded(mId);
  }
  if (hadLoader) {
    mSceneProxy->SetActive(true);
  } else {
    mSceneProxy = rstl::make_ncrc_ptr< CSceneProxy >(mgr.SceneManager()->GetMasterScene(), true);
  }
  mLoadUnitSlot = mgr.Signals().mAfterTimeDilation.Connect(
      TFunctorR< void, CStateManager&, const float >(this, &CGameArea::ProcessLoadUnitCommand));
  mFrameEndedSlot = mgr.Signals().mFrameEnded.Connect(
      TFunctorR< void, CStateManager&, const float >(this, &CGameArea::AfterUpdateHandler));
  mQueueScriptMsg =
      TFunctorR< void, const CScriptMsg& >(&mgr.ObjectManager(), &CStateManagerObject::QueueDirectScriptMsg);
  mConnectOneTimePump = TFunctorR< void, const TManagerCallback& >(
      &mgr.ObjectManager(), &CStateManagerObject::ConnectDirectOneTimePumpScriptMsgsCallback);
  EmitStateChangedCallbacks(mgr, NGameArea::kASC_Loaded);
  if (hadLoader && mgr.AreaManager()->GetCurrentAreaId() == mId) {
    EmitStateChangedCallbacks(mgr, NGameArea::kASC_SetAsCurrent);
  }
  if (mGameLogic.get() != nullptr) {
    mGameLogic->AreaLoaded(mgr);
  }
  mgr.GameLogicOnAreaLoaded(mId);
}

void CGameArea::OnCancelAreaLoad() {
  if (mLoader.get() != nullptr) {
    mHeader = mLoader->GetHeader();
    mLoader.reset();
  }
  NGameFile::clean();
  mLoadState = kLS_Canceled;
}

void CGameArea::OnCancelPreload() {
  mHeader = mLoader->GetHeader();
  mObjects->SetLoaded();
  NGameFile::clean();
}

bool CGameArea::CanBeginUnloadImmediately() {
  const CGameAreaLoader::EStep step = mLoader->GetStep();
  return step == CGameAreaLoader::kS_Done || step == CGameAreaLoader::kS_Preloaded;
}

bool CGameArea::HaveLoadUnitsChangedSinceLastLoad(CStateManager& mgr) const {
  return mLoadUnits.HaveLoadUnitsChangedSinceLastLoad(mgr, mAssetId, GetHeader().mParentAssetId);
}

rstl::single_ptr< ISlot > CGameArea::ConnectEntitiesGeneratedCallback(const TEntitiesGeneratedCallback& callback) {
  return mEntitiesGenerated.Connect(callback);
}
