#pragma once

#include "Collision/CCollidableObject.hpp"
#include "Kyoto/Animation/CAnimCollisionPrim.hpp"
#include "Kyoto/CStringCRC32.hpp"
#include "Kyoto/Physics/NPhysicsTypes.hpp"
#include "MetroidPrime/CDamageInfo.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/fixed_allocator.hpp"
#include "rstl/map.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAABox;
class CCharacterPrimitivesCollisionGOC;
class CChar;
class CCollisionInfo;
class CCollisionInfoList;
class CCollisionMaterial;
class CDamageResult;
class CEntityGOC;
class CPhysicsObject;
class CPhysicsWorld;
class CStateManager;
class CTouchSetGOC;
class ICollisionFilter;
class IPrimitiveShape;
class ITouchableGOC;
struct SLdrCommonTouchData;
namespace NDamageUtil {
struct SDamageParameters;
}

// A group of a character's shapes: they follow its nodes, touch, collide and take damage together. Names of enumerators
// and fields are guesses.
class CCharacterPrimitiveSet {
public:
  enum ECollisionInteraction { kCI_TouchAndCollision, kCI_TouchOnly, kCI_CollisionOnly };
  enum ECanBeRidden { kCBR_No, kCBR_Yes };
  enum EIgnoreListMode { kILM_Off, kILM_WhileActive };
  enum EPositionUpdateType { kPUT_Move, kPUT_Teleport };

  struct SCharacterPrimitiveSetIds {
    inline SCharacterPrimitiveSetIds(TUniqueId primitive, uchar set) : mPrimitive(primitive), mSet(set) {}
    inline bool operator==(const SCharacterPrimitiveSetIds& other) const {
      return mPrimitive == other.mPrimitive && mSet == other.mSet;
    }

    TUniqueId mPrimitive;
    uchar mSet;
  };
  CHECK_SIZEOF(SCharacterPrimitiveSetIds, 8);

  struct SPrimitive {
    inline SPrimitive(TPhysicsObjectId id, const rstl::ncrc_ptr< CAnimCollisionPrimInst >& inst,
                      const rstl::ncrc_ptr< CCollidableObject >& collidable, int touchShape)
    : mPhysicsObjectId(id), mInst(inst), mCollidable(collidable), mTouchShape(touchShape) {}

    TPhysicsObjectId mPhysicsObjectId;
    rstl::ncrc_ptr< CAnimCollisionPrimInst > mInst;
    rstl::ncrc_ptr< CCollidableObject > mCollidable;
    int mTouchShape; // -1: none
  };
  CHECK_SIZEOF(SPrimitive, 0x30);

  struct SPrimitiveSortPredicate {
    inline bool operator()(const SPrimitive& a, const SPrimitive& b) const {
      return a.mPhysicsObjectId < b.mPhysicsObjectId;
    }
    inline bool operator()(const SPrimitive& a, const TPhysicsObjectId& b) const { return a.mPhysicsObjectId < b; }
    inline bool operator()(const TPhysicsObjectId& a, const SPrimitive& b) const { return a < b.mPhysicsObjectId; }
  };

  struct SIgnoreInfo {
    inline SIgnoreInfo() : mTime(0.f) {}
    inline explicit SIgnoreInfo(float time) : mTime(time) {}

    float mTime; // until it isn't ignored any more
  };

  CCharacterPrimitiveSet(CStateManager& mgr, CEntityGOC& entity, CChar& chr,
                         const rstl::vector< rstl::ncrc_ptr< CAnimCollisionPrimInst > >& prims,
                         ECollisionInteraction interaction, const SLdrCommonTouchData& touchData, const uchar& id,
                         const rstl::string& name, ECanBeRidden canBeRidden, int scaleNode, EIgnoreListMode ignoreListMode,
                         float ignoreOtherEntityTime, const rstl::optional_object< float, true >& ignoreTime);
  ~CCharacterPrimitiveSet();

  void Destroy(CStateManager& mgr);
  void SetActive(CStateManager& mgr, CChar& chr, bool active);
  void UpdatePrimitives(CStateManager& mgr, ECollisionInteraction interaction, CChar& chr, EPositionUpdateType type);
  void Update(CStateManager& mgr, float dt, ECollisionInteraction interaction, CChar& chr);
  void PostPhysicsUpdate(CStateManager& mgr, float dt);
  void CollidedWith(CStateManager& mgr, const TPhysicsObjectId& id, const CCollisionInfoList& list);
  void EvaluateCollisionResolutionResponse(CStateManager& mgr, const TPhysicsObjectId& id, const CCollisionInfoList& list,
                                           CCollisionInfoList& out, const CCollisionInfo& info, ITouchableGOC& other);
  void ApplyDamage(CStateManager& mgr, const NDamageUtil::SDamageParameters& parms, const CDamageInfo& info,
                   CDamageResult& result);

  void SetCollisionMaterial(CStateManager& mgr, const CCollisionMaterial& material);
  void SetCollisionFilter(CStateManager& mgr, const rstl::rc_ptr< ICollisionFilter >& filter);
  void SetCanBeRidden(CStateManager& mgr, bool canBeRidden);

  bool IsInIgnoreList(TUniqueId id) const;
  void AddToIgnoreList(TUniqueId id);
  void RemoveFromIgnoreList(TUniqueId id);
  float GetIgnoreOtherEntityTime() const;
  const rstl::optional_object< CDamageInfo > GetOptionalDamageInfo() const;

  const CPhysicsObject* GetPhysicsObject(const CStateManager& mgr) const;
  bool HasPhysicsObjectId(const TPhysicsObjectId& id) const;
  bool HasUniqueId(TUniqueId id) const;

  void SetBoundsUpdatedCallback(const TFunctorR< void, CStateManager&, const CAABox& >& callback);
  void
  ConnectTouchCallback(const TFunctorR< void, CStateManager&, const uchar, ITouchableGOC&, ITouchableGOC& >& callback);
  void
  ConnectCollidedWithCallback(const TFunctorR< void, CStateManager&, const uchar, const TPhysicsObjectId&, ITouchableGOC&,
                                               const CCollisionInfoList& >& callback);
  void ConnectApplyDamageCallback(const TFunctorR< void, CStateManager&, const uchar, const NDamageUtil::SDamageParameters&,
                                                   const CDamageInfo&, CDamageResult& >& callback);
  void ConnectEvaluateCollisionResolutionResponseCallback(
      const TFunctorR< void, CStateManager&, const uchar, const TPhysicsObjectId&, const CCollisionInfoList&,
                       CCollisionInfoList&, const CCollisionInfo&, ITouchableGOC&, ITouchableGOC& >& callback);
  void
  ConnectGetDamageInfoFunctor(const TFunctorR< const rstl::optional_object< CDamageInfo >, const uint >& functor);

  inline uchar GetId() const { return mId; }
  inline const CStringCRC32& GetName() const { return mName; }
  inline bool IsActive() const { return mActive; }
  inline bool IsIgnoreListEnabled() const { return mIgnoreListEnabled; }
  inline void SetIgnoreListEnabled(bool enabled) {
    mIgnoreListEnabled = enabled;
    if (!enabled) {
      ClearIgnoreList();
    }
  }
  inline void SetTargetEntityId(TUniqueId id) { mTargetEntityId = id; }
  inline CTouchSetGOC* TouchSetGOC() const { return mTouchSet; }
  inline CCharacterPrimitivesCollisionGOC* CollisionGOC() const { return mCollision; }

private:
  typedef rstl::fixed_allocator< 100, 40 > TIgnoreAllocator;
  typedef rstl::map< TUniqueId, SIgnoreInfo, rstl::less< TUniqueId >, TIgnoreAllocator > TIgnoreInfos;

  void Touch(CStateManager& mgr, ITouchableGOC& self, ITouchableGOC& other);
  void UpdatePrimitive(const SPrimitive& primitive, CPhysicsWorld& world, CTouchSetGOC* touchSet,
                       const IPrimitiveShape& shape, ECollisionInteraction interaction, CChar& chr,
                       EPositionUpdateType type);
  float GetPrimitiveScale(const CChar& chr, int node, const SPrimitive& primitive, const IPrimitiveShape& shape) const;

  inline void ClearIgnoreList() {
    mIgnoreList.clear();
    mNewlyIgnored.clear();
  }

  rstl::vector< SPrimitive > mPrimitives; // by their physics objects' ids
  TIgnoreInfos mIgnoreList;
  TIgnoreAllocator::memory mIgnoreMemory;
  rstl::reserved_vector< TUniqueId, 100 > mNewlyIgnored; // they go into mIgnoreList with the next Update
  TUniqueId mTargetEntityId;                             // the only one that isn't ignored, if there is one
  TSignalR< void, CStateManager&, const uchar, ITouchableGOC&, ITouchableGOC& > mTouched;
  TSignalR< void, CStateManager&, const uchar, const TPhysicsObjectId&, ITouchableGOC&, const CCollisionInfoList& >
      mCollidedWith;
  TSignalR< void, CStateManager&, const uchar, const NDamageUtil::SDamageParameters&, const CDamageInfo&, CDamageResult& >
      mApplyDamage;
  TSignalR< void, CStateManager&, const uchar, const TPhysicsObjectId&, const CCollisionInfoList&, CCollisionInfoList&,
            const CCollisionInfo&, ITouchableGOC&, ITouchableGOC& >
      mEvaluateResponse;
  TFunctorR< void, CStateManager&, const CAABox& > mBoundsUpdated;
  rstl::single_ptr< ISlot > mTouchSetSlot;
  rstl::single_ptr< ISlot > mTouchedSlot;
  rstl::single_ptr< ISlot > mCollidedWithSlot;
  rstl::single_ptr< ISlot > mApplyDamageSlot;
  rstl::single_ptr< ISlot > mEvaluateResponseSlot;
  TFunctorR< const rstl::optional_object< CDamageInfo >, const uint > mGetDamageInfo;
  ECollisionInteraction mInteraction;
  CTouchSetGOC* mTouchSet;
  CCharacterPrimitivesCollisionGOC* mCollision;
  TUniqueId mTouchSetId;
  TUniqueId mCollisionId;
  uchar mId;
  CStringCRC32 mName;
  int mScaleNode; // -1: none
  EIgnoreListMode mIgnoreListMode;
  float mIgnoreOtherEntityTime;
  rstl::optional_object< float, true > mIgnoreTime;
  bool mActive;
  bool mIgnoreListEnabled;

  static inline void CheckOffsets() {
    CHECK_OFFSETOF(CCharacterPrimitiveSet, mTargetEntityId, 0x1494);
    CHECK_OFFSETOF(CCharacterPrimitiveSet, mBoundsUpdated, 0x1538);
    CHECK_OFFSETOF(CCharacterPrimitiveSet, mInteraction, 0x15a0);
    CHECK_OFFSETOF(CCharacterPrimitiveSet, mIgnoreTime, 0x15d4);
    CHECK_OFFSETOF(CCharacterPrimitiveSet, mActive, 0x15dc);
  }
};
CHECK_SIZEOF(CCharacterPrimitiveSet, 0x15e0);
