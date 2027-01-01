#include "MetroidPrime/CGameAreaObject.hpp"

#include "Kyoto/Basics/CStopwatch.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameObjectSmallList.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CTouchManager.hpp"

typedef CGameObjectSmallList< TSmallListAccessor< CEntityGOC, &CEntityGOC::mLinkGameObject > > TEntityList;

static const float skCallbackSeconds = 0.001f;

CGameAreaObject::CGameAreaObject(TGameObjectSmallLists&& lists)
: mSetLoaded(0)
, mEntityLoaded(0)
, mConnected(0)
, mAreaEntitiesLoaded(0)
, mSmallLists(rstl::move(lists))
, mLoaded(false) {}

CGameAreaObject::~CGameAreaObject() {}

void CGameAreaObject::AddObjects(CStateManager& mgr, CGameArea& area, const rstl::memory_array< const TUniqueId >& ids) {
  mgr.ObjectManager().TransferEntitiesFromBirthCanal(mgr, ids);
  if (mLoaded && ids.size() != 0 && area.HandleAdditionalLoadRequestCallbacks(mgr, skCallbackSeconds)) {
    area.HandleAreaLoadedCallbacks(mgr);
  }
}

void CGameAreaObject::AddObjectsOverTime_AddObjectList(rstl::vector< TUniqueId >&& objects,
                                                       rstl::vector< TUniqueId >&& entities) {
  mNewObjects = rstl::move(objects);
  mNewEntities = rstl::move(entities);
  mSetLoaded = 0;
  mEntityLoaded = 0;
  mConnected = 0;
  mAreaEntitiesLoaded = 0;
}

bool CGameAreaObject::AddObjectsOverTime_Process(CStateManager& mgr, CGameArea& area, float seconds) {
  const long start = CStopwatch::Now();
  while (!mNewEntities.empty() && CStopwatch::ToSeconds(CStopwatch::Now() - start) < seconds) {
    if (mSetLoaded != mNewEntities.size()) {
      do {
        CEntityGOC* const entity =
            CEntityGOC::CastToPtr(mgr.ObjectManager().ComponentByIdEvenIfInLimbo(mNewEntities[mSetLoaded]));
        if (entity != nullptr) {
          entity->SetSelfAndComponentsInEntityLoaded(mgr.ObjectManager());
        }
        ++mSetLoaded;
      } while (mSetLoaded != mNewEntities.size() && CStopwatch::ToSeconds(CStopwatch::Now() - start) < seconds);
    } else if (mEntityLoaded < mSetLoaded) {
      const CGameObjectComponent::SEntityLoadedInfo info;
      while (mEntityLoaded < mNewEntities.size()) {
        const float before = CStopwatch::ToSeconds(CStopwatch::Now() - start);
        CEntityGOC* const entity =
            CEntityGOC::CastToPtr(mgr.ObjectManager().ComponentById(mNewEntities[mEntityLoaded]));
        if (entity != nullptr) {
          entity->EntityLoaded(mgr, info);
        }
        ++mEntityLoaded;
        // The next one might take as long.
        const float now = CStopwatch::ToSeconds(CStopwatch::Now() - start);
        if (now + (now - before) >= seconds) {
          break;
        }
      }
      if (mEntityLoaded == mNewEntities.size()) {
        if (mgr.GetInitPhase() == CStateManager::kIP_Done) {
          break;
        }
        if (mgr.PhysicsWorldIfAny() != nullptr) {
          mgr.PhysicsWorldIfAny()->InitialUpdate();
        }
        if (mgr.TouchManager() != nullptr) {
          mgr.TouchManager()->UpdateSortedLists(mgr);
        }
      }
    } else if (mConnected != mNewObjects.size()) {
      do {
        CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(mNewObjects[mConnected]);
        if (component != nullptr) {
          component->ConnectAreaFunctors(mgr);
        }
        ++mConnected;
      } while (mConnected < mNewObjects.size() && CStopwatch::ToSeconds(CStopwatch::Now() - start) < seconds);
    } else if (mAreaEntitiesLoaded != mSetLoaded) {
      while (mAreaEntitiesLoaded != mNewEntities.size()) {
        CEntityGOC* const entity =
            CEntityGOC::CastToPtr(mgr.ObjectManager().ComponentById(mNewEntities[mAreaEntitiesLoaded]));
        const float before = CStopwatch::ToSeconds(CStopwatch::Now() - start);
        if (entity != nullptr) {
          entity->AreaEntitiesLoaded(mgr);
        }
        ++mAreaEntitiesLoaded;
        const float now = CStopwatch::ToSeconds(CStopwatch::Now() - start);
        if (now + (now - before) >= seconds) {
          break;
        }
      }
      if (mAreaEntitiesLoaded == mNewEntities.size() &&
          area.HandleAdditionalLoadRequestCallbacks(
              mgr, seconds - CStopwatch::ToSeconds(CStopwatch::Now() - start))) {
        mNewObjects = rstl::vector< TUniqueId >();
        mNewEntities = rstl::vector< TUniqueId >();
      }
    }
  }
  return mNewEntities.empty();
}

void CGameAreaObject::DeleteAllObjectsRequest(CStateManager& mgr) {
  const TEntityList& entities = static_cast< const TEntityList& >(*mSmallLists[NGameObjectList::kSL_Entities]);
  for (CEntityGOC* it = entities.GetObjects().first(); it != nullptr; it = it->mLinkGameObject.mNext) {
    mgr.ObjectManager().DeleteEntityRequest(*it);
  }
}

rstl::ncrc_ptr< IGameObjectSmallList >& CGameAreaObject::GameObjectSmallList(uint list) { return mSmallLists[list]; }

const rstl::ncrc_ptr< IGameObjectSmallList >& CGameAreaObject::GetGameObjectSmallList(uint list) const {
  return mSmallLists[list];
}

ulong CGameAreaObject::GetObjectCount() const { return mSmallLists[NGameObjectList::kSL_Entities]->Size(); }
