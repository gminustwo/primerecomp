#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/CEntityRegistrationManager.hpp"
#include "MetroidPrime/IGameObjectSmallList.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGameArea;
class CStateManager;

// The objects of an area, as far as they are there. The names of the fields are guesses.
class CGameAreaObject {
public:
  explicit CGameAreaObject(TGameObjectSmallLists&& lists);
  ~CGameAreaObject();

  void AddObjects(CStateManager& mgr, CGameArea& area, const rstl::memory_array< const TUniqueId >& ids);
  // The same in pieces, while the area loads.
  void AddObjectsOverTime_AddObjectList(rstl::vector< TUniqueId >&& objects, rstl::vector< TUniqueId >&& entities);
  bool AddObjectsOverTime_Process(CStateManager& mgr, CGameArea& area, float seconds); // whether it is done
  void DeleteAllObjectsRequest(CStateManager& mgr);
  rstl::ncrc_ptr< IGameObjectSmallList >& GameObjectSmallList(uint list);
  const rstl::ncrc_ptr< IGameObjectSmallList >& GetGameObjectSmallList(uint list) const;
  ulong GetObjectCount() const;

  // The game inlines these; the names are guesses.
  inline const TGameObjectSmallLists& GetGameObjectSmallLists() const { return mSmallLists; }
  inline CEntityRegistrationManager& EntityRegistration() { return mEntityRegistration; }
  inline const CEntityRegistrationManager& GetEntityRegistration() const { return mEntityRegistration; }
  inline void SetLoaded() { mLoaded = true; }

private:
  rstl::vector< TUniqueId > mNewObjects;
  rstl::vector< TUniqueId > mNewEntities;
  int mSetLoaded; // how many have been through each of the steps
  int mEntityLoaded;
  int mConnected;
  int mAreaEntitiesLoaded;
  TGameObjectSmallLists mSmallLists; // by EGameObjectSmallList; those of the running game come after them
  CEntityRegistrationManager mEntityRegistration;
  bool mLoaded;
};
CHECK_SIZEOF(CGameAreaObject, 0x70);
