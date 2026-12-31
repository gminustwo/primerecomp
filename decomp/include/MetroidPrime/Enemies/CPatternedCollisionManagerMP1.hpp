#pragma once

#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/CCollisionActorManagerMP1.hpp"
#include "MetroidPrime/ScriptTypes.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/listpool.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CCollisionActorMP1;
class CDamageVulnerabilityMP1;
class CHealthInfoMP1;

// New in Remastered: owns an enemy's sets of collision actors and hears their messages for it.
class CPatternedCollisionManagerMP1 {
public:
  // The values' names are guesses.
  enum EActivationState { kAS_Invalid = -1, kAS_Off, kAS_Suspended, kAS_Active };
  enum EMaterialAdd { kMA_Add, kMA_Remove };
  enum { kAllSets = 0xff, kNoSet = 0xfe }; // instead of a set's id

  struct SCollisionSet {
    SCollisionSet(const rstl::auto_ptr< CCollisionActorManagerMP1 >& manager,
                  CCollisionActorManagerMP1::EUpdateOptions options, uchar id,
                  EActivationState state);
    ~SCollisionSet();

    rstl::auto_ptr< CCollisionActorManagerMP1 > mManager;
    CCollisionActorManagerMP1::EUpdateOptions mUpdateOptions;
    uchar mId;
    EActivationState mState;
  };
  struct SDamageMessageInfo {
    SDamageMessageInfo(int a, TUniqueId b);

    int x0_;
    TUniqueId x4_;
  };
  struct SSetRange {
    int mBegin;
    int mEnd;
  };

  CPatternedCollisionManagerMP1();
  ~CPatternedCollisionManagerMP1();

  uchar AddCollisionSet(const rstl::auto_ptr< CCollisionActorManagerMP1 >& manager,
                        CCollisionActorManagerMP1::EUpdateOptions options); // the set's id
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr);
  EActivationState GetActivationState(uchar set) const;
  void Activate(CStateManager& mgr, uchar set);
  void Suspend(CStateManager& mgr, uchar set);
  void Deactivate(CStateManager& mgr, uchar set);
  void Destroy(CStateManager& mgr);
  void ProcessAIUpdateDisabled(CStateManager& mgr);
  void Remove(CStateManager& mgr, uchar set);
  void SetPhysicsActive(CStateManager& mgr, bool active, uchar set);
  bool GetPhysicsActive(uchar set) const;
  void Update(CStateManager& mgr, float dt);
  void SetCollisionSetUpdateOption(CCollisionActorManagerMP1::EUpdateOptions options, uchar set);
  void SetCollisionSetHealth(CStateManager& mgr, uchar set, const CHealthInfoMP1& health);
  void SetCollisionSetVulnerability(CStateManager& mgr, uchar set, const CDamageVulnerabilityMP1& vulnerability);
  void SetCollisionSetMaterial(CStateManager& mgr, uchar set, EMaterialTypesMP1 material, EMaterialAdd add);
  void SetCollisionSetMaterials(CStateManager& mgr, uchar set, const CMaterialListMP1& materials, EMaterialAdd add);
  void SetCollisionSetMaterialFilter(CStateManager& mgr, uchar set, const CMaterialFilterMP1& filter);
  void SetCollisionSetMaterialFilterExclude(CStateManager& mgr, uchar set, const CMaterialListMP1& materials,
                                            EMaterialAdd add);
  void SetCollisionSetExtendedTouchBounds(CStateManager& mgr, uchar set, const CVector3f& bounds);
  void SetCollisionSetIgnoreLineOfSightWhenExcludingSelf(CStateManager& mgr, uchar set, bool ignore);
  void SetMaterialFilter(CStateManager& mgr, const CMaterialFilterMP1& filter);
  void SetMaterialFilterExclude(CStateManager& mgr, const CMaterialListMP1& materials, EMaterialAdd add);
  CCollisionActorManagerMP1* CollisionActorManager(uchar set);
  const CCollisionActorManagerMP1* GetCollisionActorManager(uchar set) const;
  CCollisionActorMP1* CollisionActor(CStateManager& mgr, uint index, uchar set);
  const CCollisionActorMP1* GetCollisionActor(const CStateManager& mgr, uint index, uchar set) const;
  uint GetNumCollisionActors(uchar set) const;
  uchar FindCollisionActor(TUniqueId actor) const; // the id of its set, or kNoSet
  bool AcceptDamageMessage(int a, TUniqueId b);    // whether it is the first of these since the last update

private:
  struct SSetById {
    inline bool operator()(const SCollisionSet& set, uchar id) const { return set.mId < id; }
    inline bool operator()(uchar id, const SCollisionSet& set) const { return id < set.mId; }
  };

  SSetRange FindSets(uchar set) const; // indices; all of them for kAllSets, none for one that isn't there
  SCollisionSet* FindOneSet(uchar set); // null for kAllSets
  inline const SCollisionSet* GetOneSet(uchar set) const {
    return const_cast< CPatternedCollisionManagerMP1* >(this)->FindOneSet(set);
  }

  uchar mNextId;
  rstl::vector< SCollisionSet > mSets; // by their ids
  rstl::listpool< SDamageMessageInfo, 4 > mDamageMessages;

  friend struct SPatternedCollisionManagerMP1Layout;
};
CHECK_SIZEOF(CPatternedCollisionManagerMP1, 0x48);
CHECK_SIZEOF(CPatternedCollisionManagerMP1::SCollisionSet, 0x20);

struct SPatternedCollisionManagerMP1Layout {
  CHECK_OFFSETOF(CPatternedCollisionManagerMP1, mSets, 0x8);
  CHECK_OFFSETOF(CPatternedCollisionManagerMP1, mDamageMessages, 0x18);
};
