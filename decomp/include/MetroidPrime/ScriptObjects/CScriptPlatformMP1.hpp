#pragma once

#include "Collision/COBBoxCollisionTree.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptActorMP1.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CFluidPlaneMP1;

// Moves from waypoint to waypoint and takes along what stands on it (its riders) and what the level ties to it (its
// slaves).
class CScriptPlatformMP1 : public CPhysicsActorMP1 {
public:
  typedef rstl::reserved_vector< TUniqueId, 1024 > TIdList; // the game calls it TEntityList

  struct SRiders {
    SRiders(TUniqueId id, const CTransform4f& xf);
    inline bool operator==(TUniqueId id) const { return mId == id; } // a guess: always inlined

    TUniqueId mId;
    float mDecayTimer;
    CTransform4f mTransform; // from the platform's
  };

  CScriptPlatformMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& model,
                     const CActorParametersMP1& actor, const CAABox& box, float speed, bool detectCollision,
                     const CHealthInfoMP1& health, const CDamageVulnerabilityMP1& vulnerability,
                     const rstl::optional_object< TLockedToken< COBBoxCollisionTree > >& dcln, float xrayAlpha,
                     NActorMP1::EReceiveDecal receiveDecal, bool rainSplashes, int maxRainSplashes, int rainGenRate,
                     float f3, bool b1, bool b2, bool b3, bool b4, bool b5);
  ~CScriptPlatformMP1() override;

  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId id, CStateManager& mgr) override;
  void PreThink(float dt, CStateManager& mgr) override;
  void PreRender(CStateManager& mgr, const CFrustumPlanes& frustum) override;
  void Render(const CStateManager& mgr) const override;
  CHealthInfoMP1* HealthInfo(CStateManager& mgr) override;
  const CDamageVulnerabilityMP1* GetDamageVulnerability() const override;
  bool RS14_ForceFailCanDamageTest() const override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;
  CVector3f GetOrbitPosition(const CStateManager& mgr) const override;
  CVector3f GetAimPosition(const CStateManager& mgr, float dt) const override;
  CAABox GetSortingBounds(const CStateManager& mgr) const override;
  void MaterialListChanged(CStateManager& mgr) override;
  EDecalClassification GetDecalClassification() const override;
  rstl::ncrc_ptr< CCollidableObject > GetCollisionPrimitive() const override;
  CTransform4f GetPrimitiveTransform() const override;
  virtual void SplashThink(const CAABox& box, const CFluidPlaneMP1& fluid, float dt, CStateManager& mgr) const;
  virtual CQuaternion MovePlatform(float dt, CStateManager& mgr, CVector3f& moved);

  TUniqueId GetWaypoint(CStateManager& mgr);
  TUniqueId GetNext(TUniqueId id, CStateManager& mgr);
  void UpdateDecalFlags();

  static void AddRider(rstl::vector< SRiders >& riders, TUniqueId rider, const CPhysicsActorMP1* ridee,
                       CStateManager& mgr);
  static TIdList BuildNearListFromRiders(CStateManager& mgr, const rstl::vector< SRiders >& riders);
  static void DecayRiders(rstl::vector< SRiders >& riders, float dt, CStateManager& mgr);
  static void MoveRiders(CStateManager& mgr, float dt, bool active, rstl::vector< SRiders >& riders,
                         rstl::vector< SRiders >& collided, const CTransform4f& oldXf, const CTransform4f& newXf,
                         const CVector3f& dragDelta, CQuaternion rotDelta, bool b);
  bool IsRider(TUniqueId id) const;

  // What stands on it moves along.
  void AddSlave(TUniqueId id, CStateManager& mgr);
  void RemoveSlave(TUniqueId id, CStateManager& mgr);
  bool IsSlave(TUniqueId id) const;
  void BuildSlaveList(CStateManager& mgr);
  void DragSlave(CStateManager& mgr, TIdList& moved, CActorMP1* actor, const CVector3f& delta);
  void DragSlaves(CStateManager& mgr, TIdList& moved, const CVector3f& delta);
  static bool IsInMovedList(TUniqueId id, const TIdList& moved);

  void SetDamageVulnerability(const CDamageVulnerabilityMP1& vulnerability);
  inline void SetXrayDrawFlags(bool set) { mSetXrayDrawFlags = set; }

  // The game inlines these; the names are the GameCube game's or guesses.
  inline void SetDriverId(TUniqueId id) { mDriverId = id; }
  inline bool GetCanBeRidden() const { return !mCannotBeRidden; }
  inline bool HasComplexCollision() const { return mCollisionTree.get() != nullptr; }
  inline const rstl::vector< SRiders >& GetStaticSlaves() const { return mSlavesStatic; }
  inline rstl::vector< SRiders >& StaticSlaves() { return mSlavesStatic; }
  inline rstl::vector< SRiders >& DynamicSlaves() { return mSlavesDynamic; }
  inline void SetControlledAnimation(bool controlled) { mControlledAnimation = controlled; }

private:
  TUniqueId mCurrentWaypoint;
  TUniqueId mTargetWaypoint;
  float mCurrentSpeed;
  float mMoveDelay;
  float mCollisionRecoverDelay;
  float mFadeInTime;
  float mFadeOutTime;
  CVector3f mDragDelta;
  CQuaternion mRotDelta;
  CHealthInfoMP1 mInitialHealth;
  CHealthInfoMP1 mHealth;
  CDamageVulnerabilityMP1 mDamageVulnerability;
  rstl::optional_object< TLockedToken< COBBoxCollisionTree > > mTreeToken;
  rstl::ncrc_ptr< CCollidableObject > mCollisionTree;
  rstl::vector< SRiders > mRiders;
  rstl::vector< SRiders > mSlavesStatic;
  rstl::vector< SRiders > mSlavesDynamic;
  float mXrayAlpha;
  int mMaxRainSplashes;
  int mRainGenRate;
  TUniqueId x4d4_;
  float x4d8_;
  TUniqueId x4dc_;
  bool mDead : 1;
  bool mControlledAnimation : 1; // something else sets its animation's time
  bool mDetectCollision : 1;
  bool mSquishedRider : 1;
  bool mRainSplashes : 1;
  bool mSetXrayDrawFlags : 1;
  bool x4e0_6_ : 1;
  bool x4e0_7_ : 1; // from the actor's parameters
  bool x4e0_8_ : 1;
  bool x4e0_9_ : 1;
  bool x4e0_10_ : 1;
  bool mCannotBeRidden : 1;
  TUniqueId mDriverId;
  NActorMP1::EReceiveDecal mReceiveDecal;

  friend struct SScriptPlatformMP1Layout;
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SScriptPlatformMP1Layout {
  CHECK_OFFSETOF(CScriptPlatformMP1, mCurrentWaypoint, 0x3b4);
  CHECK_OFFSETOF(CScriptPlatformMP1, mDragDelta, 0x3d0);
  CHECK_OFFSETOF(CScriptPlatformMP1, mInitialHealth, 0x3ec);
  CHECK_OFFSETOF(CScriptPlatformMP1, mDamageVulnerability, 0x404);
  CHECK_OFFSETOF(CScriptPlatformMP1, mTreeToken, 0x46c);
  CHECK_OFFSETOF(CScriptPlatformMP1, mCollisionTree, 0x488);
  CHECK_OFFSETOF(CScriptPlatformMP1, mRiders, 0x498);
  CHECK_OFFSETOF(CScriptPlatformMP1, mXrayAlpha, 0x4c8);
  CHECK_OFFSETOF(CScriptPlatformMP1, mDriverId, 0x4e4);
  CHECK_OFFSETOF(CScriptPlatformMP1, mReceiveDecal, 0x4e8);
};
#pragma clang diagnostic pop
CHECK_SIZEOF(CScriptPlatformMP1, 0x500);
