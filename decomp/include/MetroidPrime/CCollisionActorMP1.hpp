#pragma once

#include "Collision/CCollidableObject.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/Weapons/WeaponTypes.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

// A part of a creature that can be touched and hit on its own. It passes on what happens to it.
class CCollisionActorMP1 : public CPhysicsActorMP1 {
public:
  enum EPrimitiveType { kPT_OBBox, kPT_AABox, kPT_Sphere };

  CCollisionActorMP1(const CEntityInfoMP1& info, TUniqueId owner, const CVector3f& extent, const CVector3f& center,
                     float mass);
  CCollisionActorMP1(const CEntityInfoMP1& info, TUniqueId owner, const CVector3f& boxSize, float mass);
  CCollisionActorMP1(const CEntityInfoMP1& info, TUniqueId owner, float radius, float mass);
  ~CCollisionActorMP1() override = default;

  void* TypesMatch(int type) const override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void Render(const CStateManager& mgr) const override;
  CHealthInfoMP1* HealthInfo(CStateManager& mgr) override;
  const CDamageVulnerabilityMP1* GetDamageVulnerability() const override;
  const CDamageVulnerabilityMP1* GetDamageVulnerability(TUniqueId sender, const CVector3f& pos, const CVector3f& dir,
                                                        const CDamageInfoMP1& info) const override;
  void NotifyDamageEvent(CStateManager& mgr, const TUniqueId& a, const TUniqueId& b, const CDamageInfoMP1& info,
                         float damage, bool c, const CVector3f& d, const CVector3f& e) override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;
  void Touch(CActorMP1& other, CStateManager& mgr) override;
  CVector3f GetOrbitPosition(const CStateManager& mgr) const override;
  float GetScanObjectIndicatorOffset(const CStateManager& mgr) const override;
  EWeaponCollisionResponseTypes GetCollisionResponseType(CStateManager& mgr, const CVector3f& pos,
                                                         const CVector3f& dir, const CWeaponModeMP1& mode,
                                                         int attributes) const override;
  void OnScanStateChange(EScanState state, CStateManager& mgr) override;
  rstl::ncrc_ptr< CCollidableObject > GetCollisionPrimitive() const override;
  CTransform4f GetPrimitiveTransform() const override;

  float GetSphereRadius() const;
  void SetSphereRadius(float radius);
  const CVector3f& GetBoxSize() const;
  void SetDamageVulnerability(const CDamageVulnerabilityMP1& vulnerability);
  TUniqueId GetLastTouchedObject() const;
  EPrimitiveType GetCollisionPrimitveType() const; // the game's spelling

  static const CMaterialFilterMP1 skDefaultMaterialFilter;

  // The game inlines these; the names are the GameCube game's, but for the damage's.
  inline TUniqueId GetOwnerId() const { return mOwnerId; }
  inline void SetExtendedTouchBounds(const CVector3f& bounds) { mExtendedTouchBounds = bounds; }
  inline void SetWeaponCollisionResponseType(EWeaponCollisionResponseTypes type) { mResponseType = type; }
  inline float GetLastDamage() const { return mLastDamage; }
  inline void SetIgnoreLineOfSightWhenExcludingSelf(bool ignore) { x474_ = ignore; }
  inline bool GetIgnoreLineOfSightWhenExcludingSelf() const { return x474_; }
  inline bool Get_x475() const { return x475_; }
  inline void Set_x475(bool set) { x475_ = set; }
  inline TUniqueId Get_x47c() const { return x47c_; }
  inline TUniqueId Get_x480() const { return x480_; }
  inline const CDamageInfoMP1& GetLastDamageInfo() const { return mLastDamageInfo; }

private:
  EPrimitiveType mPrimitiveType;
  TUniqueId mOwnerId;
  CVector3f mBoxSize;
  CVector3f mCenter;
  rstl::ncrc_ptr< CCollidableObject > mPrimitive;
  float mSphereRadius;
  CHealthInfoMP1 mHealthInfo;
  CDamageVulnerabilityMP1 mVulnerability;
  TUniqueId mLastTouched;
  EWeaponCollisionResponseTypes mResponseType;
  CVector3f mExtendedTouchBounds;
  bool x474_;
  bool x475_; // it stops at the player whatever its filter says
  float mLastDamage; // this and the next three are new: what NotifyDamageEvent was told last
  TUniqueId x47c_;
  TUniqueId x480_; // who did it, for radius damage
  CDamageInfoMP1 mLastDamageInfo;

  friend struct SCollisionActorMP1Layout;
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SCollisionActorMP1Layout {
  CHECK_OFFSETOF(CCollisionActorMP1, mPrimitiveType, 0x3b4);
  CHECK_OFFSETOF(CCollisionActorMP1, mOwnerId, 0x3b8);
  CHECK_OFFSETOF(CCollisionActorMP1, mPrimitive, 0x3d8);
  CHECK_OFFSETOF(CCollisionActorMP1, mHealthInfo, 0x3ec);
  CHECK_OFFSETOF(CCollisionActorMP1, mVulnerability, 0x3f8);
  CHECK_OFFSETOF(CCollisionActorMP1, mLastTouched, 0x460);
  CHECK_OFFSETOF(CCollisionActorMP1, mExtendedTouchBounds, 0x468);
  CHECK_OFFSETOF(CCollisionActorMP1, mLastDamage, 0x478);
  CHECK_OFFSETOF(CCollisionActorMP1, x480_, 0x480);
  CHECK_OFFSETOF(CCollisionActorMP1, mLastDamageInfo, 0x484);
};
#pragma clang diagnostic pop
CHECK_SIZEOF(CCollisionActorMP1, 0x4c0);
