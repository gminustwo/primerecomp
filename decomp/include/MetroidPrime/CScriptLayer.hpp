#pragma once

#include "Kyoto/CGuid.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/ScriptTypes.hpp"
#include "rstl/functional.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/key_value_vector.hpp"
#include "rstl/owned_memory.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGameArea;
class CGameObjectComponent;
class CInputStream;
class CScriptDataCache;
class CStateManager;
template < typename Id, uint Count >
class CValueVersionIdManagerProxy;

namespace NGeneration {
struct SGenerationInfo;
} // namespace NGeneration
namespace NScriptLoader {
enum ECloneInstanceData : int;
} // namespace NScriptLoader

// The objects of an area that come and go together. The names of the fields are guesses.
class CScriptLayer {
public:
  typedef rstl::shared_owned_memory_allocator< rstl::rmemory_allocator > allocator;
  typedef rstl::growable_reserved_vector< CGameObjectComponent*, 16 > TObjects;
  enum EResetOnActivation { kROA_No, kROA_Yes };
  typedef CValueVersionIdManagerProxy< TUniqueId, 65534 > TIdManager;
  enum ENotifyEntityActivationStateChanged { kNEA_No, kNEA_Yes };

  // A piece of the area's data.
  struct SDataInfo {
    ulong mStart;
    ulong mSize;
  };
  typedef rstl::key_value_vector< CGuid, SDataInfo, rstl::less< CGuid >, allocator > TGeneratedData;

  CScriptLayer(rstl::owned_memory_arena_allocator&& memory, const CGuid& id, TGeneratedData&& generated,
               ushort objects, const SDataInfo& data, rstl::vector< CGuid, allocator >&& loadUnits,
               const CGuid& reloadSet, EResetOnActivation reset);

  static rstl::single_ptr< CScriptLayer > FromStream(CInputStream& in);

  bool IsLoaded() const;
  // One that is reset when it's activated has its objects only while it's active.
  void LoadLayer(const CScriptDataCache& cache, const CObjectId& area, NScriptLoader::ECloneInstanceData clone,
                 const uchar* data, TIdManager& ids);
  bool UnloadLayer(CStateManager& mgr, uint most);
  bool IsActive() const;
  bool IsConstructed() const;
  void ConstructScriptObjectsIfNecessary(const CScriptDataCache& cache, const CObjectId& area,
                                         NScriptLoader::ECloneInstanceData clone, const uchar* data, TIdManager& ids,
                                         TObjects& out);
  bool DestructScriptObjects(CStateManager& mgr, uint most);
  void ResetDestructionProgressionMarkers();
  void GenerateObject(const CScriptDataCache& cache, CStateManager& mgr, CGameArea& area, TUniqueId id,
                      const NGeneration::SGenerationInfo& generation, const CGuid& object, const uchar* data,
                      bool generated, bool active, TObjects& out) const;

  bool AddActiveRequest(const CScriptDataCache& cache, CStateManager& mgr, CGameArea& area, const uchar* data);
  bool RemoveActiveRequest(CStateManager& mgr);
  void NotifyAreaActiveStateChanged(CStateManager& mgr, bool active);
  void RefreshEntityActiveState(CStateManager& mgr);
  bool ProcessUnregisteredComponents(CStateManager& mgr, CGameArea& area, float seconds);

  // The game inlines these; the names are guesses.
  inline const CGuid& GetId() const { return mId; }
  inline const rstl::vector< CGuid, allocator >& GetLoadUnits() const { return mLoadUnits; }
  inline const rstl::vector< TUniqueId, allocator >& GetObjects() const { return mObjects; }
  inline const CGuid& GetReloadSet() const { return mReloadSet; }

  inline const TObjects& GetUnregistered() const { return mUnregistered; } // a guess

private:
  static void ParseGeneratedData(ushort count, CInputStream& in, ulong size, TGeneratedData& out);
  void NotifyActiveStateChange(CStateManager& mgr, ENotifyEntityActivationStateChanged notify);

  rstl::owned_memory_arena_allocator mMemory; // what the vectors here are in
  CGuid mId;
  TGeneratedData mGeneratedData; // objects that are only made on demand
  SDataInfo mData;
  rstl::vector< TUniqueId, allocator > mObjects;
  char xc0_[8]; // never written: surely what compares the ids
  rstl::vector< CGuid, allocator > mLoadUnits;
  CGuid mReloadSet;
  bool mResetOnActivation;
  int mActiveRequests;
  bool mLoaded;
  bool mConstructed;
  bool mEverConstructed;
  bool mUnloading;
  bool mAreaActive;
  const TUniqueId* mObjectsLeft; // to destroy
  const CGuid* mGeneratedLeft;
  int mNextUnregistered;
  TObjects mUnregistered;
};
CHECK_SIZEOF(CScriptLayer, 0x1d0);
