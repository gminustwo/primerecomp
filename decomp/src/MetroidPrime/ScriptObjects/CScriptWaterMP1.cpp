#include "MetroidPrime/ScriptObjects/CScriptWaterMP1.hpp"

#include "Kyoto/Graphics/CWaterSceneNodeProxy.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "MetroidPrime/CLavaSurfaceSceneNodeProxyMP1.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CGameCameraMP1.hpp"
#include "MetroidPrime/Components/CLavaRenderVolumeGOC.hpp"
#include "MetroidPrime/Components/CWaterMP1GOC.hpp"
#include "MetroidPrime/Components/CWaterRenderVolumeGOC.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Weapons/CGameProjectileMP1.hpp"
#include "MetroidPrime/Weapons/WeaponTypes.hpp"
#include "rstl/algorithm.hpp"

static const EComponentInterfaceType skLavaVolume = EComponentInterfaceType(0xa7ee9c33);
static const EComponentInterfaceType skWaterVolume = EComponentInterfaceType(0x23c5dff4);

static const CIncludeExcludeCollisionFilterMP1
    skSolidFilter(CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Solid)));

static const float gkFluidMaxCrest = 0.8f;
static const float kMaxRayLength = 120.f;

const float CScriptWaterMP1::kSplashScales[6] = {1.f, 3.f, 0.71f, 1.19f, 0.71f, 1.f};

static inline CVector3f GetExtent(const CAABox& box) {
  return CVector3f(box.GetMaxPoint().GetX() - box.GetMinPoint().GetX(),
                   box.GetMaxPoint().GetY() - box.GetMinPoint().GetY(),
                   box.GetMaxPoint().GetZ() - box.GetMinPoint().GetZ());
}

CScriptWaterMP1::CScriptWaterMP1(
    CStateManager& mgr, const CEntityInfoMP1& info, const CVector3f& pos, const CAABox& bounds,
    const CDamageInfoMP1& damage, const CVector3f& forceField, uint triggerFlags, bool thermalCold,
    bool displaySurface, NScriptMsg::EScriptLink volumeLink, float a11, float morphInTime,
    float morphOutTime, CFluidPlaneMP1::EFluidType fluidType, bool a15, float alpha,
    float xrayOpacity, const CColor4f& splashColor, const CColor4f& insideFogColor,
    CObjectId splashParticle1, CObjectId splashParticle2, CObjectId splashParticle3,
    CObjectId visorRunoffParticle, CObjectId unmorphVisorRunoffParticle, CObjectId visorRunoffSfx,
    CObjectId unmorphVisorRunoffSfx, CObjectId splashSfx1, CObjectId splashSfx2,
    CObjectId splashSfx3, float tileSize, float rippleIntensity, float fogBias, float fogMagnitude,
    float fogSpeed, const CColor4f& fogColor, float alphaInTime, float alphaOutTime)
: CScriptTriggerMP1(info, pos, bounds, damage, forceField, triggerFlags, false, false, false, false)
, mPositionMorphed(pos)
, mExtentMorphed(GetExtent(bounds))
, mMorphInTime(morphInTime)
, mPositionOrig(pos)
, mExtentOrig(GetExtent(bounds))
, mDamageOrig(damage.GetDamage())
, mDamageMorphed(damage.GetDamage())
, mMorphOutTime(morphOutTime)
, mMorphFactor(0.f)
, mFogBias(fogBias)
, mFogMagnitude(fogMagnitude)
, mOrigFogBias(fogBias)
, mOrigFogMagnitude(fogMagnitude)
, mFogSpeed(fogSpeed)
, mFogColor(fogColor)
, mSplashParticle1(splashParticle1)
, mSplashParticle2(splashParticle2)
, mSplashParticle3(splashParticle3)
, mVisorRunoffParticle(visorRunoffParticle)
, mUnmorphVisorRunoffParticle(unmorphVisorRunoffParticle)
, mVisorRunoffSfx(visorRunoffSfx)
, mUnmorphVisorRunoffSfx(unmorphVisorRunoffSfx)
, mSplashColor(splashColor)
, mInsideFogColor(insideFogColor)
, mAlphaInTime(alphaInTime)
, mAlphaOutTime(alphaOutTime)
, mAlphaInRecip(alphaInTime != 0.f ? 1.f / alphaInTime : 0.f)
, mAlphaOutRecip(alphaOutTime != 0.f ? 1.f / alphaOutTime : 0.f)
, mAlpha(alpha)
, mHighlightAmount(0.f)
, mXRayOpacity(xrayOpacity)
, mTileSize(tileSize)
, mGridDimX(int(__builtin_floorf((GetExtent(GetTriggerBoundsWR()).GetX() + mTileSize - 0.01f) / mTileSize)))
, mGridDimY(int(__builtin_floorf((GetExtent(GetTriggerBoundsWR()).GetZ() + mTileSize - 0.01f) / mTileSize)))
, mGridCellCount((mGridDimX + 1) * (mGridDimY + 1))
, mPatchDimX(0)
, mPatchDimY(0)
, mComputedGridCellCount(0)
, mVolumeLink(volumeLink)
, x588_(a11)
, x58c_0_(a15)
, mMorphIn(false)
, mMorphing(false)
, mRecomputeCoverage(true)
, mAlphaIn(false)
, mAlphaOut(false)
, mCameraSubmerged(false) {
  SetRenderActive(true);
  mFluidPlane.reset(NEW CFluidPlaneMP1(fluidType, alpha, rippleIntensity));

  const CObjectId& owner = GetOwnerGOC()->EntityGOC()->GetAreaAssetId();
  mSplashEffects.push_back(rstl::optional_object< TLockedToken< CGenDescription > >());
  mSplashEffects.push_back(rstl::optional_object< TLockedToken< CGenDescription > >());
  mSplashEffects.push_back(rstl::optional_object< TLockedToken< CGenDescription > >());
  if (mSplashParticle1 != CObjectId::Invalid()) {
    mSplashEffects[0] = TLockedToken< CGenDescription >(
        NParticleUtilsMP1::build_unlocked_gen_description(mSplashParticle1, owner));
  }
  if (mSplashParticle2 != CObjectId::Invalid()) {
    mSplashEffects[1] = TLockedToken< CGenDescription >(
        NParticleUtilsMP1::build_unlocked_gen_description(mSplashParticle2, owner));
  }
  if (mSplashParticle3 != CObjectId::Invalid()) {
    mSplashEffects[2] = TLockedToken< CGenDescription >(
        NParticleUtilsMP1::build_unlocked_gen_description(mSplashParticle3, owner));
  }
  if (mVisorRunoffParticle != CObjectId::Invalid()) {
    mVisorRunoffEffect = TLockedToken< CGenDescription >(
        NParticleUtilsMP1::build_unlocked_gen_description(mVisorRunoffParticle, owner));
  }
  if (mUnmorphVisorRunoffParticle != CObjectId::Invalid()) {
    mUnmorphVisorRunoffEffect = TLockedToken< CGenDescription >(
        NParticleUtilsMP1::build_unlocked_gen_description(mUnmorphVisorRunoffParticle, owner));
  }

  mSplashSounds.push_back(splashSfx1);
  mSplashSounds.push_back(splashSfx2);
  mSplashSounds.push_back(splashSfx3);
  SetTestsCamera(true);
  CalculateRenderBounds();
  SetThermalFlags(thermalCold ? kTF_Hot : kTF_Cold); // as in the GameCube game: the name is off
  if (!GetActive()) {
    mAlpha = 0.f;
    mFogBias = 0.f;
    mFogMagnitude = 0.f;
  }
  SetCoverageOn(true);
}

void CScriptWaterMP1::SetCoverageOn(bool recompute) {
  const int dimX = int(__builtin_floorf((GetExtent(GetTriggerBoundsWR()).GetX() + mTileSize - 0.01f) / mTileSize));
  const int dimY = int(__builtin_floorf((GetExtent(GetTriggerBoundsWR()).GetZ() + mTileSize - 0.01f) / mTileSize));
  mGridCellCount = (dimX + 1) * (dimY + 1);
  mComputedGridCellCount = mGridCellCount;
  mVertIntersects.reset();
  if (mTileIntersects.get() == nullptr || mGridDimX != dimX || mGridDimY != dimY) {
    mTileIntersects.reset(NEW char[dimX * dimY]);
  }
  mGridDimX = dimX;
  mGridDimY = dimY;
  for (int y = 0; y < mGridDimY; ++y) {
    char* row = mTileIntersects.get() + y * mGridDimX;
    for (int x = 0; x < mGridDimX; ++x) {
      row[x] = true;
    }
  }
  if (mPatchIntersects.get() == nullptr || mPatchDimX != 0 || mPatchDimY != 0) {
    mPatchIntersects.reset(NEW signed char[32]);
  }
  for (int i = 0; i < 32; ++i) {
    mPatchIntersects.get()[i] = 1;
  }
  mPatchDimX = 0;
  mPatchDimY = 0;
  mRecomputeCoverage = recompute;
}

CScriptWaterMP1::~CScriptWaterMP1() {}

void CScriptWaterMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender,
                                      CStateManager& mgr) {
  switch (msg) {
  case kSM_Next:
    if (GetActive()) {
      mMorphIn = !mMorphIn;
      if (mMorphIn) {
        CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
        for (auto it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
          if (!IsMP1Connection(mgr, *it, kSS_Play, kSM_Activate, true)) {
            continue;
          }
          CUniqueIdEnumerator ids = mgr.GetObjectManager().GetUniqueIdListForConnection(it->mTarget);
          if (!ids.HasNext()) {
            continue;
          }
          if (const CScriptTriggerMP1* trigger =
                  TCastToConstPtr< CScriptTriggerMP1 >(logic.GetObjectById(ids.GetNext()))) {
            mPositionMorphed = trigger->GetTranslation();
            mExtentMorphed = GetExtent(trigger->GetTriggerBounds());
            mDamageMorphed = trigger->GetDamageInfo().GetDamage();
            mPositionOrig = GetTranslation();
            mExtentOrig = GetExtent(GetTriggerBounds());
            mDamageOrig = GetDamageInfo().GetDamage();
            break;
          }
        }
      }
      SetMorphing(mgr, true);
    }
    break;
  case kSM_Activate:
    mAlphaOut = false;
    if (close_enough(mAlphaInTime, 0.f)) {
      mAlpha = mFluidPlane->GetAlpha();
      mFogBias = mOrigFogBias;
      mFogMagnitude = mOrigFogMagnitude;
    } else {
      mAlphaIn = true;
    }
    break;
  case kSM_Action:
    mAlphaIn = false;
    if (close_enough(mAlphaOutTime, 0.f)) {
      mAlpha = 0.f;
      mFogBias = 0.f;
      mFogMagnitude = 0.f;
    } else {
      mAlphaOut = true;
    }
    break;
  case kSM_Deactivate:
  case kSM_Deleted:
    DeleteSplashInhabitants(mgr);
    break;
  default:
    break;
  }
  CScriptTriggerMP1::AcceptScriptMsg(msg, sender, mgr);
}

void CScriptWaterMP1::SetMorphing(CStateManager& mgr, bool morphing) {
  if (morphing != mMorphing) {
    mMorphing = morphing;
    SetCoverageOn(!morphing);
  }
  if (CWaterMP1GOC* component = CWaterMP1GOC::CastToPtr(*GetOwnerGOC())) {
    component->SetFlowOverride(mgr, morphing   ? CWaterMP1GOC::kFOT_Morphing
                                    : mMorphIn ? CWaterMP1GOC::kFOT_Morphed
                                               : CWaterMP1GOC::kFOT_None);
  }
}

void CScriptWaterMP1::DeleteSplashInhabitants(CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const TUniqueId camera = logic.GetCameraManager()->GetCurrentCameraId();
  if (camera != kInvalidUniqueId && CameraInside()) {
    logic.DeliverScriptMsg(camera, GetUniqueId(), kSM_RemoveSplashInhabitant);
  }
  for (auto it = mWaterInhabitants.begin(); it != mWaterInhabitants.end();) {
    auto next = it;
    ++next;
    if (CActorMP1* actor = TCastToPtr< CActorMP1 >(logic.ObjectById(it->first))) {
      actor->AcceptScriptMsg(kSM_RemoveSplashInhabitant, GetUniqueId(), mgr);
      mWaterInhabitants.erase(it);
    }
    it = next;
  }
}

const CScriptWaterMP1* CScriptWaterMP1::GetWaterMorphTarget(const CStateManager& mgr) const {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  for (auto it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
    if (!IsMP1Connection(mgr, *it, kSS_Play, kSM_Activate, true)) {
      continue;
    }
    CUniqueIdEnumerator ids = mgr.GetObjectManager().GetUniqueIdListForConnection(it->mTarget);
    if (!ids.HasNext()) {
      continue;
    }
    if (const CScriptWaterMP1* water =
            TCastToConstPtr< CScriptWaterMP1 >(logic.GetObjectById(ids.GetNext()))) {
      return water;
    }
  }
  return nullptr;
}

void CScriptWaterMP1::Touch(CActorMP1& other, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }
  CScriptTriggerMP1::Touch(other, mgr);
  if (other.GetMaterialList().HasMaterial(kMT_Trigger)) {
    return;
  }
  for (auto it = mWaterInhabitants.begin(); it != mWaterInhabitants.end(); ++it) {
    if (it->first == other.GetUniqueId()) {
      it->second = true;
      return;
    }
  }
  const rstl::optional_object< CAABox > touchBounds = other.GetTouchBounds();
  if (!touchBounds.valid()) {
    return;
  }
  mWaterInhabitants.push_back(rstl::pair< TUniqueId, bool >(other.GetUniqueId(), true));
  if (touchBounds->DoBoundsOverlap(GetTriggerBoundsWR())) {
    other.FluidFXThink(kFS_EnteredFluid, *this, mgr);
  }
  GameLogicMP1(mgr).DeliverScriptMsg(&other, GetUniqueId(), kSM_AddSplashInhabitant);
}

void CScriptWaterMP1::UpdateSplashInhabitants(CStateManager& mgr) {
  if (mWaterInhabitants.begin() == mWaterInhabitants.end()) {
    return;
  }
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  for (auto it = mWaterInhabitants.begin(); it != mWaterInhabitants.end();) {
    auto next = it;
    ++next;
    CActorMP1* actor = TCastToPtr< CActorMP1 >(logic.ObjectById(it->first));
    const float top = GetTriggerBoundsWR().GetMaxPoint().GetY();
    if (actor == nullptr) {
      mWaterInhabitants.erase(it);
      it = next;
      continue;
    }
    const rstl::optional_object< CAABox > touchBounds = actor->GetTouchBounds();
    const bool intersects = touchBounds.valid() && touchBounds->GetMinPoint().GetY() <= top &&
                            touchBounds->GetMaxPoint().GetY() >= top;
    float upSpeed = 0.f;
    if (const CGameProjectileMP1* projectile = TCastToPtr< CGameProjectileMP1 >(actor)) {
      upSpeed = projectile->GetVelocity().GetY();
    } else if (const CPhysicsActorMP1* physics = TCastToPtr< CPhysicsActorMP1 >(actor)) {
      upSpeed = physics->GetVelocityWR(mgr).GetY();
    }
    if (it->second) {
      if (intersects) {
        actor->FluidFXThink(kFS_InFluid, *this, mgr);
      }
      logic.DeliverScriptMsg(actor, GetUniqueId(), kSM_UpdateSplashInhabitant);
      it->second = false;
    } else {
      mWaterInhabitants.erase(it);
      // New: one that is fast enough to be over the surface already splashes, too.
      if (intersects || (upSpeed > 0.f && actor->GetTranslation().GetY() >= top)) {
        actor->FluidFXThink(kFS_LeftFluid, *this, mgr);
      }
      logic.DeliverScriptMsg(actor, GetUniqueId(), kSM_RemoveSplashInhabitant);
    }
    it = next;
  }
}

// The component that draws it: one it is linked to, or else one of its own object.
static inline CGameObjectComponent* FindVolume(const CScriptWaterMP1& water,
                                               const CStateManagerObject& objects,
                                               NScriptMsg::EScriptLink link,
                                               EComponentInterfaceType type) {
  TUniqueId id = water.GetOwnerGOC()->FindLinkedComponent(objects, link, type);
  if (id == kInvalidUniqueId) {
    id = water.GetOwnerGOC()->EntityGOC()->GetFirstComponentByInterfaceType(objects, type);
  }
  return objects.GetComponentById(id);
}

CLavaRenderVolumeGOC* CScriptWaterMP1::LavaRenderVolume(CStateManager& mgr) const {
  return CLavaRenderVolumeGOC::CastToPtr(
      FindVolume(*this, mgr.GetObjectManager(), mVolumeLink, skLavaVolume));
}

const CLavaRenderVolumeGOC* CScriptWaterMP1::GetLavaRenderVolume(const CStateManager& mgr) const {
  return CLavaRenderVolumeGOC::CastToConstPtr(
      FindVolume(*this, mgr.GetObjectManager(), mVolumeLink, skLavaVolume));
}

CWaterRenderVolumeGOC* CScriptWaterMP1::WaterRenderVolume(CStateManager& mgr) const {
  return CWaterRenderVolumeGOC::CastToPtr(
      FindVolume(*this, mgr.GetObjectManager(), mVolumeLink, skWaterVolume));
}

const CWaterRenderVolumeGOC* CScriptWaterMP1::GetWaterRenderVolume(const CStateManager& mgr) const {
  return CWaterRenderVolumeGOC::CastToConstPtr(
      FindVolume(*this, mgr.GetObjectManager(), mVolumeLink, skWaterVolume));
}

// Lava is brighter around the ball, over half a second.
void CScriptWaterMP1::UpdateLavaHighlight(CStateManager& mgr, float dt) {
  CLavaRenderVolumeGOC* volume = LavaRenderVolume(mgr);
  if (volume == nullptr) {
    return;
  }
  CVector3f pos = volume->GetSurfaceHighlightPosition();
  const CPlayerMP1* player = GameLogicMP1(mgr).GetPlayer();
  bool inside = false;
  if (player->GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed) {
    pos = player->GetMorphBall()->GetBallCenter();
    inside = GetTriggerBoundsWR().GetMaxPoint().GetY() - pos.GetY() >= 0.25f;
  }
  const float step = dt * FastReciprocalF(0.5f);
  mHighlightAmount = inside ? rstl::min_val(mHighlightAmount + step, 1.f)
                            : rstl::max_val(mHighlightAmount - step, 0.f);
  volume->SetSurfaceHighlightInfo(pos, 2.f, 0.775f, mHighlightAmount);
}

void CScriptWaterMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }
  CScriptTriggerMP1::Think(dt, mgr);
  UpdateSplashInhabitants(mgr);
  const CFluidPlaneMP1::EFluidType type = mFluidPlane->GetFluidType();
  if (type == CFluidPlaneMP1::kFT_ThickLava || type == CFluidPlaneMP1::kFT_Lava) {
    UpdateLavaHighlight(mgr, dt);
  }

  if (mAlphaOut) {
    mAlpha -= dt * mFluidPlane->GetAlpha() * mAlphaOutRecip;
    mFogBias -= dt * mOrigFogBias * mAlphaOutRecip;
    mFogMagnitude -= dt * mOrigFogMagnitude * mAlphaOutRecip;
    if (mAlpha <= 0.f) {
      mFogMagnitude = 0.f;
      mFogBias = 0.f;
      mAlpha = 0.f;
      mAlphaOut = false;
    }
  } else if (mAlphaIn) {
    mAlpha += dt * mFluidPlane->GetAlpha() * mAlphaInRecip;
    mFogBias -= dt * mOrigFogBias * mAlphaInRecip;
    mFogMagnitude -= dt * mOrigFogMagnitude * mAlphaInRecip;
    if (mAlpha > mFluidPlane->GetAlpha()) {
      mAlpha = mFluidPlane->GetAlpha();
      mFogBias = mOrigFogBias;
      mFogMagnitude = mOrigFogMagnitude;
      mAlphaIn = false;
    }
  }

  if (mMorphing) {
    bool stillMorphing = true;
    if (mMorphIn) {
      mMorphFactor += dt / mMorphInTime;
      if (mMorphFactor > 1.f) {
        mMorphFactor = 1.f;
        stillMorphing = false;
      }
    } else {
      mMorphFactor -= dt / mMorphOutTime;
      if (mMorphFactor < 0.f) {
        mMorphFactor = 0.f;
        stillMorphing = false;
      }
    }
    SetTranslation(mPositionOrig * (1.f - mMorphFactor) + mPositionMorphed * mMorphFactor);
    DamageInfo().SetDamage(mDamageOrig * (1.f - mMorphFactor) + mDamageMorphed * mMorphFactor);
    const CVector3f extent = mExtentOrig * (1.f - mMorphFactor) + mExtentMorphed * mMorphFactor;
    SetTriggerBounds(CAABox(extent * -0.5f, extent * 0.5f));
    CalculateRenderBounds();
    if (stillMorphing) {
      SetCoverageOn(false);
    } else {
      SetMorphing(mgr, false);
    }
  }
  UpdateCoverage(mgr, 4);
}

// Looks for the ground under some more corners of the grid; when all are known, the tiles without
// any aren't water. The patches of tiles are left as they are.
void CScriptWaterMP1::UpdateCoverage(const CStateManager& mgr, int count) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (mRecomputeCoverage) {
    mComputedGridCellCount = 0;
    mVertIntersects.reset();
    mRecomputeCoverage = false;
  }
  if (mComputedGridCellCount >= mGridCellCount) {
    return;
  }
  if (mVertIntersects.get() == nullptr) {
    mVertIntersects.reset(NEW bool[(mGridDimX + 1) * (mGridDimY + 1)]);
  }
  const CVector3f down(-0.f, -1.f, 0.f);
  const float baseY = GetTriggerBoundsWR().GetMaxPoint().GetY() + gkFluidMaxCrest;
  const CVector3f base = GetTriggerBoundsWR().GetMinPoint();
  int column = mComputedGridCellCount % (mGridDimX + 1);
  const int row = mComputedGridCellCount / (mGridDimX + 1);
  const float height = GetTriggerBounds().GetMaxPoint().GetY() - GetTriggerBounds().GetMinPoint().GetY();
  const float length = __builtin_fminf(2.f * height + gkFluidMaxCrest, kMaxRayLength);
  float offsetX = mTileSize * float(column);
  float offsetZ = mTileSize * float(row);
  bool* vert = mVertIntersects.get() + mComputedGridCellCount;
  for (int i = mComputedGridCellCount;
       i < rstl::min_val(mGridCellCount, mComputedGridCellCount + count); ++i, ++vert) {
    const CVector3f pos(offsetX + base.GetX(), baseY, offsetZ + base.GetZ());
    *vert = logic.RayStaticIntersection(pos, down, length, skSolidFilter).IsValid();
    ++column;
    offsetX += mTileSize;
    if (column > mGridDimX) {
      offsetZ += mTileSize;
      offsetX = 0.f;
      column = 0;
    }
  }
  mComputedGridCellCount += count;
  if (mComputedGridCellCount >= mGridCellCount) {
    mComputedGridCellCount = mGridCellCount;
    mTileIntersects.reset(NEW char[mGridDimX * mGridDimY]);
    for (int y = 0; y < mGridDimY; ++y) {
      char* tiles = mTileIntersects.get() + y * mGridDimX;
      const bool* verts = mVertIntersects.get() + y * (mGridDimX + 1);
      for (int x = 0; x < mGridDimX; ++x, ++tiles, ++verts) {
        *tiles = verts[0] || verts[1] || verts[mGridDimX + 1] || verts[mGridDimX + 2];
      }
    }
    mVertIntersects.reset();
  }
}

void CScriptWaterMP1::CalculateRenderBounds() {
  const CAABox& bounds = GetTriggerBounds();
  const CVector3f min(bounds.GetMinPoint().GetX(), bounds.GetMaxPoint().GetY() - 1.f,
                      bounds.GetMinPoint().GetZ());
  const CVector3f worldMin = min + GetTranslation();
  const CVector3f max(bounds.GetMaxPoint().GetX(), bounds.GetMaxPoint().GetY() + 1.f,
                      bounds.GetMaxPoint().GetZ());
  const CVector3f worldMax = max + GetTranslation();
  SetRenderBounds(CAABox(worldMin, worldMax));
}

CAABox CScriptWaterMP1::GetSortingBounds(const CStateManager& mgr) const {
  const CAABox& bounds = GetRenderBoundsCached();
  CVector3f max = bounds.GetMaxPoint();
  max.SetY(rstl::max_val(max.GetY(), max.GetY() - 1.f + mFogBias + mFogMagnitude));
  return CAABox(bounds.GetMinPoint(), max);
}

void CScriptWaterMP1::UpdateSurfaceTransform(CStateManager& mgr) {
  CWaterRenderVolumeGOC* water = WaterRenderVolume(mgr);
  CLavaRenderVolumeGOC* lava = LavaRenderVolume(mgr);
  if (water != nullptr) {
    const float top = GetTriggerBoundsWR().GetMaxPoint().GetY();
    water->SetSurfaceOffset(top - GetTranslation().GetY());
  } else if (lava != nullptr) {
    const float top = GetTriggerBoundsWR().GetMaxPoint().GetY();
    lava->SetSurfaceOffset(top - GetTranslation().GetY());
  }
}

void CScriptWaterMP1::AddCollider(CStateManager& mgr, const CVector3f& pos, float scale) const {
  if (CWaterRenderVolumeGOC* water = WaterRenderVolume(mgr)) {
    water->AddCollider(pos, scale);
  } else if (CLavaRenderVolumeGOC* lava = LavaRenderVolume(mgr)) {
    lava->AddCollider(pos, scale);
  }
}

void CScriptWaterMP1::AddToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const {
  if (!GetPreRenderClipped()) {
    const float top = GetTriggerBounds().GetMaxPoint().GetY() + GetTranslation().GetY();
    GameLogicMP1(mgr).AddPlaneObject(*this, CPlane(CUnitVector3f(0.f, 1.f, 0.f), top),
                                     GetSortingBounds(mgr));
  }
}

void CScriptWaterMP1::PreRender(CStateManager& mgr, const CFrustumPlanes& planes) {
  if (GetAllowUseAsSortPlane(mgr)) {
    SetPreRenderClipped(!planes.BoxInFrustumPlanes(GetSortingBounds(mgr)));
    if (!GetPreRenderClipped()) {
      mFrustum = planes;
    }
  } else {
    SetPreRenderClipped(true);
  }
  UpdateSurfaceTransform(mgr);
}

bool CScriptWaterMP1::GetAllowUseAsSortPlane(const CStateManager& mgr) const {
  if (const CWaterRenderVolumeGOC* water = GetWaterRenderVolume(mgr)) {
    return water->GetAllowUseAsSortPlane();
  }
  return GetLavaRenderVolume(mgr) != nullptr;
}

void CScriptWaterMP1::Render(const CStateManager& mgr) const {
  if (GetActive() && !GetPreRenderClipped()) {
    const CLavaRenderVolumeGOC* lava = GetLavaRenderVolume(mgr);
    if (lava != nullptr && lava->GetSceneNode() != nullptr) {
      const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
      CLavaSurfaceSceneNodeProxyMP1* node = lava->GetSceneNode();
      CGameRenderCommandState& state = *logic.RenderCommandState();
      node->Set92(10);
      if (logic.GetPlayerState()->GetActiveVisor(mgr) == CPlayerStateMP1::kPV_Thermal &&
          (GetThermalFlags() & kTF_Hot) != 0) {
        node->QueueRenderThermal(state);
      } else {
        node->QueueRenderDefault(state);
      }
    }
    const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    const CWaterRenderVolumeGOC* water = GetWaterRenderVolume(mgr);
    if (water != nullptr && water->GetSceneNode() != nullptr) {
      CWaterSceneNodeProxy* node = water->GetSceneNode();
      if (logic.GetPlayerState()->GetActiveVisor(mgr) == CPlayerStateMP1::kPV_XRay) {
        node->SetOpacityMultiplier(mXRayOpacity);
      } else {
        node->ResetOpacityMultiplier();
      }
    }
  }
  CActorMP1::Render(mgr);
}

int CScriptWaterMP1::GetSplashIndex(float scale) const {
  int index = int(scale * 3.f);
  if (index >= 3) {
    index -= 1;
  }
  return index;
}

const rstl::optional_object< TLockedToken< CGenDescription > >&
CScriptWaterMP1::GetSplashEffect(float scale) const {
  return mSplashEffects[GetSplashIndex(scale)];
}

CObjectId CScriptWaterMP1::GetSplashSound(float scale) const {
  return mSplashSounds[GetSplashIndex(scale)];
}

float CScriptWaterMP1::GetSplashEffectScale(float scale) const {
  if (close_enough(scale, 1.f)) {
    return kSplashScales[5];
  }
  const int index = GetSplashIndex(scale);
  scale *= 3.f;
  scale -= __builtin_floorf(scale);
  return (1.f - scale) * kSplashScales[index * 2] + scale * kSplashScales[index * 2 + 1];
}

EWeaponCollisionResponseTypes
CScriptWaterMP1::GetCollisionResponseType(CStateManager& mgr, const CVector3f& pos,
                                          const CVector3f& dir, const CWeaponModeMP1& mode,
                                          int attributes) const {
  return kWCR_Water;
}

bool CScriptWaterMP1::IsPointInsideCoverage(const CVector3f& point) const {
  if (mTileIntersects.get() == nullptr) {
    return true;
  }
  const float pointX = point.GetX();
  const int x = int((pointX - GetTriggerBoundsWR().GetMinPoint().GetX()) / mTileSize);
  if (x < 0 || x >= mGridDimX) {
    return false;
  }
  const float pointZ = point.GetZ();
  const int y = int((pointZ - GetTriggerBoundsWR().GetMinPoint().GetZ()) / mTileSize);
  if (y < 0 || y >= mGridDimY) {
    return false;
  }
  return mTileIntersects.get()[x + mGridDimX * y] != 0;
}

int CScriptWaterMP1::GetPatchState(int x, int y) const {
  return mPatchIntersects.get()[x + mPatchDimX * y];
}

void CScriptWaterMP1::TestCameraPositionImpl(CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if ((GetTriggerFlags() & kTFL_DetectCamera) == 0 && !GetTestsCamera()) {
    return;
  }
  CGameCameraMP1& camera = logic.GetCameraManager()->CurrentCamera(mgr);
  const CVector3f pos = camera.GetTranslation();
  const bool inside = GetTriggerBoundsWR().PointInside(pos);
  if (inside && !mCameraSubmerged) {
    logic.DeliverScriptMsg(&camera, GetUniqueId(), kSM_AddSplashInhabitant);
  } else if (!inside && mCameraSubmerged) {
    logic.DeliverScriptMsg(&camera, GetUniqueId(), kSM_RemoveSplashInhabitant);
  }
  mCameraSubmerged = inside;
}

void* CScriptWaterMP1::TypesMatch(int type) const {
  if (type == kTI_CScriptWaterMP1) {
    return const_cast< CScriptWaterMP1* >(this);
  }
  return CScriptTriggerMP1::TypesMatch(type);
}
