#include "MetroidPrime/CEnvFxManagerMP1.hpp"

#include "Collision/CCollidableAABoxMP1.hpp"
#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CRayCastResultMP1.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/CResourceFactory.hpp"
#include "Kyoto/Graphics/NRenderSceneNodeProxyUtil.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CEnvFxContextSceneNodeMPTProxy.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CGameCameraMP1.hpp"
#include "MetroidPrime/HUD/CHUDVisorEffectData.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NCollisionMP1.hpp"
#include "MetroidPrime/NMP1AudioSounds.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/NRenderLooseData.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/ScriptLoader/SLdrEnvFxLooseData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRenderLooseDataMP1.hpp"
#include "MetroidPrime/ScriptObjects/CHUDBillboardEffectMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptTriggerMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaterMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/TMP1ObjectIterator.hpp"
#include "libm.h"

static const int kGridSize = 8;
static const short kCellExtent = 0x800; // 8
static const int kWrapMask = 0x3fff;    // 64: where a particle comes back in on the other side
static const float kCellSize = 7.9375f;
static const CColor4f skWhite(1.f, 1.f, 1.f, 1.f);

// What stops the rain.
static const CMaterialFilterMP1 skRainFilter = CMaterialFilterMP1::MakeIncludeExclude(
    CMaterialListMP1(kMT_Solid, kMT_Trigger), CMaterialListMP1(kMT_ProjectilePassthrough, kMT_SeeThrough));
[[clang::no_destroy]] static const CIncludeExcludeCollisionFilterMP1 skRainCollisionFilter(skRainFilter);

int GetVolumeForDensity(float density) {
  return int(density < 0.1f ? density / 0.1f * 74.f : density / 0.9f * 21.f + 74.f);
}

static inline uchar GetTextureDepth(const CObjectId& texture) {
  if (texture == CObjectId::Invalid()) {
    return 1;
  }
  const uint depth = NRenderSceneNodeProxyUtil::get_texture_depth(*gpResourceStore, texture, CObjectId::Invalid());
  return uchar(depth < 64 ? depth : 64);
}

static inline uchar GetVariant(CRandom16& random, uchar depth) { return uchar(random.Next() % depth); }

CEnvFxManagerMP1::CEnvFxManagerMP1()
: mEffectType(NGameAreaMP1::kEFX_None)
, mColorIntensity(1.f)
, mTextureDepths{1, 1, 1, 1}
, mBounds(CVector3f(-63.5f, -63.5f, -63.5f), CVector3f(63.5f, 63.5f, 63.5f))
, mFocusCellPosition(CVector3f::skZeroVector)
, mSplashActive(false)
, mFirstSnowForce(0.f)
, mSplashCell(-1)
, mPlayerCell(-1)
, mPlayerHeight(0.f)
, mRainMagnitude(0.f)
, mTargetDensity(0.f)
, mDensitySpeed(0.f)
, mOpacity(1.f)
, mTargetOpacity(1.f)
, mOpacitySpeed(1.f)
, mSplashRate(0.f)
, mRainSoundFactor(0.f)
, mVisorEffect(kInvalidUniqueId)
, mSoundActive(false)
, mSeed(0)
, mData(rstl::make_ncrc_ptr< SLdrEnvFxLooseData >())
, mUnderwater(false)
, mWrapX(0)
, mWrapZ(0) {
  {
    SLdrRenderLooseDataMP1 data;
    if (NRenderLooseDataMP1::load_render_data(data, *gpResourceFactoryImpl, *gpResourceStore)) {
      *mData = rstl::move(data.mEnvFxLooseData);
      mVisorEffectDesc = TLockedToken< CGenDescription >(gpResourceStore->GetObj(
          CObjectTag('GENP', mData->mEnvFxRainLooseData.x10_, CObjectId::Invalid(), nullptr)));
      mTextureDepths[NGameAreaMP1::kEFX_Rain] = GetTextureDepth(mData->mEnvFxRainLooseData.x0_);
      mTextureDepths[NGameAreaMP1::kEFX_Snow] = GetTextureDepth(mData->mEnvFxSnowLooseData.x0_);
      mTextureDepths[NGameAreaMP1::kEFX_UnderwaterFlake] = GetTextureDepth(mData->mEnvFxUnderwaterLooseData.x0_);
    }
  }
  CRandom16 random(0);
  mGrids.reserve(kGridSize * kGridSize);
  for (int i = 0; i < kGridSize; ++i) {
    for (int j = 0; j < kGridSize; ++j) {
      const CEnvFxManagerGrid grid(CVector2_Fixed8_8(short(j * kCellExtent), short(i * kCellExtent)),
                                   CVector2_Fixed8_8(kCellExtent, kCellExtent), 171);
      mGrids.push_back(grid);
    }
  }
  mVisibility.Initialize(kGridSize * kGridSize);
  mDirtyCells.resize(kGridSize * kGridSize, true);
  const float min = mData->mEnvFxSnowLooseData.x10_;
  const float max = mData->mEnvFxSnowLooseData.x14_;
  for (int i = 0; i < 16; ++i) {
    mSnowDrifts.push_back(CVector3f(0.f, 1.f, 0.f) * random.RangeF(min, max));
  }
}

CEnvFxManagerMP1::~CEnvFxManagerMP1() {}

CVector3f CEnvFxManagerMP1::GetParticleBoundsToWorldScale() const {
  return (mBounds.GetMaxPoint() - mBounds.GetMinPoint()) * 0.007874016f;
}

CTransform4f CEnvFxManagerMP1::GetModelToWorld() const {
  return CTransform4f::Translate(mFocusCellPosition) * CTransform4f::Translate(CVector3f(-31.75f, -31.75f, -31.75f)) *
         CTransform4f::Scale(GetParticleBoundsToWorldScale());
}

void CEnvFxManagerMP1::MoveWrapCells(int x, int z) {
  if (x == 0 && z == 0) {
    return;
  }
  mWrapX = (mWrapX + x) % kGridSize;
  mWrapZ = (mWrapZ + z) % kGridSize;
  if (mWrapX < 0) {
    mWrapX += kGridSize;
  }
  if (mWrapZ < 0) {
    mWrapZ += kGridSize;
  }
  const bool all = __builtin_fabs(double(x)) >= 8.0 || __builtin_fabs(double(z)) >= 8.0;
  for (int i = 0; i < kGridSize; ++i) {
    for (int j = 0; j < kGridSize; ++j) {
      const int cell = i * kGridSize + j;
      CEnvFxManagerGrid& grid = mGrids[cell];
      if (all) {
        grid.mDensity = 0.f;
        mDirtyCells.set(cell, true);
      } else {
        const int column = (j + mWrapX) % kGridSize;
        const int row = (mWrapZ + i) % kGridSize;
        if ((x > 0 && column < x) || (x < 0 && column >= x + kGridSize) || (z > 0 && row < z) ||
            (z < 0 && row >= z + kGridSize)) {
          grid.mDensity = 0.f;
          mDirtyCells.set(cell, true);
        }
      }
      grid.mPosition.mX = short((grid.mPosition.mX + x * kCellExtent) & kWrapMask);
      grid.mPosition.mY = short((grid.mPosition.mY + z * kCellExtent) & kWrapMask);
    }
  }
}

void CEnvFxManagerMP1::Initialize(CStateManager& mgr) {
  mNode.reset(CEnvFxContextSceneNodeMPTProxy::Build(
      mgr.SceneManager()->GetMasterScene(), false, 9,
      CEnvFxContextSceneNodeMPTCreateData(CContextSceneNodeCreateData("EnvFx"), gpResourceStore, mData)));
}

void CEnvFxManagerMP1::Destroy() {
  mVisorEffect = kInvalidUniqueId;
  mNode.reset();
  mSoundActive = false;
  if (mLeftSound.IsValid()) {
    mLeftSound.Stop();
    mLeftSound.SetNull();
  }
  if (mRightSound.IsValid()) {
    mRightSound.Stop();
    mRightSound.SetNull();
  }
}

inline float CEnvFxManagerMP1::GetNextDensity(float density, float dt) const {
  const float delta = mTargetDensity - density;
  float slow = __builtin_fabsf(delta) / 0.15f;
  if (slow > 1.f) {
    slow = 1.f;
  }
  const float limit = mDensitySpeed / 11000.f * dt;
  return density + slow * CMath::Clamp(-limit, delta, limit);
}

void CEnvFxManagerMP1::Update(CStateManager& mgr, float dt) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const rstl::ncrc_ptr< CAreaGameLogicMP1 > current(mgr.AreaManager()->GetCurrentArea()->GameLogicMP1());
  if (current.get() != nullptr) {
    mEffectType = current->GetEnvFxType();
  } else {
    mEffectType = NGameAreaMP1::kEFX_None;
  }
  if (current.get() == nullptr ||
      (mEffectType == NGameAreaMP1::kEFX_None && current->GetAreaAttributes() == nullptr)) {
    for (const rstl::ncrc_ptr< CGameArea >& area : mgr.AreaManager()->GetLoadedAreas()) {
      const rstl::ncrc_ptr< CAreaGameLogicMP1 > other(area->GameLogicMP1());
      if (other.get() != nullptr) {
        const NGameAreaMP1::EEnvFxType type = other->GetEnvFxType();
        if (type != NGameAreaMP1::kEFX_None) {
          mEffectType = type;
          break;
        }
      }
    }
  }

  const CCameraManagerMP1* const cameras = logic.GetCameraManager();
  const CTransform4f& camera = cameras->GetCurrentCamera(mgr).GetTransform();
  const bool wasUnderwater = mUnderwater;
  mUnderwater = cameras->GetInsideFluid(mgr) || mEffectType == NGameAreaMP1::kEFX_UnderwaterFlake;
  if (mUnderwater) {
    mSplashCell = -1;
    mPlayerCell = -1;
    mSplashActive = false;
    SetHudEffectGeneratorRateScalar(mgr, 0.f);
  }
  UpdateSound(mgr);
  UpdateVisorSplashes(dt, mgr, camera);
  if (mEffectType == NGameAreaMP1::kEFX_None) {
    for (int i = mGrids.size() - 1; i >= 0; --i) {
      if (mVisibility.mVisible[i]) {
        mGrids[i].mParticles.clear();
        mGrids[i].mVariants.clear();
      }
    }
    return;
  }

  mRainMagnitude = GetNextDensity(mRainMagnitude, dt);
  if (mTargetOpacity != mOpacity) {
    const float step = mOpacitySpeed * dt;
    if (mTargetOpacity > mOpacity) {
      const float next = mOpacity + step;
      mOpacity = mTargetOpacity < next ? mTargetOpacity : next;
    } else {
      const float next = mOpacity - step;
      mOpacity = next < mTargetOpacity ? mTargetOpacity : next;
    }
  }

  const CVector3f scale = GetParticleBoundsToWorldScale();
  const CVector3f worldToGrid(1.f / scale.GetX(), 1.f / scale.GetY(), 1.f / scale.GetZ());
  const CVector3f focus = camera.GetTranslation() + camera.GetColumn(2) * 23.8125f;
  const CVector3f cell(focus.GetX() - fmodf(focus.GetX(), kCellSize), focus.GetY(),
                       focus.GetZ() - fmodf(focus.GetZ(), kCellSize));
  const CVector3f moved = mFocusCellPosition - cell;
  mFocusCellPosition = cell;
  MoveWrapCells(int(moved.GetX() / kCellSize), int(moved.GetZ() / kCellSize));
  if (wasUnderwater != mUnderwater) {
    ResetCellCache();
  }
  if (cameras->IsInCinematicCamera()) {
    for (int i = 0; i < mGrids.size(); ++i) {
      mGrids[i].mDensity = mRainMagnitude;
    }
  } else {
    for (int i = 0; i < mGrids.size(); ++i) {
      mGrids[i].mDensity = GetNextDensity(mGrids[i].mDensity, dt);
    }
  }

  // Only up and down: to the sides whole cells move.
  CVector3_Fixed8_8 offset(worldToGrid.GetX() * 0.f, worldToGrid.GetY() * moved.GetY(), worldToGrid.GetZ() * 0.f);
  if (mEffectType == NGameAreaMP1::kEFX_UnderwaterFlake) {
    offset.mY += CVector3_Fixed8_8::ToFixed(dt * 0.5f);
  }
  TForces forces;
  CreateForces(offset, forces, dt, mEffectType, worldToGrid);
  const CTransform4f xf = GetModelToWorld();
  const CTransform4f inverse = xf.GetInverse();
  UpdateCellVisibility(mgr, mEffectType, camera, xf, inverse);
  CreateParticles(mEffectType);
  switch (mEffectType) {
  case NGameAreaMP1::kEFX_Snow:
    UpdateSnow(forces);
    break;
  case NGameAreaMP1::kEFX_Rain:
    UpdateRain(offset, worldToGrid, dt);
    break;
  case NGameAreaMP1::kEFX_UnderwaterFlake:
    UpdateUnderwater(offset);
    break;
  default:
    break;
  }
  mFirstSnowForce = fmodf(mFirstSnowForce + (mEffectType == NGameAreaMP1::kEFX_Snow ? 1.f : 0.125f), 256.f);
}

void CEnvFxManagerMP1::SetHudEffectGeneratorRateScalar(CStateManager& mgr, float scale) {
  if (CHUDBillboardEffectMP1* const effect =
          TCastToPtr< CHUDBillboardEffectMP1 >(GameLogicMP1(mgr).ObjectById(mVisorEffect))) {
    effect->GetParticleGen()->SetGeneratorRateScalar(scale);
  }
}

void CEnvFxManagerMP1::UpdateSound(CStateManager& mgr) {
  if (mEffectType == NGameAreaMP1::kEFX_Rain) {
    CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    const CGameObjectComponent& owner = *logic.GetPlayer()->GetOwnerGOC();
    const CTransform4f xf = logic.GetCameraManager()->GetCurrentCameraTransform(mgr);
    if (!mSoundActive) {
      mLeftSound = NMP1AudioUtils::CSfxManager::AddEmitter(NMP1AudioSounds::SFXove_x_rain_lp_00l_looped, owner,
                                                           CTransform4f::skIdentity, CVector3f::skZeroVector, false,
                                                           true, 0xff, 0);
      mRightSound = NMP1AudioUtils::CSfxManager::AddEmitter(NMP1AudioSounds::SFXove_x_rain_lp_00r_looped, owner,
                                                            CTransform4f::skIdentity, CVector3f::skZeroVector, false,
                                                            true, 0xff, 0);
      mSoundActive = true;
    }
    const CVector3f right = xf.GetColumn(0);
    const CVector3f up = xf.GetColumn(1);
    const CVector3f forward = xf.GetColumn(2);
    const CVector3f position = xf.GetTranslation();
    const CTransform4f left = CTransform4f::FromColumns(-forward, up, right, position + right);
    if (mLeftSound.IsValid()) {
      mLeftSound.SetTransformAndVelocity(left, -right);
    }
    const CTransform4f other = CTransform4f::FromColumns(forward, up, -right, position - right);
    if (mRightSound.IsValid()) {
      mRightSound.SetTransformAndVelocity(other, right);
    }
    const float density = mRainMagnitude;
    const int level = GetVolumeForDensity(density);
    const int limited = level < 255 ? level : 255;
    const float volume = NMP1AudioUtils::ConvertVolume(uchar(limited > 0 ? limited : 0));
    const float pitch = float(short(int(density * 8192.f)) - 0x2000) * 0.00012207031f;
    mLeftSound.SetVolume(volume);
    mLeftSound.SetSpatialUserFactor(NMP1AudioUtils::kUserFactor_Rain.GetId(), mRainSoundFactor);
    mLeftSound.SetPitchBend(pitch);
    mRightSound.SetVolume(volume);
    mRightSound.SetSpatialUserFactor(NMP1AudioUtils::kUserFactor_Rain.GetId(), mRainSoundFactor);
    mRightSound.SetPitchBend(pitch);
  } else if (mSoundActive) {
    mLeftSound.Stop();
    mLeftSound.SetNull();
    mRightSound.Stop();
    mRightSound.SetNull();
    mSoundActive = false;
  }
}

void CEnvFxManagerMP1::UpdateVisorSplashes(float, CStateManager& mgr, const CTransform4f& xf) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  bool show = false;
  if (mSplashRate > 0.f) {
    show = true;
  } else if (mSplashActive && mEffectType == NGameAreaMP1::kEFX_Rain && !mUnderwater) {
    show = logic.GetPlayer()->GetMorphballTransitionState() != CPlayerMP1::kMS_Unmorphed ||
           logic.GetPlayerState()->GetCurrentVisor() != CPlayerStateMP1::kPV_Thermal;
  }
  if (mVisorEffectDesc.valid() && show) {
    CHUDBillboardEffectMP1* effect = TCastToPtr< CHUDBillboardEffectMP1 >(logic.ObjectById(mVisorEffect));
    if (effect == nullptr && logic.GetHUDVisorEffectData()->IsValid()) {
      mVisorEffect = CHUDBillboardEffectMP1::CreateHUDBillboardEffect(
          mgr, rstl::optional_object< TToken< CGenDescription > >(*mVisorEffectDesc),
          rstl::optional_object< TToken< CElectricDescription > >(),
          rstl::optional_object< TToken< CParticleElectric2Description > >(), skWhite,
          CHUDBillboardEffectMP1::kST_Unknown1);
      effect = TCastToPtr< CHUDBillboardEffectMP1 >(logic.ObjectById(mVisorEffect));
    }
    if (effect != nullptr) {
      effect->SetRunIndefinitely(true);
      effect->GetParticleGen()->SetParticleEmission(show, CParticleGen::kR_Yes);
      float falling = 0.f;
      float moving = 0.f;
      if (mSplashActive) {
        const float up = CVector3f::Dot(xf.GetColumn(2), CVector3f::skUpVector);
        falling = CMath::FastMax(0.f, up) * mRainMagnitude;
        if (up >= -0.1f) {
          const CPlayerMP1& player = *logic.GetPlayer();
          const CVector3f& worldVelocity = player.GetVelocityWR(mgr);
          const CVector3f velocity = player.GetTransform().TransposeRotate(worldVelocity);
          if (velocity.IsNormalizable()) {
            const float speed = velocity.Magnitude();
            const float amount = CMath::FastMin(1.f, speed / 60.f);
            moving = amount * CVector3f::Dot(velocity * (1.f / speed), CVector3f::skForwardVector);
          }
        }
      }
      SetHudEffectGeneratorRateScalar(
          mgr, mSplashRate + (mEffectType == NGameAreaMP1::kEFX_Rain ? falling + moving : 0.f));
    }
  } else if (mVisorEffect != kInvalidUniqueId) {
    logic.DeleteObjectRequest(mVisorEffect);
    mVisorEffect = kInvalidUniqueId;
  }
  mSplashRate = 0.f;
}

void CEnvFxManagerMP1::ResetCellCache() {
  for (int i = 0; i < mGrids.size(); ++i) {
    mDirtyCells.set(i, true);
  }
}

void CEnvFxManagerMP1::CreateForces(const CVector3_Fixed8_8& offset, TForces& forces, float dt,
                                    NGameAreaMP1::EEnvFxType type, const CVector3f& worldToGrid) const {
  if (type != NGameAreaMP1::kEFX_Snow) {
    return;
  }
  if (const float* const data = NEnvFxSnowForces::get_forces_data()) {
    CVector3f sum(0.f, 0.f, 0.f);
    CVector3_Fixed8_8 last(short(0), short(0), short(0));
    for (int i = 255; i >= 0; --i) {
      sum += CVector3f(data[i * 2] * dt * worldToGrid.GetX(), 0.f * dt * worldToGrid.GetY(),
                       data[i * 2 + 1] * dt * worldToGrid.GetZ());
      const CVector3_Fixed8_8 next(sum.GetX(), sum.GetY(), sum.GetZ());
      forces.push_back(
          CVector3_Fixed8_8(short(next.mX - last.mX), short(next.mY - last.mY), short(next.mZ - last.mZ)));
      last = next;
    }
  }
  for (int i = 0; i < forces.size(); ++i) {
    const CVector3f& drift = mSnowDrifts[i & 15];
    const CVector3_Fixed8_8 extra(drift.GetX() * dt * worldToGrid.GetX(), drift.GetY() * dt * worldToGrid.GetY(),
                                  drift.GetZ() * dt * worldToGrid.GetZ());
    CVector3_Fixed8_8& force = forces[i];
    force.mX = short(offset.mX + force.mX + extra.mX);
    force.mY = short(offset.mY + force.mY + extra.mY);
    force.mZ = short(offset.mZ + force.mZ + extra.mZ);
  }
}

void CEnvFxManagerMP1::UpdateCellVisibility(CStateManager& mgr, NGameAreaMP1::EEnvFxType type,
                                            const CTransform4f& camera, const CTransform4f& xf,
                                            const CTransform4f& inverse) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CPlayerMP1& player = *logic.GetPlayer();
  const CVector3f position = player.GetMorphballTransitionState() == CPlayerMP1::kMS_Unmorphed
                                 ? camera.GetTranslation()
                                 : player.GetBallPosition();
  const CVector3f local = inverse * position;
  mSplashCell = -1;
  mPlayerCell = -1;
  mSplashActive = false;
  CNearList nearList;
  const int x = int(local.GetX() * 256.f);
  const int z = int(local.GetZ() * 256.f);
  float centerX = 0.f;
  float centerZ = 0.f;
  for (int i = 0; i < mGrids.size(); ++i) {
    const CEnvFxManagerGrid& grid = mGrids[i];
    if (grid.Contains(x, z)) {
      mPlayerCell = i;
      const CVector3f center = xf * CVector3f(grid.GetCenterX(), 0.f, grid.GetCenterZ());
      centerX = center.GetX();
      centerZ = center.GetZ();
      break;
    }
  }

  bool isListBuilt = false;
  int done = 0;
  for (int i = 0; i < mGrids.size(); ++i) {
    if (done < 8 && mDirtyCells[i]) { // a few in each frame
      if (type == NGameAreaMP1::kEFX_UnderwaterFlake) {
        mVisibility.mVisible.set(i, true);
        mVisibility.mHeights[i] = -100000.f;
      } else {
        CVector3f start(0.f, 0.f, 0.f);
        if (i == mPlayerCell) {
          start = position + CVector3f(0.f, 500.f, 0.f);
        } else {
          const CEnvFxManagerGrid& grid = mGrids[i];
          start = xf * CVector3f(grid.GetCenterX(), 0.f, grid.GetCenterZ()) + CVector3f(0.f, 500.f, 0.f);
          const int row = mPlayerCell / kGridSize;
          const int column = mPlayerCell % kGridSize;
          if (i / kGridSize >= row - 1 && i / kGridSize <= row + 1 && i % kGridSize <= column + 1 &&
              i % kGridSize >= column - 1) {
            // Next to the player's: nearer to that one.
            start += CVector3f(centerX - start.GetX(), 0.f, centerZ - start.GetZ()).AsNormalizedOrZero() * 6.7468753f;
          }
        }
        const CFixedLengthRay ray(start, static_cast< const CUnitVector3f& >(CVector3f::skDownVector), 1000.f);
        CRayCastResultMP1 hit = NCollisionMP1::RayStaticIntersection(mgr, start, ray.GetDirection(), ray.GetLength(),
                                                                     skRainCollisionFilter);
        if (!hit.IsValid()) {
          mVisibility.mVisible.set(i, false);
        } else {
          if (!isListBuilt) {
            BuildNearList(nearList, mgr);
          }
          for (const TUniqueId& id : nearList.GetIds()) {
            const CScriptTriggerMP1* const trigger = TCastToConstPtr< CScriptTriggerMP1 >(logic.GetObjectById(id));
            if (trigger == nullptr) {
              continue;
            }
            const rstl::optional_object< CAABox > box = trigger->GetTouchBounds();
            if (!box.valid()) {
              continue;
            }
            const CCollidableAABoxMP1 primitive(*box, CMaterialListMP1(kMT_Trigger));
            const CRayCastResultMP1 other =
                static_cast< const CCollisionPrimitiveMP1& >(primitive).CastRay(
                    start, ray.GetDirection(), ray.GetLength(), skRainFilter, CTransform4f::skIdentity);
            if (other.IsValid() && other.GetTime() < hit.GetTime()) {
              hit = other;
            }
          }
          mVisibility.mVisible.set(i, !mUnderwater);
          mVisibility.mHeights[i] = hit.GetPoint().GetY();
          isListBuilt = true;
        }
        ++done;
      }
      mDirtyCells.set(i, false);
    }
    mPlayerHeight = position.GetY();
    if (i == mPlayerCell && mVisibility.mVisible[i] && mVisibility.mHeights[i] <= position.GetY()) {
      mSplashActive = true;
      mSplashCell = i;
    }
  }
}

void CEnvFxManagerMP1::CreateParticles(NGameAreaMP1::EEnvFxType type) {
  const uchar depth = mTextureDepths[type];
  const int max = type == NGameAreaMP1::kEFX_Snow                ? 114
                  : type == NGameAreaMP1::kEFX_Rain              ? 171
                  : type == NGameAreaMP1::kEFX_UnderwaterFlake ? 127
                                                                 : 0;
  CRandom16 random(mSeed);
  for (int i = mGrids.size() - 1; i >= 0; --i) {
    if (!mVisibility.mVisible[i]) {
      continue;
    }
    CEnvFxManagerGrid& grid = mGrids[i];
    const int count = int(grid.mDensity * float(max));
    if (count > grid.mParticles.size()) {
      if (count > grid.mParticles.capacity()) {
        grid.mParticles.reserve(max);
        grid.mVariants.reserve(max);
      }
      for (int missing = count - grid.mParticles.size(); missing > 0; --missing) {
        const float x = random.RangeF(0.f, float(grid.mExtent.mX));
        const float z = random.RangeF(0.f, float(grid.mExtent.mY));
        const float y = random.RangeF(0.f, 63.f);
        grid.mParticles.push_back(CVector3_Fixed8_8(short(int(x)), CVector3_Fixed8_8::ToFixed(y), short(int(z))));
        grid.mVariants.push_back(GetVariant(random, depth));
      }
    } else {
      grid.mParticles.resize(count);
      grid.mVariants.resize(count);
    }
  }
  mSeed = random.GetSeed();
}

void CEnvFxManagerMP1::UpdateSnow(TForces& forces) {
  CRandom16 random(mSeed);
  for (int i = mGrids.size() - 1; i >= 0; --i) {
    if (!mVisibility.mVisible[i]) {
      continue;
    }
    CEnvFxManagerGrid& grid = mGrids[i];
    int index = int(mFirstSnowForce);
    for (int j = grid.mParticles.size() - 1; j >= 0; --j) {
      const CVector3_Fixed8_8& force = forces[index];
      CVector3_Fixed8_8& particle = grid.mParticles[j];
      particle.mX = short(particle.mX + force.mX);
      const short y = short(particle.mY + force.mY);
      particle.mZ = short(particle.mZ + force.mZ);
      particle.mY = short(y & kWrapMask);
      if (particle.mY != y) {
        grid.mVariants[j] = GetVariant(random, mTextureDepths[NGameAreaMP1::kEFX_Snow]);
      }
      index = (index + 1) & 0xff;
    }
  }
  mSeed = random.GetSeed();
}

void CEnvFxManagerMP1::UpdateRain(const CVector3_Fixed8_8& offset, const CVector3f& worldToGrid, float dt) {
  CRandom16 random(mSeed);
  const int fall =
      offset.mY + int(worldToGrid.GetY() * (mData->mEnvFxRainLooseData.x2c_ * dt) * 256.f);
  for (int i = mGrids.size() - 1; i >= 0; --i) {
    if (!mVisibility.mVisible[i]) {
      continue;
    }
    CEnvFxManagerGrid& grid = mGrids[i];
    for (int j = grid.mParticles.size() - 1; j >= 0; --j) {
      CVector3_Fixed8_8& particle = grid.mParticles[j];
      const short y = short(particle.mY + fall);
      particle.mY = short(y & kWrapMask);
      if (particle.mY != y) {
        grid.mVariants[j] = GetVariant(random, mTextureDepths[NGameAreaMP1::kEFX_Rain]);
      }
    }
  }

  // How much of what is around the player it rains on.
  float factor = 0.f;
  if (mPlayerCell != -1) {
    const int row = mPlayerCell / kGridSize;
    const int column = mPlayerCell % kGridSize;
    const int first = (column < 2 ? 1 : column) - 1;
    const int last = (column > 5 ? 6 : column) + 1;
    const float height = mPlayerHeight + kCellSize;
    float open = 0.f;
    float total = 0.f;
    for (int i = first; i <= last; ++i) {
      const int cell = row * kGridSize + i;
      if (mVisibility.mVisible[cell] && mVisibility.mHeights[cell] <= height) {
        open += 1.f;
      }
      total += 1.f;
      if (cell >= kGridSize) {
        if (mVisibility.mVisible[cell - kGridSize] && mVisibility.mHeights[cell - kGridSize] <= height) {
          open += 1.f;
        }
        total += 1.f;
      }
      if (cell < kGridSize * (kGridSize - 1)) {
        if (mVisibility.mVisible[cell + kGridSize] && mVisibility.mHeights[cell + kGridSize] <= height) {
          open += 1.f;
        }
        total += 1.f;
      }
    }
    if (total > 0.f) {
      factor = open / total;
    }
  }
  const float step = dt + dt;
  if (factor < mRainSoundFactor) {
    mRainSoundFactor = CMath::FastMax(factor, mRainSoundFactor - step);
  } else if (factor > mRainSoundFactor) {
    mRainSoundFactor = CMath::FastMin(factor, step + mRainSoundFactor);
  }
  mSeed = random.GetSeed();
}

void CEnvFxManagerMP1::UpdateUnderwater(const CVector3_Fixed8_8& offset) {
  CRandom16 random(mSeed);
  for (int i = mGrids.size() - 1; i >= 0; --i) {
    CEnvFxManagerGrid& grid = mGrids[i];
    for (int j = grid.mParticles.size() - 1; j >= 0; --j) {
      CVector3_Fixed8_8& particle = grid.mParticles[j];
      const short y = short(particle.mY + offset.mY);
      particle.mY = short(y & kWrapMask);
      if (particle.mY != y) {
        grid.mVariants[j] = GetVariant(random, mTextureDepths[NGameAreaMP1::kEFX_UnderwaterFlake]);
      }
    }
  }
  mSeed = random.GetSeed();
}

void CEnvFxManagerMP1::UpdateRenderData(const CStateManager& mgr) {
  if (mEffectType == NGameAreaMP1::kEFX_None) {
    mNode->SetActive(false);
    return;
  }
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (logic.GetPlayer()->GetMorphballTransitionState() == CPlayerMP1::kMS_Unmorphed) {
    const CPlayerStateMP1::EPlayerVisorMP1 visor = logic.GetPlayerState()->GetCurrentVisor();
    const bool active = visor != CPlayerStateMP1::kPV_Thermal &&
                        !(mEffectType == NGameAreaMP1::kEFX_Snow && visor == CPlayerStateMP1::kPV_XRay);
    mNode->SetActive(active);
    if (!active) {
      return;
    }
  } else {
    mNode->SetActive(true);
  }
  SEnvFxRenderData& data = mNode->RenderData();
  data.mType = mEffectType;
  data.mOpacity = mOpacity;
  data.mColorIntensity = mColorIntensity;
  data.mVisibility = mVisibility;
  data.mModelToWorld = GetModelToWorld();
  NEnvFxManager::copy_grid_cells(data.mGrids, mGrids);
}

bool CEnvFxManagerMP1::IsAnyEffectActive() const { return mEffectType != NGameAreaMP1::kEFX_None; }

bool CEnvFxManagerMP1::IsEffectActive(NGameAreaMP1::EEnvFxType type) const { return mEffectType == type; }

void CEnvFxManagerMP1::SetColorIntensity(float intensity) { mColorIntensity = intensity; }

void CEnvFxManagerMP1::BuildNearList(CNearList& list, CStateManager& mgr) {
  for (TMP1ObjectIterator< TActorMP1List > it(GameLogicMP1(mgr).GetGameObjectSmallList(kGOL_Actor));
       IMP1EntityBaseGOC* const object = it.Next();) {
    CEntityMP1& entity = *object->EntityMP1();
    const CScriptTriggerMP1* trigger;
    if (TCastToPtr< CScriptWaterMP1 >(entity) != nullptr ||
        ((trigger = TCastToPtr< CScriptTriggerMP1 >(entity)) != nullptr &&
         (trigger->GetTriggerFlags() & CScriptTriggerMP1::kTFL_BlockEnvironmentalEffects) != 0)) {
      list.Add(object->GetUniqueId());
    }
  }
}

void CEnvFxManagerMP1::FadeDensity(float density, int milliseconds) {
  mTargetDensity = density;
  mDensitySpeed = float(milliseconds);
}

void CEnvFxManagerMP1::FadeOpacity(float opacity, float time) {
  mTargetOpacity = opacity;
  mOpacitySpeed = time;
}

bool CEnvFxManagerMP1::IsEffectActiveAtPosition(NGameAreaMP1::EEnvFxType type, const CVector3f& pos) const {
  if (mEffectType != type) {
    return false;
  }
  const CVector3f local = GetModelToWorld().GetInverse() * pos;
  const int x = int(local.GetX() * 256.f);
  const int z = int(local.GetZ() * 256.f);
  for (int i = 0; i < mGrids.size(); ++i) {
    if (mGrids[i].Contains(x, z) && mVisibility.mVisible[i] && mVisibility.mHeights[i] <= pos.GetY()) {
      return true;
    }
  }
  return false;
}

int GetPitchForDensity(float density) { return int(density * 8192.f); }
