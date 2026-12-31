#include "MetroidPrime/CIceImpactMP1.hpp"

#include "Collision/CCollidableObject.hpp"
#include "Collision/CCollisionMaterial.hpp"
#include "Collision/CCollisionTriangle.hpp"
#include "Collision/CIncludeCollisionFilter.hpp"
#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Collision/NCollisionUtils.hpp"
#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Graphics/CSceneProxy.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CTri.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "Kyoto/Particles/NParticle.hpp"
#include "Kyoto/Physics/CPhysicsNearList.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "Kyoto/Physics/NPhysicsTypes.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CEffectMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CMarkerGridMP1.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CTerrainSurfaceIterator.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/Enemies/CWallCrawlerSwarmMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaterMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"

CMarkerGridMP1::CMarkerGridMP1(const CAABox& bounds)
: mBounds(bounds)
, mGridUnits((mBounds.GetMaxPoint() - mBounds.GetMinPoint()) * 0.0625f)
, mGridState(1024, uchar(0)) {}

uint CMarkerGridMP1::GetValue(uint x, uint y, uint z) const {
  const uint bitOffset = (x & 3) << 1;
  const uint gridOffset = (y << 2) + (z << 6) + (x >> 2);
  return (mGridState[gridOffset] & (3 << bitOffset)) >> bitOffset;
}

bool CMarkerGridMP1::GetCoords(const CVector3f& point, uint& x, uint& y, uint& z) const {
  if (!mBounds.PointInside(point)) {
    return false;
  }
  const CVector3f p = point - mBounds.GetMinPoint();
  x = uint(p.GetX() / mGridUnits.GetX());
  y = uint(p.GetY() / mGridUnits.GetY());
  z = uint(p.GetZ() / mGridUnits.GetZ());
  return true;
}

void CMarkerGridMP1::SetValue(uint x, uint y, uint z, uint val) {
  const uint bitOffset = (x & 3) << 1;
  const uint gridOffset = (y << 2) + (z << 6) + (x >> 2);
  uchar& cells = mGridState[gridOffset];
  cells = (cells & ~(3 << bitOffset)) | (val << bitOffset);
}

void CMarkerGridMP1::Merge(const CMarkerGridMP1& other) {
  for (int i = 0; i < mGridState.size(); ++i) {
    mGridState[i] |= other.mGridState[i];
  }
}

bool CMarkerGridMP1::AABoxTouchesData(const CAABox& box, uint val) const {
  if (!mBounds.DoBoundsOverlap(box)) {
    return false;
  }
  CAABox inBox = box;
  if (!inBox.Inside(mBounds)) {
    const CVector3f& gridMin = mBounds.GetMinPoint();
    const CVector3f& gridMax = mBounds.GetMaxPoint();
    inBox = CAABox(CVector3f(rstl::max_val(box.GetMinPoint().GetX(), gridMin.GetX()),
                             rstl::max_val(box.GetMinPoint().GetY(), gridMin.GetY()),
                             rstl::max_val(box.GetMinPoint().GetZ(), gridMin.GetZ())),
                   CVector3f(rstl::min_val(box.GetMaxPoint().GetX(), gridMax.GetX()),
                             rstl::min_val(box.GetMaxPoint().GetY(), gridMax.GetY()),
                             rstl::min_val(box.GetMaxPoint().GetZ(), gridMax.GetZ())));
  }
  uint x1, y1, z1;
  GetCoords(inBox.GetMinPoint(), x1, y1, z1);
  uint x2, y2, z2;
  GetCoords(inBox.GetMaxPoint(), x2, y2, z2);
  for (uint z = z1; z < z2; ++z) {
    for (uint y = y1; y < y2; ++y) {
      for (uint x = x1; x < x2; ++x) {
        if ((val & GetValue(x, y, z)) != 0) {
          return true;
        }
      }
    }
  }
  return false;
}

void CMarkerGridMP1::MarkCells(const CSphere& sphere, uint val) {
  const int height = int((sphere.GetRadius() - mGridUnits.GetZ()) / mGridUnits.GetZ());
  const int length = int((sphere.GetRadius() - mGridUnits.GetY()) / mGridUnits.GetY());
  const int width = int((sphere.GetRadius() - mGridUnits.GetX()) / mGridUnits.GetX());
  uint x, y, z;
  if (!GetCoords(sphere.GetCenter(), x, y, z)) {
    return;
  }
  for (uint i = z - width; i < z + width; ++i) { // width and height are mixed up, as in the GameCube game
    for (uint j = y - length; j < y + length; ++j) {
      for (uint k = x - height; k < x + height; ++k) {
        SetValue(k, j, i, val | GetValue(x, y, z));
      }
    }
  }
}

CVector3f CMarkerGridMP1::GetWorldPositionForCell(uint x, uint y, uint z) const {
  const CVector3f offset(x * mGridUnits.GetX(), y * mGridUnits.GetY(), z * mGridUnits.GetZ());
  return mGridUnits * 0.5f + (offset + mBounds.GetMinPoint());
}

static inline bool is_full(const CElementGen& gen) { return gen.GetParticleCount() >= gen.GetMaxParticles(); }

bool pointInSphere(const CSphere& sphere, const CVector3f& point) {
  return (sphere.GetCenter() - point).MagSquared() <= sphere.GetRadius() * sphere.GetRadius();
}

inline bool CIceImpactMP1::AreGeneratorsFull() const {
  return is_full(*mGroundGen) && is_full(*mWallGen) && is_full(*mCeilingGen);
}

CIceImpactMP1::CIceImpactMP1(CStateManager& mgr, const CEntityInfoMP1& info,
                             const TLockedToken< CGenDescription >& ground, const TLockedToken< CGenDescription >& wall,
                             const TLockedToken< CGenDescription >& ceiling, const rstl::ncrc_ptr< CSceneProxy >& scene,
                             const CTransform4f& xf, uint flags, const CVector3f&, const CColor4f&)
: CEffectMP1(mgr, info, xf)
, mWallData(mgr)
, mCeilingData(mgr)
, mGroundGen(NParticleUtilsMP1::build_elementgen_use_system_orientation_at_time_of_particle_creation(
      ground, scene,
      NParticleUtilsMP1::build_params(mgr, *GetOwnerGOC()->EntityGOC()->GetArea(), &info, mParticleData.mData)))
, mWallGen(NParticleUtilsMP1::build_elementgen_use_system_orientation_at_time_of_particle_creation(
      wall, scene,
      NParticleUtilsMP1::build_params(mgr, *GetOwnerGOC()->EntityGOC()->GetArea(), &info, mWallData.mData)))
, mCeilingGen(NParticleUtilsMP1::build_elementgen_use_system_orientation_at_time_of_particle_creation(
      ceiling, scene,
      NParticleUtilsMP1::build_params(mgr, *GetOwnerGOC()->EntityGOC()->GetArea(), &info, mCeilingData.mData)))
, mLifeTimer(0.f)
, mLatestDamageTime(4.f)
, mSearchDirection(0)
, mHalfBounds(8.f)
, mParticleRemainder(0.f)
, mSphereGenRange(GetTranslation(), mHalfBounds - 1.6f)
, mGrid(CAABox(xf.GetTranslation() - CVector3f(mHalfBounds, mHalfBounds, mHalfBounds),
               xf.GetTranslation() + CVector3f(mHalfBounds, mHalfBounds, mHalfBounds)))
, mFollowPlayerArea((flags & 2) != 0)
, mHasRenderBounds(false) {
  SetThermalFlags(kTF_Hot);
  mImpactSpheres.push_back(SImpactSphere(GetTranslation(), 2.4f, 1.6f, 0.f, 0.f));
  for (int i = 1; i < 3; ++i) {
    mImpactSpheres.push_back(SImpactSphere(GetTranslation(), 0.f, 1.f, 0.f, 0.f));
    mImpactSpheres[i].mPreviousRadius = mImpactSpheres[i].mRadius;
    mImpactSpheres[i].mRadius += mImpactSpheres[i].mRadiusStep;
  }
  mGrid.MarkCells(CSphere(GetTranslation(), 2.4f), 2);
  NParticleUtilsMP1::enable_particle_render_in_depth_pre_pass(*mGroundGen);
  NParticleUtilsMP1::enable_particle_render_in_depth_pre_pass(*mWallGen);
  NParticleUtilsMP1::enable_particle_render_in_depth_pre_pass(*mCeilingGen);
}

CIceImpactMP1::~CIceImpactMP1() {}

static inline rstl::optional_object< CAABox > union_of(const rstl::optional_object< CAABox >& a,
                                                       const rstl::optional_object< CAABox >& b) {
  if (!a.valid()) {
    return b;
  }
  rstl::optional_object< CAABox > box = a;
  if (b.valid()) {
    box->AccumulateBounds(b->GetMinPoint());
    box->AccumulateBounds(b->GetMaxPoint());
  }
  return box;
}

void CIceImpactMP1::CalculateRenderBounds() {
  const rstl::optional_object< CAABox > ground = NParticleUtilsMP1::elementgen_get_bounds(*mGroundGen);
  const rstl::optional_object< CAABox > wall = NParticleUtilsMP1::elementgen_get_bounds(*mWallGen);
  const rstl::optional_object< CAABox > ceiling = NParticleUtilsMP1::elementgen_get_bounds(*mCeilingGen);
  const rstl::optional_object< CAABox > bounds = union_of(union_of(ground, wall), ceiling);
  if (bounds.valid()) {
    mHasRenderBounds = true;
    SetRenderBounds(*bounds);
  } else {
    const CVector3f pos = GetTranslation();
    mHasRenderBounds = false;
    SetRenderBounds(CAABox(pos, pos));
  }
}

void CIceImpactMP1::PreRender(CStateManager& mgr, const CFrustumPlanes& frustum) {
  CActorMP1::PreRender(mgr, frustum);
  SetPreRenderClipped(!mHasRenderBounds || !frustum.BoxInFrustumPlanes(GetRenderBoundsCached()));
}

void CIceImpactMP1::AddToRenderer(const CFrustumPlanes&, const CStateManager& mgr) const {
  if (GetPreRenderClipped()) {
    return;
  }
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (logic.GetThermalFlag() == 0) {
    EnsureRendered(mgr);
  } else {
    logic.AddParticleGen(*mGroundGen, 0.f);
    logic.AddParticleGen(*mWallGen, 0.f);
    logic.AddParticleGen(*mCeilingGen, 0.f);
  }
}

void CIceImpactMP1::Render(const CStateManager& mgr) const {
  NParticleUtilsMP1::set_particle_use_subtractive_blend(true);
  NParticleUtilsMP1::render_particle(mgr, *GameLogicMP1(mgr).RenderCommandState(), *mGroundGen, 1.f);
  NParticleUtilsMP1::render_particle(mgr, *GameLogicMP1(mgr).RenderCommandState(), *mWallGen, 1.f);
  NParticleUtilsMP1::render_particle(mgr, *GameLogicMP1(mgr).RenderCommandState(), *mCeilingGen, 1.f);
  NParticleUtilsMP1::set_particle_use_subtractive_blend(false);
}

void CIceImpactMP1::Think(float dt, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  mLifeTimer += dt;
  if (mLifeTimer < 0.8f && !AreGeneratorsFull()) {
    for (int i = 0; i < mImpactSpheres.size(); ++i) {
      SImpactSphere& sphere = mImpactSpheres[i];
      if (sphere.mRadius > sphere.mMaxRadius) {
        const rstl::optional_object< SImpactSphere > next = GenerateNewSphere();
        if (next.valid()) {
          sphere = *next;
        }
      }
    }
    for (int i = 0; i < mImpactSpheres.size(); ++i) {
      SImpactSphere& sphere = mImpactSpheres[i];
      if (sphere.mRadius > sphere.mMaxRadius) {
        continue;
      }
      sphere.mPreviousRadius = sphere.mRadius;
      sphere.mRadius += sphere.mRadiusStep;
      const CSphere a(sphere.mPos, sphere.mRadius);
      const CSphere b(sphere.mPos, sphere.mPreviousRadius);
      const CAABox bounds(b.GetCenter() - CVector3f(a.GetRadius(), a.GetRadius(), a.GetRadius()),
                          b.GetCenter() + CVector3f(a.GetRadius(), a.GetRadius(), a.GetRadius()));
      mParticleRemainder = 0.f;
      GenerateParticlesAgainstActors(mgr, bounds, a, b);
      NPhysicsTypes::CPhysicsNearList nearList;
      NPhysicsCollision::FindOverlap(*mgr.PhysicsWorld(), bounds, kInvalidPhysicsObjectId, nearList);
      CTerrainSurfaceIterator it(nearList, bounds, a.GetCenter());
      GenerateParticlesAgainstWorld(mgr, it, a, b);
    }
  }
  NParticleUtilsMP1::elementgen_set_orientation(*mGroundGen, CTransform4f::skIdentity);
  mGroundGen->SetParticleEmission(false, CParticleGen::kR_Yes);
  mGroundGen->Update(dt, NParticle::TUpdateFlags(1));
  NParticleUtilsMP1::elementgen_set_orientation(*mWallGen, CTransform4f::skIdentity);
  mWallGen->SetParticleEmission(false, CParticleGen::kR_Yes);
  mWallGen->Update(dt, NParticle::TUpdateFlags(1));
  NParticleUtilsMP1::elementgen_set_orientation(*mCeilingGen, CTransform4f::skIdentity);
  mCeilingGen->SetParticleEmission(false, CParticleGen::kR_Yes);
  mCeilingGen->Update(dt, NParticle::TUpdateFlags(1));
  if (mFollowPlayerArea) {
    logic.SetEntityAreaId(*this, logic.GetPlayerActor()->GetAreaId());
  }
  if (mGroundGen->IsSystemDeletable() && mWallGen->IsSystemDeletable() && mCeilingGen->IsSystemDeletable()) {
    logic.DeleteObjectRequest(GetUniqueId());
  }
}

rstl::optional_object< CIceImpactMP1::SImpactSphere > CIceImpactMP1::GenerateNewSphere() {
  mSearchDirection = (mSearchDirection + 1) & 7;
  const bool forwardZ = (mSearchDirection & 1) != 0;
  const bool forwardY = (mSearchDirection & 2) != 0;
  const bool forwardX = (mSearchDirection & 4) != 0;
  for (uint z = 8; forwardZ ? z < 14 : z >= 1; forwardZ ? ++z : --z) {
    for (uint y = 8; forwardY ? y < 14 : y >= 1; forwardY ? ++y : --y) {
      for (uint x = 8; forwardX ? x < 14 : x >= 1; forwardX ? ++x : --x) {
        if (mGrid.GetValue(x, y, z) == 1) {
          const CVector3f pos = mGrid.GetWorldPositionForCell(x, y, z);
          mGrid.SetValue(x, y, z, 3);
          if (pointInSphere(mSphereGenRange, pos)) {
            mGrid.MarkCells(CSphere(pos, 1.6f), 2);
            return SImpactSphere(pos, 1.6f, 1.6f, 0.f, 0.f);
          }
        }
      }
    }
  }
  return rstl::optional_object< SImpactSphere >();
}

bool CIceImpactMP1::GenerateParticlesAgainstActors(CStateManager& mgr, const CAABox& bounds, const CSphere& a,
                                                   const CSphere& b) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  TEntityList nearList;
  logic.BuildNearList(nearList, bounds,
                      CMaterialFilterMP1::MakeExclude(CMaterialListMP1(kMT_Character, kMT_Player, kMT_Projectile,
                                                                       kMT_ProjectilePassthrough, kMT_AIJoint)),
                      this);
  for (const TUniqueId id : nearList) {
    const CEntityMP1* const entity = logic.GetObjectById(id);
    if (const CScriptWaterMP1* const water = TCastToConstPtr< CScriptWaterMP1 >(entity)) {
      const rstl::optional_object< CAABox > waterBounds = water->GetTouchBounds();
      if (waterBounds.valid()) {
        GenerateParticlesAgainstAABox(mgr, *waterBounds, a, b);
      }
    } else if (const CPhysicsActorMP1* const actor = TCastToConstPtr< CPhysicsActorMP1 >(entity)) {
      if (actor->GetMaterialList().HasMaterial(kMT_Solid)) {
        if (const CPhysicsObject* const object = actor->GetPhysicsObject(mgr)) {
          const rstl::ncrc_ptr< CCollidableObject > primitive = object->GetState().GetCollisionObject();
          if (primitive->GetObjectType() == CCollidableObject::kOT_AABox) {
            const CAABox box = primitive->GetTransformedAABox(object->GetTransform());
            if (box.GetVolume() > 1.1920929e-07f) {
              GenerateParticlesAgainstAABox(mgr, box, a, b);
            }
          }
        }
      }
    }
  }
  return true;
}

bool CIceImpactMP1::GenerateParticlesAgainstWorld(CStateManager& mgr, CTerrainSurfaceIterator& it, const CSphere& a,
                                                  const CSphere& b) {
  const CPhysicsWorld& world = *mgr.PhysicsWorld();
  const CIncludeCollisionFilter filter(CCollisionFilterList(0x10000));
  while (it.NextSurface(mgr)) {
    const CCollisionMaterial material = it.GetMaterial();
    const CPhysicsObject* const object = world.GetPhysicsObjectById(it.GetPhysicsObjectId());
    if (filter.SurfaceCollisionPasses(*object->GetState().GetCollisionObject(), material, it.GetNormal())) {
      const rstl::optional_object< CCollisionTriangle > triangle = it.GetTriangle();
      if (triangle.valid() && SubdivideAndGenerateParticles(mgr, triangle->GetPointA(), triangle->GetPointB(),
                                                            triangle->GetPointC(), a, b)) {
        break;
      }
    }
  }
  return false;
}

void CIceImpactMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  CEffectMP1::AcceptScriptMsg(msg, sender, mgr);
}

rstl::optional_object< CAABox > CIceImpactMP1::GetTouchBounds() const { return mGrid.GetBounds(); }

void CIceImpactMP1::Touch(CActorMP1& actor, CStateManager& mgr) {
  if (mLifeTimer > mLatestDamageTime) {
    return;
  }
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const rstl::optional_object< CAABox > bounds = actor.GetTouchBounds();
  if (!bounds.valid()) {
    return;
  }
  const CDamageInfoMP1 damage(CWeaponModeMP1(kWT_Ice, false, true, false), 100.f, 0.f, 1.f, CObjectId::Invalid(), 1.f,
                              CDataEnumValue::Invalid(), false);
  if (const CPatternedMP1* const patterned = TCastToPtr< CPatternedMP1 >(&actor)) {
    const CVector3f margin(-0.f, 0.5f, 0.f);
    const CAABox expandedBounds(bounds->GetMinPoint() - margin, bounds->GetMaxPoint() + margin);
    if (mGrid.AABoxTouchesData(expandedBounds, 1) &&
        patterned->GetDamageVulnerability()->WeaponHits(CWeaponModeMP1(kWT_Ice),
                                                        CDamageVulnerabilityMP1::ERadiusDamage(0)) &&
        patterned->GetKnockBackCtrl().GetEnableFreeze() && patterned->GetBodyCtrl()->GetPercentageFrozen() == 0.f &&
        mLifeTimer < 0.8f && mLatestDamageTime - mLifeTimer > 0.5f) {
      logic.ApplyDamage(mgr, GetUniqueId(), actor.GetUniqueId(), kInvalidUniqueId, damage,
                        NStateManagerLogicDefaults::default_damage_filter(),
                        NStateManagerLogicDefaults::default_knockback_dir(), rstl::optional_object< CVector3f >(),
                        true);
    }
  }
  if (actor.GetMaterialList().HasMaterial(kMT_ExcludeFromLineOfSightTest) && mGrid.AABoxTouchesData(*bounds, 1)) {
    logic.ApplyDamage(mgr, GetUniqueId(), actor.GetUniqueId(), kInvalidUniqueId, damage,
                      NStateManagerLogicDefaults::default_damage_filter(),
                      NStateManagerLogicDefaults::default_knockback_dir(), rstl::optional_object< CVector3f >(), true);
  }
  if (CWallCrawlerSwarmMP1* const swarm = TCastToPtr< CWallCrawlerSwarmMP1 >(&actor)) {
    if (mLatestDamageTime - mLifeTimer > 0.5f) {
      swarm->FreezeCollision(mGrid, mLatestDamageTime - mLifeTimer);
    }
  }
}

bool CIceImpactMP1::SubdivideAndGenerateParticles(CStateManager& mgr, const CVector3f& v1, const CVector3f& v2,
                                                  const CVector3f& v3, const CSphere& a, const CSphere& b) {
  if (CMath::TrianglePointSquareDistance(a.GetCenter(), v1, v2, v3, nullptr, nullptr) > a.GetRadius() * a.GetRadius()) {
    return false;
  }
  if (pointInSphere(b, v1) && pointInSphere(b, v2) && pointInSphere(b, v3)) {
    return false;
  }
  const CVector3f cross = CVector3f::Cross(v2 - v1, v3 - v1);
  const float mag = cross.Magnitude();
  if (mag > 1.f) {
    const CVector3f center = CMath::BaryToWorld(v1, v2, v3, CVector3f(1.f / 3.f, 1.f / 3.f, 1.f / 3.f));
    SubdivideAndGenerateParticles(mgr, v1, v2, center, a, b);
    SubdivideAndGenerateParticles(mgr, v2, v3, center, a, b);
    SubdivideAndGenerateParticles(mgr, v3, v1, center, a, b);
    return false;
  }
  mParticleRemainder += mag;
  const int count = int(mParticleRemainder);
  mParticleRemainder -= float(count);
  for (int i = 0; i < count; ++i) {
    float rx = Area()->Random().Float();
    float ry = Area()->Random().Float();
    float rz = Area()->Random().Float();
    const float inv = 1.f / (rx + ry + rz);
    rx *= inv;
    ry *= inv;
    rz *= inv;
    const CVector3f point = CMath::BaryToWorld(v1, v2, v3, CVector3f(rx, ry, rz));
    uint x, y, z;
    if (!pointInSphere(b, point) && pointInSphere(a, point) && mGrid.GetCoords(point, x, y, z) &&
        (mGrid.GetValue(x, y, z) & 1) == 0) {
      mGrid.SetValue(x, y, z, 1);
      CVector3f direction = CVector3f::skZeroVector;
      switch (Area()->Random().RangeI(0, 2)) {
      case 0:
        direction = v1 - point;
        if (!direction.IsNormalizable()) {
          direction = v2 - point;
        }
        break;
      case 1:
        direction = v2 - point;
        if (!direction.IsNormalizable()) {
          direction = v3 - point;
        }
        break;
      case 2:
        direction = v3 - point;
        if (!direction.IsNormalizable()) {
          direction = v1 - point;
        }
        break;
      }
      direction = direction.AsNormalized();
      CVector3f normal = cross.AsNormalized();
      normal.SetX(normal.GetX() + (Area()->Random().Float() - 0.5f) * 0.4f);
      normal.SetY(normal.GetY() + (Area()->Random().Float() - 0.5f) * 0.4f);
      normal.SetZ(normal.GetZ() + (Area()->Random().Float() - 0.5f) * 0.4f);
      const CUnitVector3f forward(normal);
      const CTransform4f xf = CTransform4f::LookAt(CVector3f::skZeroVector, forward, direction, 1.9073486e-06f);
      const rstl::single_ptr< CElementGen >& gen = NCollisionUtils::is_floor_normal(forward)     ? mGroundGen
                                                   : NCollisionUtils::is_ceiling_normal(forward) ? mCeilingGen
                                                                                                 : mWallGen;
      if (!is_full(*gen)) {
        NParticleUtilsMP1::elementgen_set_orientation(*gen, xf);
        NParticleUtilsMP1::elementgen_set_translation(*gen, point);
        NParticleUtilsMP1::elementgen_force_recursive_particle_creation_after_external_transform_data_was_set(*gen);
      }
      if (AreGeneratorsFull()) {
        return true;
      }
    }
  }
  return false;
}

bool CIceImpactMP1::GenerateParticlesAgainstAABox(CStateManager& mgr, const CAABox& bounds, const CSphere& a,
                                                  const CSphere& b) {
  for (int i = 0; i < 12; ++i) {
    const CTri tri = bounds.GetTri(CAABox::EBoxFaceId(i / 2), (i & 1) * 2);
    if (SubdivideAndGenerateParticles(mgr, tri.GetPointA(), tri.GetPointB(), tri.GetPointC(), a, b)) {
      break;
    }
  }
  return false;
}
