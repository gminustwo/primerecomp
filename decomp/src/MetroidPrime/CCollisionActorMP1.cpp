#include "MetroidPrime/CCollisionActorMP1.hpp"

#include "Collision/CCollidableAABox.hpp"
#include "Collision/CCollidableOBBox.hpp"
#include "Collision/CCollidableSphere.hpp"
#include "Collision/COBBox.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/NGamePhysicsUtilsMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/algorithm.hpp"

static const CMaterialListMP1 skDefaultCollisionActorMaterials(ulong(0x0400800008280000));
static const CMaterialListMP1 skPrimitiveMaterials(ulong(0x0400800008080000));

const CMaterialFilterMP1 CCollisionActorMP1::skDefaultMaterialFilter = CMaterialFilterMP1::MakeIncludeExclude(
    CMaterialListMP1(kMT_Solid), CMaterialListMP1(kMT_CollisionActor, kMT_NoStaticCollision));

CCollisionActorMP1::CCollisionActorMP1(const CEntityInfoMP1& info, TUniqueId owner, const CVector3f& extent,
                                       const CVector3f& center, float mass)
: CPhysicsActorMP1(info, info.GetOwner()->EntityGOC()->GetTransform(), CModelDataMP1(),
                   skDefaultCollisionActorMaterials, CAABox::skZeroBox, SMoverData(mass), CActorParametersMP1(), 0.3f,
                   0.1f)
, mPrimitiveType(kPT_OBBox)
, mOwnerId(owner)
, mBoxSize(extent)
, mCenter(center)
, mPrimitive(NEW CCollidableOBBox(info.GetOwner()->GetUniqueId(),
                                  NGamePhysicsUtilsMP1::TranslateMP1Material(skPrimitiveMaterials),
                                  COBBox(CTransform4f::Translate(center), extent * 0.5f)))
, mSphereRadius(0.f)
, mHealthInfo(0.f, 0.f)
, mVulnerability(CDamageVulnerabilityMP1::sNormalVulnerability)
, mLastTouched(kInvalidUniqueId)
, mResponseType(kWCR_EnemyNormal)
, mExtendedTouchBounds(0.f, 0.f, 0.f)
, x474_(false)
, x475_(false)
, mLastDamage(0.f)
, x47c_(kInvalidUniqueId)
, x480_(kInvalidUniqueId) {
  SetCoefficientOfRestitutionModifier(0.5f);
  SetCallTouch(false);
}

CCollisionActorMP1::CCollisionActorMP1(const CEntityInfoMP1& info, TUniqueId owner, const CVector3f& boxSize,
                                       float mass)
: CPhysicsActorMP1(info, info.GetOwner()->EntityGOC()->GetTransform(), CModelDataMP1(),
                   skDefaultCollisionActorMaterials, CAABox::skZeroBox, SMoverData(mass), CActorParametersMP1(), 0.3f,
                   0.1f)
, mPrimitiveType(kPT_AABox)
, mOwnerId(owner)
, mBoxSize(boxSize)
, mCenter(0.f, 0.f, 0.f)
, mPrimitive(NEW CCollidableAABox(info.GetOwner()->GetUniqueId(),
                                  NGamePhysicsUtilsMP1::TranslateMP1Material(skPrimitiveMaterials),
                                  CAABox(mBoxSize * -0.5f, mBoxSize * 0.5f)))
, mSphereRadius(0.f)
, mHealthInfo(0.f, 0.f)
, mVulnerability(CDamageVulnerabilityMP1::sNormalVulnerability)
, mLastTouched(kInvalidUniqueId)
, mResponseType(kWCR_EnemyNormal)
, mExtendedTouchBounds(0.f, 0.f, 0.f)
, x474_(false)
, x475_(false)
, mLastDamage(0.f)
, x47c_(kInvalidUniqueId)
, x480_(kInvalidUniqueId) {
  SetCoefficientOfRestitutionModifier(0.5f);
  SetCallTouch(false);
}

CCollisionActorMP1::CCollisionActorMP1(const CEntityInfoMP1& info, TUniqueId owner, float radius, float mass)
: CPhysicsActorMP1(info, info.GetOwner()->EntityGOC()->GetTransform(), CModelDataMP1(),
                   skDefaultCollisionActorMaterials, CAABox::skZeroBox, SMoverData(mass), CActorParametersMP1(), 0.3f,
                   0.1f)
, mPrimitiveType(kPT_Sphere)
, mOwnerId(owner)
, mBoxSize(0.f, 0.f, 0.f)
, mCenter(0.f, 0.f, 0.f)
, mPrimitive(rstl::make_ncrc_ptr< CCollidableSphere >(
      info.GetOwner()->GetUniqueId(), NGamePhysicsUtilsMP1::TranslateMP1Material(skPrimitiveMaterials),
      CSphere(CVector3f(0.f, 0.f, 0.f), radius), CCollidableSphere::kTB_Unknown0))
, mSphereRadius(radius)
, mHealthInfo(0.f, 0.f)
, mVulnerability(CDamageVulnerabilityMP1::sNormalVulnerability)
, mLastTouched(kInvalidUniqueId)
, mResponseType(kWCR_EnemyNormal)
, mExtendedTouchBounds(0.f, 0.f, 0.f)
, x474_(false)
, x475_(false)
, mLastDamage(0.f)
, x47c_(kInvalidUniqueId)
, x480_(kInvalidUniqueId) {
  SetCoefficientOfRestitutionModifier(0.5f);
  SetCallTouch(false);
}

rstl::optional_object< CAABox > CCollisionActorMP1::GetTouchBounds() const {
  rstl::optional_object< CAABox > bounds;
  bounds = mPrimitive->GetTransformedAABox(GetTransform());
  bounds->AccumulateBounds(bounds->GetMaxPoint() + mExtendedTouchBounds);
  bounds->AccumulateBounds(bounds->GetMinPoint() - mExtendedTouchBounds);
  return bounds;
}

CVector3f CCollisionActorMP1::GetOrbitPosition(const CStateManager& mgr) const {
  return GetTouchBounds()->GetCenterPoint();
}

float CCollisionActorMP1::GetScanObjectIndicatorOffset(const CStateManager& mgr) const {
  float scale;
  if (mPrimitiveType == kPT_Sphere) {
    scale = GetSphereRadius();
  } else {
    const CVector3f size = GetBoxSize();
    scale = 0.5f * rstl::max_val(size.GetZ(), rstl::max_val(size.GetY(), size.GetX()));
  }
  return scale * 3.f;
}

float CCollisionActorMP1::GetSphereRadius() const { return mSphereRadius; }

const CVector3f& CCollisionActorMP1::GetBoxSize() const { return mBoxSize; }

void CCollisionActorMP1::Touch(CActorMP1& other, CStateManager& mgr) {
  mLastTouched = other.GetUniqueId();
  GameLogicMP1(mgr).DeliverScriptMsg(mOwnerId, GetUniqueId(), kSM_Touched);
}

rstl::ncrc_ptr< CCollidableObject > CCollisionActorMP1::GetCollisionPrimitive() const { return mPrimitive; }

void CCollisionActorMP1::Render(const CStateManager& mgr) const {}

CTransform4f CCollisionActorMP1::GetPrimitiveTransform() const {
  CTransform4f xf = GetTransform();
  xf.SetTranslation(CPhysicsActorMP1::GetPrimitiveTransform().GetColumn(3));
  return xf;
}

void CCollisionActorMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  switch (msg) {
  case kSM_Falling:
  case kSM_Deleted:
  case kSM_InitializedInArea:
  case kSM_Damage:
    break;
  case kSM_Registered:
    SetMaterialFilter(mgr, CMaterialFilterMP1::MakeIncludeExclude(
                               CMaterialListMP1(kMT_Solid),
                               CMaterialListMP1(kMT_CollisionActor, kMT_NoStaticCollision)));
    break;
  case kSM_Touched:
  case kSM_InvulnDamage:
  case kSM_Unknown49:
    if (CEntityMP1* owner = GameLogicMP1(mgr).ObjectById(mOwnerId)) {
      mLastTouched = sender;
      GameLogicMP1(mgr).DeliverScriptMsg(owner, GetUniqueId(), msg);
    }
    break;
  default:
    GameLogicMP1(mgr).DeliverScriptMsg(mOwnerId, GetUniqueId(), msg);
    break;
  }
  CPhysicsActorMP1::AcceptScriptMsg(msg, sender, mgr);
}

void CCollisionActorMP1::NotifyDamageEvent(CStateManager& mgr, const TUniqueId& a, const TUniqueId& b,
                                           const CDamageInfoMP1& info, float damage, bool c, const CVector3f& d,
                                           const CVector3f& e) {
  CActorMP1::NotifyDamageEvent(mgr, a, b, info, damage, c, d, e);
  if (c) {
    mLastDamage = damage;
    x47c_ = a;
    x480_ = b;
    mLastDamageInfo = info;
    Set_x1b8(d);
    if (CEntityMP1* owner = GameLogicMP1(mgr).ObjectById(mOwnerId)) {
      static_cast< CActorMP1* >(owner)->Set_x1b8(d);
      mLastTouched = a;
      GameLogicMP1(mgr).DeliverScriptMsg(owner->GetUniqueId(), GetUniqueId(), kSM_Damage);
    }
  }
}

void CCollisionActorMP1::OnScanStateChange(EScanState state, CStateManager& mgr) {
  if (CActorMP1* actor = TCastToPtr< CActorMP1 >(GameLogicMP1(mgr).ObjectById(mOwnerId))) {
    actor->OnScanStateChange(state, mgr);
  }
  CActorMP1::OnScanStateChange(state, mgr);
}

CHealthInfoMP1* CCollisionActorMP1::HealthInfo(CStateManager& mgr) { return &mHealthInfo; }

const CDamageVulnerabilityMP1* CCollisionActorMP1::GetDamageVulnerability() const { return &mVulnerability; }

const CDamageVulnerabilityMP1* CCollisionActorMP1::GetDamageVulnerability(TUniqueId sender, const CVector3f& pos,
                                                                          const CVector3f& dir,
                                                                          const CDamageInfoMP1& info) const {
  return GetDamageVulnerability();
}

void CCollisionActorMP1::SetDamageVulnerability(const CDamageVulnerabilityMP1& vulnerability) {
  mVulnerability = vulnerability;
}

EWeaponCollisionResponseTypes CCollisionActorMP1::GetCollisionResponseType(CStateManager& mgr, const CVector3f& pos,
                                                                           const CVector3f& dir,
                                                                           const CWeaponModeMP1& mode,
                                                                           int attributes) const {
  if (const CActorMP1* actor = TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(mOwnerId))) {
    if (actor->ShouldUseCollisionActorOwnerForResponseType()) {
      return actor->GetCollisionResponseType(mgr, pos, dir, mode, attributes);
    }
  }
  return mResponseType;
}

TUniqueId CCollisionActorMP1::GetLastTouchedObject() const { return mLastTouched; }

CCollisionActorMP1::EPrimitiveType CCollisionActorMP1::GetCollisionPrimitveType() const { return mPrimitiveType; }

void CCollisionActorMP1::SetSphereRadius(float radius) {
  if (mPrimitiveType == kPT_Sphere) {
    mSphereRadius = radius;
    const CSphere sphere = static_cast< const CCollidableSphere* >(mPrimitive.get())->GetSphere();
    mPrimitive.reset(NEW CCollidableSphere(GetOwnerGOC()->GetUniqueId(),
                                           NGamePhysicsUtilsMP1::TranslateMP1Material(skPrimitiveMaterials),
                                           CSphere(sphere.GetCenter(), radius), CCollidableSphere::kTB_Unknown0));
  }
}

void* CCollisionActorMP1::TypesMatch(int type) const {
  if (type == kTI_CCollisionActorMP1) {
    return const_cast< CCollisionActorMP1* >(this);
  }
  return CPhysicsActorMP1::TypesMatch(type);
}
