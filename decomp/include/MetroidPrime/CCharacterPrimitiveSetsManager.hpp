#pragma once

#include "MetroidPrime/CCharacterPrimitiveSet.hpp"
#include "rstl/bit_vector.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "types.h"

class CTraceObjectGOC;

// All sets of shapes a character has. 0xff as a set's id stands for all of them, 0xfe for none. Names are guesses.
class CCharacterPrimitiveSetsManager {
public:
  enum { kAllSets = 0xff, kNoSet = 0xfe };

  CCharacterPrimitiveSetsManager(CTraceObjectGOC* trace, CEntityGOC& entity, CChar& chr);
  ~CCharacterPrimitiveSetsManager();

  void ReserveNumberOfPrimitiveSets(uint count);
  void Shutdown(CStateManager& mgr);
  uchar AddPrimitiveSet(CStateManager& mgr, const rstl::string& name,
                        CCharacterPrimitiveSet::ECollisionInteraction interaction, const SLdrCommonTouchData& touchData,
                        CCharacterPrimitiveSet::EIgnoreListMode ignoreListMode, float ignoreOtherEntityTime,
                        const rstl::optional_object< float, true >& ignoreTime,
                        CCharacterPrimitiveSet::ECanBeRidden canBeRidden, const rstl::string& scaleNode);
  void Resume(CStateManager& mgr);
  void Suspend(CStateManager& mgr);

  uchar GetPrimitiveSetIdByName(const CStringCRC32& name) const;
  bool HasPrimitiveSetWithName(const CStringCRC32& name) const;
  void ActivateSet(CStateManager& mgr, uchar set);
  void ActivateSet(CStateManager& mgr, const CStringCRC32& name);
  void DeactivateSet(CStateManager& mgr, uchar set);
  void DeactivateSet(CStateManager& mgr, const CStringCRC32& name);
  bool IsSetActive(uchar set) const;
  bool IsSetActive(const CStringCRC32& name) const;
  void SetIgnoreListEnabled(uchar set, bool enabled);
  bool IsIgnoreListEnabled(uchar set);
  bool IsInIgnoreList(uchar set, TUniqueId id) const;
  void AddToIgnoreList(uchar set, TUniqueId id);
  void SetTargetEntityId(uchar set, TUniqueId id);

  void Update(CStateManager& mgr, float dt, CCharacterPrimitiveSet::ECollisionInteraction interaction);
  void PostPhysicsUpdate(CStateManager& mgr, float dt);
  void SetCollisionMaterial(CStateManager& mgr, uchar set, const CCollisionMaterial& material);
  void SetCollisionFilter(CStateManager& mgr, uchar set, const rstl::rc_ptr< ICollisionFilter >& filter);
  void SetCanBeRidden(CStateManager& mgr, uchar set, bool canBeRidden);
  void EvaluateCollisionResolutionResponse(CStateManager& mgr, const TPhysicsObjectId& id, const CCollisionInfoList& list,
                                           CCollisionInfoList& out, const CCollisionInfo& info, ITouchableGOC& other);
  void CollidedWith(CStateManager& mgr, CCharacterPrimitivesCollisionGOC& collision, const CCollisionInfoList& list);
  // Whether one of its sets is meant; it takes the damage unless it is in sets already.
  bool ApplyDamage(CStateManager& mgr, const NDamageUtil::SDamageParameters& parms, const CDamageInfo& info,
                   CDamageResult& result,
                   rstl::growable_reserved_vector< CCharacterPrimitiveSet::SCharacterPrimitiveSetIds, 32 >& sets);
  uchar GetPrimitiveSetIdContainingPrimitive(TUniqueId id) const;
  uchar GetPrimitiveSetIdForPhysicsObjectId(TPhysicsObjectId id) const;

  void ConnectBoundsUpdatedCallback(uchar set, const TFunctorR< void, CStateManager&, const CAABox& >& callback);
  void ConnectTouchCallback(
      uchar set, const TFunctorR< void, CStateManager&, const uchar, ITouchableGOC&, ITouchableGOC& >& callback);
  void
  ConnectCollidedWithCallback(uchar set, const TFunctorR< void, CStateManager&, const uchar, const TPhysicsObjectId&,
                                                          ITouchableGOC&, const CCollisionInfoList& >& callback);
  void ConnectApplyDamageCallback(uchar set,
                                  const TFunctorR< void, CStateManager&, const uchar, const NDamageUtil::SDamageParameters&,
                                                   const CDamageInfo&, CDamageResult& >& callback);
  void ConnectEvaluateCollisionResolutionResponseCallback(
      uchar set, const TFunctorR< void, CStateManager&, const uchar, const TPhysicsObjectId&, const CCollisionInfoList&,
                                  CCollisionInfoList&, const CCollisionInfo&, ITouchableGOC&, ITouchableGOC& >& callback);
  void ConnectGetOptionalDamageInfoFunctor(
      uchar set, const TFunctorR< const rstl::optional_object< CDamageInfo >, const uint >& functor);

  CTouchSetGOC* TouchSetGOC(uchar set);
  const CTouchSetGOC* GetTouchSetGOC(uchar set) const;
  CCharacterPrimitivesCollisionGOC* CollisionGOC(uchar set);
  const CPhysicsObject* GetPrimitiveSetPhysicsObject(const CStateManager& mgr, uchar set) const;

private:
  struct SRange {
    inline SRange(ulong begin, ulong end) : mBegin(begin), mEnd(end) {}
    inline bool empty() const { return mBegin == mEnd; }

    ulong mBegin;
    ulong mEnd;
  };
  struct SSetOrder {
    inline bool operator()(const rstl::ncrc_ptr< CCharacterPrimitiveSet >& a, uchar b) const { return a->GetId() < b; }
    inline bool operator()(uchar a, const rstl::ncrc_ptr< CCharacterPrimitiveSet >& b) const { return a < b->GetId(); }
  };
  typedef rstl::vector< rstl::ncrc_ptr< CCharacterPrimitiveSet > > TSets;

  SRange FindSets(uchar set) const;

  CEntityGOC& mEntity;
  CChar& mChar;
  TSets mSets; // by their ids
  uchar mNextId;
  rstl::bit_vector< rstl::vector< uint > > mWasActive; // while suspended
  bool mSuspended;
};
CHECK_SIZEOF(CCharacterPrimitiveSetsManager, 0x48);
