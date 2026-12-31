#pragma once
#include "Collision/CIncludeCollisionFilter.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/Weapons/CGameProjectileMP1.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CRayCastResultMP1;

// A weapon that is a beam from where it is fired to what it hits.
class CBeamProjectileMP1 : public CGameProjectileMP1 {
public:
  enum EDamageType {
    kDT_None,
    kDT_Actor,
    kDT_World,
  };

  // New in Remastered: a sphere that looks for an actor where the beam itself finds none.
  struct SSphereCastData {
    CIncludeCollisionFilter mFilter;
    float mRadius;
  };

  CBeamProjectileMP1(const CStateManager& mgr, const CEntityInfoMP1& info,
                     const TToken< CWeaponDescription >& desc, CGameArea& area,
                     const rstl::string& name, EWeaponType type, const CTransform4f& xf,
                     int maxLength, float beamRadius, float travelSpeed,
                     EMaterialTypesMP1 excludeMaterial, const CDamageInfoMP1& damage,
                     TUniqueId owner, uint attribs, bool growingBeam);
  ~CBeamProjectileMP1() override {}

  void* TypesMatch(int type) const override;
  void CalculateRenderBounds() override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;
  void Touch(CActorMP1& actor, CStateManager& mgr) override;
  virtual void UpdateFx(const CTransform4f& xf, float dt, CStateManager& mgr);
  virtual void ResetBeam(CStateManager& mgr, bool fullReset);
  virtual void Fire(const CTransform4f& xf, CStateManager& mgr, bool xRayGhost) = 0;

  void SetCollisionResultData(EDamageType type, const CRayCastResultMP1& result, TUniqueId id);
  CActorMP1* SweepSphereForNewActor(CStateManager& mgr, const CVector3f& start,
                                    const CVector3f& end, const TUniqueId& hitId,
                                    const SSphereCastData& data);
  CVector3f RS14_GetClosestPositionToTarget(const CVector3f& target) const;
  CVector3f RS14_GetClosestPositionToCamera(const CStateManager& mgr) const;
  CVector3f RS14_GetPercentagePositionFromOrigin(float percentage) const;

  // The names are the GameCube game's.
  inline void CauseDamage(bool b) { mEnableTouchDamage = b; }
  inline EDamageType GetDamageType() const { return mDamageType; }
  inline const CVector3f& GetCurrentPos() const { return mCollisionPoint; }
  inline const CVector3f& GetSurfaceNormal() const { return mCollisionNormal; }
  inline const CTransform4f& GetBeamTransform() const { return mXf; }
  inline float GetCurrentLength() const { return mBeamLength; }
  inline float GetMaxLength() const { return mMaxLength; }
  inline float GetInvMaxLength() const { return mInvMaxLength; }
  inline float GetMaxRadius() const { return mBeamRadius; }
  inline TUniqueId GetCollisionActorId() const { return mCollisionActorId; }
  inline const rstl::reserved_vector< CVector3f, 8 >& GetPointCache() const { return mPointCache; }
  inline rstl::reserved_vector< CVector3f, 8 >& PointCache() { return mPointCache; }
  inline void SetSphereCastData(const SSphereCastData& data) { mSphereCastData = data; }

private:
  int mIntMaxLength;
  float mMaxLength;
  float mInvMaxLength;
  float mBeamRadius;
  EDamageType mDamageType;
  TUniqueId mCollisionActorId;
  float mIntBeamLength;
  float mBeamLength;
  float mTravelSpeed;
  CVector3f mCollisionNormal;
  CVector3f mCollisionPoint;
  CTransform4f mXf;
  CAABox mBeamBounds; // in its own space
  CAABox mBeamWorldBounds;
  rstl::reserved_vector< CVector3f, 10 > x498_;
  rstl::reserved_vector< CVector3f, 8 > mPointCache;
  bool mGrowingBeam : 1;
  bool mEnableTouchDamage : 1;
  rstl::optional_object< SSphereCastData > mSphereCastData;

  friend struct SBeamProjectileMP1Layout;
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SBeamProjectileMP1Layout {
  CHECK_OFFSETOF(CBeamProjectileMP1, mIntMaxLength, 0x3fc);
  CHECK_OFFSETOF(CBeamProjectileMP1, mCollisionActorId, 0x410);
  CHECK_OFFSETOF(CBeamProjectileMP1, mXf, 0x438);
  CHECK_OFFSETOF(CBeamProjectileMP1, x498_, 0x498);
  CHECK_OFFSETOF(CBeamProjectileMP1, mPointCache, 0x514);
  CHECK_OFFSETOF(CBeamProjectileMP1, mSphereCastData, 0x57c);
};
#pragma clang diagnostic pop
CHECK_SIZEOF(CBeamProjectileMP1, 0x5c0);
