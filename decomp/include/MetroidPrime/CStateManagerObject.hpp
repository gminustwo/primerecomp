#pragma once

#include "Kyoto/CGuid.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/CValueVersionIdManager.hpp"
#include "Kyoto/Threads/CJob.hpp"
#include "MetroidPrime/CGameObjectList.hpp"
#include "MetroidPrime/CScriptMsgQueue.hpp"
#include "MetroidPrime/CUniqueIdEnumerator.hpp"
#include "MetroidPrime/IGameObjectSmallList.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/blocked_queue.hpp"
#include "rstl/deque.hpp"
#include "rstl/fixed_allocator.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/shared_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CEntityGOC;
class CGameArea;
class CGameObjectComponent;
class CScriptLayer;
class CScriptMsg;
class CSpinLock;
class SConnectionTarget;
class CStateManager;
struct SGraveyardJobData;

namespace NGeneration {
struct SGenerationInfo;
}

// Every object and component of the running game, inside CStateManager. The names of the fields are guesses.
class CStateManagerObject {
public:
  enum EIsAreaRelativeTransform { kIART_No, kIART_Yes }; // the values' names are guesses
  typedef TFunctorR< const bool, CStateManager&, const float > TProcessFunctor; // the name is a guess

  CStateManagerObject();
  ~CStateManagerObject();

  CGameObjectComponent* GetComponentById(TUniqueId id) const;
  CGameObjectComponent* ComponentById(TUniqueId id);
  CGameObjectComponent* GetComponentByIdEvenIfInLimbo(TUniqueId id) const;
  CGameObjectComponent* ComponentByIdEvenIfInLimbo(TUniqueId id);

  // By the number an object has in the editor. Several can have the same: the first one's id.
  TUniqueId GetUniqueIdForEditorId(CGuid editorId) const;
  CUniqueIdEnumerator::TRange GetUniqueIdListForEditorId(CGuid editorId) const;
  TUniqueId GetUniqueIdForConnection(const SConnectionTarget& target) const;
  CUniqueIdEnumerator GetUniqueIdListForConnection(const SConnectionTarget& target) const;
  CGuid GetEditorIdForUniqueId(TUniqueId id) const;

  TUniqueId AllocateUniqueId();
  void DeallocateUniqueId(TUniqueId id);
  // Makes everyone who has the component's old id lose it.
  TUniqueId IncrementUniqueIdVersion(CGameObjectComponent& component);

  void AddGlobalEntity(CStateManager& mgr, CEntityGOC& entity);
  void AddAreaEntity(CStateManager& mgr, CGameArea& area, CEntityGOC& entity, TUniqueId id,
                     EIsAreaRelativeTransform relative);
  // The rest of the way into the game is TransferEntitiesFromBirthCanal.
  void RegisterAreaEntity(CStateManager& mgr, CEntityGOC& entity, CGameArea& area, const CScriptLayer* layer);
  void RegisterGeneratedEntity(CStateManager& mgr, CEntityGOC& entity, CGameArea& area, const CScriptLayer* layer,
                               TUniqueId id, const NGeneration::SGenerationInfo& generation, bool generated);
  void RegisterComponent(CGameObjectComponent& component);
  bool AddComponentInternal(CGameObjectComponent& component);
  void TransferEntitiesFromBirthCanal(CStateManager& mgr, const rstl::memory_array< const TUniqueId >& ids);
  void TransferComponentFromBirthCanal(CStateManager& mgr, CGameObjectComponent& component);

  const TGameObjectSmallLists& GetGameObjectSmallList(NGameObjectList::EGameObjectSmallList list) const;
  TGameObjectSmallLists& GameObjectSmallList(NGameObjectList::EGameObjectSmallList list);
  const TGameObjectSmallLists& GetGameObjectSmallListByIndex(uint list) const;
  TGameObjectSmallLists& GameObjectSmallListByIndex(uint list);
  // An area's own ones.
  void AddGameObjectSmallLists(const TGameObjectSmallLists& lists);
  void RemoveGameObjectSmallLists(const TGameObjectSmallLists& lists);

  void DeleteEntityRequest(const CGameObjectComponent& component);
  void DeleteComponentRequest(TUniqueId id);
  void DeleteChildComponentRequest(const CEntityGOC& entity, TUniqueId id);

  // What is deleted waits here for its memory to be freed.
  void MoveComponentToGraveYard(CGameObjectComponent* component);
  void ClearGraveyard();
  void UpdateGraveyard();
  bool IsGraveyardEmpty() const;
  bool IsGraveyardJobComplete() const;
  CSpinLock& GraveyardLock();

  void PumpScriptMsgs(CStateManager& mgr);
  void QueueDirectScriptMsg(const CScriptMsg& msg);
  void ConnectDirectOneTimePumpScriptMsgsCallback(const TFunctorR< void, CStateManager& >& callback);
  int GetScriptMsgCount() const;
  int GetMaxPumpedMsgs() const;

  // Called in turn, one each time, until they say they are done.
  void AddLoadtimeProcessingCallback(const TProcessFunctor& callback);
  void AddUnloadtimeProcessingCallback(const TProcessFunctor& callback);
  bool UpdateLoadtimeProcessQueue(CStateManager& mgr, float dt);
  bool UpdateUnloadtimeProcessQueue(CStateManager& mgr, float dt);
  void AddLoadingFinishedCallback(const TFunctorR< void, CStateManager& >& callback);
  void LoadingFinished(CStateManager& mgr);

  inline void UseLegacyGraveyard() { mGraveyardMode = kGM_Legacy; } // the name is a guess
  inline CValueVersionIdManagerProxy< TUniqueId, 65534 >& IdManager() { return mIds; } // the name is a guess

private:
  static constexpr uint kMaxObjects = 65534;
  static constexpr uint kMaxPumpedMsgs = 9000;
  enum EGraveyardMode { kGM_InJob, kGM_Legacy };
  enum EEntityFlags { kEF_Generated = 1, kEF_LayerActive = 2, kEF_AreaRelative = 4 };
  typedef rstl::fixed_allocator< kMaxObjects, 48 > TEditorIdAllocator;

  void AddEntityInternal(CStateManager& mgr, CEntityGOC& entity, CGameArea& area, uint flags, TUniqueId id,
                         const NGeneration::SGenerationInfo& generation);
  void RemoveComponent(CGameObjectComponent& component);
  inline void AddToLists(CGameObjectComponent& component);

  CValueVersionIdManagerProxy< TUniqueId, kMaxObjects > mIds;
  TEditorIdMap mByEditorId;
  TEditorIdAllocator::memory mByEditorIdMemory;
  rstl::blocked_queue< CGameObjectComponent*, 506 > mGraveyard;
  EGraveyardMode mGraveyardMode;
  rstl::strong_ptr< NJobSystem::CJob > mGraveyardJob;
  rstl::rc_ptr< SGraveyardJobData > mGraveyardJobData;
  CGameObjectList mObjects;
  rstl::vector< TGameObjectSmallLists > mSmallLists; // by EGameObjectSmallList, then by area
  CScriptMsgQueue mScriptMsgs;
  rstl::deque< TProcessFunctor > mLoadtimeCallbacks;
  rstl::vector< TFunctorR< void, CStateManager& > > mLoadingFinishedCallbacks;
  rstl::deque< TProcessFunctor > mUnloadtimeCallbacks;
  bool x4e0108_;
  uchar mPumpsPerShrink; // so often the queue of messages may stay as big as it got
  uchar mFirstPump;
  uchar mPumps;

  friend struct SStateManagerObjectLayout;
};
CHECK_SIZEOF(CStateManagerObject, 0x4e0110);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SStateManagerObjectLayout {
  CHECK_OFFSETOF(CStateManagerObject, mByEditorId, 0x60008);
  CHECK_OFFSETOF(CStateManagerObject, mGraveyard, 0x3dffc8);
  CHECK_OFFSETOF(CStateManagerObject, mGraveyardJob, 0x3e0010);
  CHECK_OFFSETOF(CStateManagerObject, mObjects, 0x3e0030);
  CHECK_OFFSETOF(CStateManagerObject, mSmallLists, 0x4e0020);
  CHECK_OFFSETOF(CStateManagerObject, mScriptMsgs, 0x4e0030);
  CHECK_OFFSETOF(CStateManagerObject, mLoadtimeCallbacks, 0x4e00b8);
  CHECK_OFFSETOF(CStateManagerObject, mPumpsPerShrink, 0x4e0109);
};
#pragma clang diagnostic pop
