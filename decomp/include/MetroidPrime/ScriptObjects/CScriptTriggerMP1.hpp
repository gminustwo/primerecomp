#pragma once

#include "Kyoto/Math/CAABox.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "rstl/list.hpp"
#include "types.h"

// Tells others who comes in and goes out of a box, and can hurt or push who is inside.
class CScriptTriggerMP1 : public CActorMP1 {
public:
  enum ETriggerFlags {
    kTFL_None = 0,
    kTFL_DetectPlayer = (1 << 0),
    kTFL_DetectAI = (1 << 1),
    kTFL_DetectProjectiles1 = (1 << 2),
    kTFL_DetectProjectiles2 = (1 << 3),
    kTFL_DetectProjectiles3 = (1 << 4),
    kTFL_DetectProjectiles4 = (1 << 5),
    kTFL_DetectBombs = (1 << 6),
    kTFL_DetectPowerBombs = (1 << 7),
    kTFL_DetectProjectiles5 = (1 << 8),
    kTFL_DetectProjectiles6 = (1 << 9),
    kTFL_DetectProjectiles7 = (1 << 10),
    kTFL_KillOnEnter = (1 << 11),
    kTFL_DetectMorphedPlayer = (1 << 12),
    kTFL_UseCollisionImpulses = (1 << 13),
    kTFL_DetectCamera = (1 << 14),
    kTFL_UseBooleanIntersection = (1 << 15),
    kTFL_DetectUnmorphedPlayer = (1 << 16),
    kTFL_BlockEnvironmentalEffects = (1 << 17),
    kTFL_DetectMorphingPlayer = (1 << 18) // new; the name is a guess
  };

  // Somebody inside.
  class CObjectTracker {
  public:
    inline CObjectTracker(TUniqueId id) : mId(id) {}

    inline TUniqueId GetObjectId() const { return mId; }

  private:
    TUniqueId mId;
  };
  typedef rstl::list< CObjectTracker > TInhabitants;

  CScriptTriggerMP1(const CEntityInfoMP1& info, const CVector3f& pos, const CAABox& bounds,
                    const CDamageInfoMP1& damage, const CVector3f& forceField, uint triggerFlags,
                    bool deactivateOnEntered, bool deactivateOnExited, bool pushWalkingPlayer,
                    bool setVelocity);
  ~CScriptTriggerMP1() override;

  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;
  void Touch(CActorMP1& other, CStateManager& mgr) override;
  virtual void InhabitantAdded(CActorMP1& actor, CStateManager& mgr);
  virtual void InhabitantIdle(CActorMP1& actor, CStateManager& mgr);
  virtual void InhabitantExited(CActorMP1& actor, CStateManager& mgr);
  virtual void InhabitantRejected(CActorMP1& actor, CStateManager& mgr);
  virtual void TestCameraPositionImpl(CStateManager& mgr);

  CObjectTracker* FindObject(TUniqueId id);
  void SetPlayerInside(CStateManager& mgr, bool inside);
  CAABox GetTriggerBoundsWR() const;
  void UpdateInhabitants(CStateManager& mgr, float dt);
  void TestCameraPosition(CStateManager& mgr);
  TInhabitants& GetInhabitants();
  const TInhabitants& GetInhabitants() const;

  // The names are the GameCube game's.
  inline const CAABox& GetTriggerBounds() const { return mBounds; }
  inline void SetTriggerBounds(const CAABox& bounds) { mBounds = bounds; }
  inline const CDamageInfoMP1& GetDamageInfo() const { return mDamageInfo; }
  inline CDamageInfoMP1& DamageInfo() { return mDamageInfo; }
  inline uint GetTriggerFlags() const { return mTriggerFlags; }
  inline bool CameraInside() const { return mCameraInside; }
  inline const CVector3f& GetForceField() const { return mForceField; }
  inline float GetForceMagnitude() const { return mForceMagnitude; }
  inline void SetForceField(const CVector3f& force) {
    mForceField = force;
    mForceMagnitude = force.Magnitude();
  }
  inline bool GetPlayerInside() const { return mPlayerInside; } // the name is a guess
  inline bool GetTestsCamera() const { return x26c_0_; } // the name is a guess
  inline void SetTestsCamera(bool tests) { x26c_0_ = tests; } // like the last one

private:
  TInhabitants mInhabitants;
  CDamageInfoMP1 mDamageInfo;
  CVector3f mForceField;
  float mForceMagnitude;
  uint mTriggerFlags;
  CAABox mBounds;
  bool x26c_0_ : 1; // the camera is tested even without the flag for it
  bool mCameraInside : 1;
  bool mDeactivateOnEntered : 1;
  bool mDeactivateOnExited : 1;
  bool mPlayerInside : 1;
  bool mPlayerDamaged : 1; // it has pushed a sustained damage to the player
  // New; the names are guesses. The force moves a player who walks, too, and it is a velocity that
  // is set instead of a force.
  bool mPushWalkingPlayer : 1;
  bool mSetVelocity : 1;

  friend struct SScriptTriggerMP1Layout;
};
CHECK_SIZEOF(CScriptTriggerMP1, 0x280);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SScriptTriggerMP1Layout {
  CHECK_OFFSETOF(CScriptTriggerMP1, mInhabitants, 0x1e8);
  CHECK_OFFSETOF(CScriptTriggerMP1, mDamageInfo, 0x210);
  CHECK_OFFSETOF(CScriptTriggerMP1, mBounds, 0x254);
};
#pragma clang diagnostic pop
