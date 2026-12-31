#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"

#include "Collision/CIncludeCollisionFilter.hpp"
#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Collision/CRayCastResultMP1.hpp"
#include "Collision/NCollisionBoolean.hpp"
#include "Kyoto/Audio/CAudioEmitterData.hpp"
#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Audio/CAudioSoundEffect.hpp"
#include "Kyoto/CFourCC.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CAABox2i.hpp"
#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/FastSqrt.hpp"
#include "Kyoto/Math/NCollisionRayCast.hpp"
#include "Kyoto/Particles/CCollisionResponseData.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CAudioListenerUpdateMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CDecalContextSceneNodeMPTProxy.hpp"
#include "MetroidPrime/CDecalManagerMP1.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CGameRenderCommandState.hpp"
#include "MetroidPrime/CGameRendererMP1.hpp"
#include "MetroidPrime/CGuiRenderCommandState.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "MetroidPrime/CMapWorldInfoMP1.hpp"
#include "MetroidPrime/CMapWorldMP1.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/CPlayerInstanceStateMPT.hpp"
#include "MetroidPrime/CPlayerState.hpp"
#include "MetroidPrime/CPortalFrustumManagerMP1.hpp"
#include "MetroidPrime/CPostFXManager.hpp"
#include "MetroidPrime/CRedundantHintSetMP1.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CScriptMailboxMP1.hpp"
#include "MetroidPrime/CSinglePathMazeMP1.hpp"
#include "MetroidPrime/CSpaceWarpSceneNodeMPTProxy.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerContainer.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/CStreamedGeometrySceneNodeMPTProxy.hpp"
#include "MetroidPrime/CTouchManager.hpp"
#include "MetroidPrime/CUniqueIdEnumerator.hpp"
#include "MetroidPrime/CUniverseInfoMP1.hpp"
#include "MetroidPrime/CVisorEffectManagerMP1.hpp"
#include "MetroidPrime/CWorldMP1.hpp"
#include "MetroidPrime/Cameras/CBallCameraMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CCameraShakeDataMP1.hpp"
#include "MetroidPrime/Cameras/CFirstPersonCameraMP1.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Cameras/CGameCameraMP1.hpp"
#include "MetroidPrime/Components/CExplosionMP1GOC.hpp"
#include "MetroidPrime/Components/CPlayerMP1GOC.hpp"
#include "MetroidPrime/Enemies/CAiMP1.hpp"
#include "MetroidPrime/Enemies/CDestroyableRockMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/Enemies/CSnakeWeedSwarmMP1.hpp"
#include "MetroidPrime/Enemies/CWallCrawlerSwarmMP1.hpp"
#include "MetroidPrime/GameObjectSmallListsMP1.hpp"
#include "MetroidPrime/HUD/CHUDMemoParmsMP1.hpp"
#include "MetroidPrime/HUD/CHUDVisorEffectData.hpp"
#include "MetroidPrime/HUD/CSamusHudMP1.hpp"
#include "MetroidPrime/IGameObjectSmallList.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NAudioEvaluatorUtils.hpp"
#include "MetroidPrime/NCollisionMP1.hpp"
#include "MetroidPrime/NControlMapper.hpp"
#include "MetroidPrime/NGameAreaMP1.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/Player/CGameStateMP1.hpp"
#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/Player/CRedundantHintManagerMP1.hpp"
#include "MetroidPrime/Player/CWorldStateMP1.hpp"
#include "MetroidPrime/SStateManagerSignals.hpp"
#include "MetroidPrime/ScriptObjects/CScriptDockMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptDoorMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptEffectMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptPlayerActorMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptRoomAcousticsMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptSpawnPointMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptSpecialFunctionMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptTriggerMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaterMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/TMP1ObjectIterator.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakPlayerGunMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakPlayerMP1.hpp"
#include "MetroidPrime/Weapons/CWeaponMP1.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/reserved_vector.hpp"
#include "Reprimed.hpp"

extern const float gkBallDeathTime; // both of CPlayerMP1
extern const float gkFirstPersonDeathTime;

namespace {
const EComponentInterfaceType kMP1EntityBase = EComponentInterfaceType(0x9461a096);
const uint kFirstList = 22; // the lists before MP1's are Remastered's own

const CVector3f skDefaultKnockBackDir(CVector3f::skZeroVector);
const CColor4f skWhite(1.f, 1.f, 1.f, 1.f);
// The name is a guess.
const CObjectId skWorldTransitionArea(CGuid("4998ebe1-4656-423a-8e69-809bcd492382"));
const CMaterialFilterMP1 skBlastMaterials = CMaterialFilterMP1::MakeIncludeExclude(
    CMaterialListMP1(kMT_Solid),
    CMaterialListMP1(kMT_ProjectilePassthrough, kMT_Player, kMT_Occluder, kMT_Character));
const CMaterialFilterMP1 skDefaultDamageFilter =
    CMaterialFilterMP1::MakeIncludeExclude(CMaterialListMP1(kMT_Solid), CMaterialListMP1());
const CMaterialFilterMP1 skKnockBackOnlyDamageFilter = CMaterialFilterMP1::MakeIncludeExclude(
    CMaterialListMP1(kMT_Solid), CMaterialListMP1(kMT_Immovable));
const CIncludeExcludeCollisionFilterMP1 skAnythingFilter(CMaterialFilterMP1::skPassEverything);
const CIncludeExcludeCollisionFilterMP1 skBlastFilter(skBlastMaterials);
} // namespace

namespace NStateManagerLogicDefaults {
const CMaterialFilterMP1& default_damage_filter() { return skDefaultDamageFilter; }

const CMaterialFilterMP1& knockback_only_damage_filter() { return skKnockBackOnlyDamageFilter; }

const CVector3f& default_knockback_dir() { return skDefaultKnockBackDir; }
} // namespace NStateManagerLogicDefaults

namespace {
// How the rooms change what is heard, asked by the sounds' threads through the audio manager. The game has no names
// for this class: all of them are guesses.
class CRoomAcoustics : public IAudioEnvironmentEvaluator {
public:
  enum EOpeningState { kOS_Open, kOS_Closed };

  // A door or the place where two rooms meet: what is heard of the room behind it comes from there.
  struct SOpening {
    inline SOpening(const CObjectId& area, TUniqueId door, const CVector3f& position,
                    EOpeningState state)
    : mArea(area), mDoor(door), mState(state), mPosition(position) {}

    CObjectId mArea;
    TUniqueId mDoor;
    EOpeningState mState;
    CVector3f mPosition;
  };

  inline explicit CRoomAcoustics(const CStateManagerGameLogicMP1& logic)
  : mLogic(&logic)
  , mArea(CObjectId::Invalid())
  , mListener(CVector3f::skZeroVector)
  , mFilter(CCollisionFilterList(0x10000)) {}
  ~CRoomAcoustics() override;

  float GetAreaFactor(const CObjectId& area,
                      const rstl::optional_object< CVector3f >& position) override;
  float GetObstruction(const CVector3f& position) override;
  void UpdateEmitter(CAudioEmitterData& emitter) override;

  void Update();
  inline void SetArea(TAreaId id) {
    const rstl::ncrc_ptr< const CGameArea > area = mLogic->GetStateManager()->AreaManager()->GetArea(id);
    mArea = area ? area->GetAssetId() : CObjectId::Invalid();
    mOpenings.clear();
  }
  void AddOpening(const CObjectId& area, TUniqueId door, const CVector3f& position,
                  EOpeningState state);

private:
  struct SOcclusionVolume {
    inline SOcclusionVolume(const COBBox& box, float amount, bool listenerInside)
    : mBox(box), mAmount(amount), mListenerInside(listenerInside) {}

    COBBox mBox;
    float mAmount;
    bool mListenerInside;
  };
  struct SSegment {
    inline SSegment(const CVector3f& start, const CVector3f& end) : mStart(start), mEnd(end) {}

    CVector3f mStart;
    CVector3f mEnd;
  };

  bool IsPathObstructed(const CVector3f& position) const;

  const CStateManagerGameLogicMP1* mLogic;
  CObjectId mArea; // the listener's
  CVector3f mListener;
  CIncludeCollisionFilter mFilter;
  rstl::growable_reserved_vector< SOpening, 8 > mOpenings;
  rstl::reserved_vector< SOcclusionVolume, 32 > mOcclusionVolumes;
  rstl::reserved_vector< COBBox, 32 > mBlockingVolumes;
  rstl::reserved_vector< COBBox, 32 > mClearVolumes; // cut out of the paths before they are tested
};
CHECK_SIZEOF(CRoomAcoustics, 0x1918);

CRoomAcoustics::~CRoomAcoustics() {}

void CRoomAcoustics::AddOpening(const CObjectId& area, TUniqueId door, const CVector3f& position,
                                EOpeningState state) {
  if (area != CObjectId::Invalid()) {
    if (uint(mOpenings.size() + 1) > uint(mOpenings.capacity())) {
      mOpenings.reserve(ulong(mOpenings.capacity()) + 4);
    }
    mOpenings.emplace_back(area, door, position, state);
  }
}

float CRoomAcoustics::GetAreaFactor(const CObjectId& area,
                                    const rstl::optional_object< CVector3f >& position) {
  float factor = 0.f;
  if (mArea != area && area != CObjectId::Invalid() && mArea != CObjectId::Invalid()) {
    for (const SOpening& opening : mOpenings) {
      if (opening.mArea == area) {
        factor = 1.f;
        if (opening.mState == kOS_Open) {
          factor = 0.f;
          break;
        }
      }
    }
  }
  if (factor == 0.f && position.valid()) {
    for (const SOcclusionVolume& volume : mOcclusionVolumes) {
      if (volume.mListenerInside != volume.mBox.PointInside(*position)) {
        factor = CMath::FastMax(factor, volume.mAmount);
      }
    }
  }
  return factor;
}

float CRoomAcoustics::GetObstruction(const CVector3f& position) {
  return IsPathObstructed(position) ? 1.f : 0.f;
}

void CRoomAcoustics::UpdateEmitter(CAudioEmitterData& emitter) {
  const bool checkArea = emitter.mCheckArea;
  emitter.ClearPortal();
  float factor = 0.f;
  if (checkArea) {
    if (emitter.mArea != CObjectId::Invalid() && mArea != emitter.mArea &&
        mArea != CObjectId::Invalid()) {
      bool found = false;
      for (const SOpening& opening : mOpenings) {
        if (opening.mArea == emitter.mArea) {
          emitter.SetPortal(opening.mPosition);
          found = true;
          if (opening.mState == kOS_Open) {
            factor = 0.f;
            break;
          }
          factor = 1.f;
        }
      }
      if (!found) {
        const rstl::ncrc_ptr< const CAreaGameLogicMP1 > logic =
            mLogic->GetAreaGameLogic(emitter.mArea);
        factor = 1.f;
        if (logic && logic->GetOcclusionState() != NGameAreaMP1::kOS_Occluded) {
          factor = 0.f;
        }
      }
    }
    if (factor == 0.f) {
      for (const SOcclusionVolume& volume : mOcclusionVolumes) {
        if (volume.mListenerInside != volume.mBox.PointInside(emitter.mPosition)) {
          factor = rstl::max_val(factor, volume.mAmount);
        }
      }
    }
  }
  emitter.mAreaFactor = factor;

  if (factor < 1.f && emitter.mCheckObstruction) {
    if (emitter.mObstructionStarted) {
      if (!emitter.StepAreaObstruction()) {
        emitter.StartAreaObstruction(mListener);
      }
      emitter.SetAreaObstructionStatus(CAudioEmitterData::EObstructionType(
          emitter.GetProbeCount() != 0 && IsPathObstructed(emitter.GetAreaObstructionProbe())));
    } else {
      emitter.StartAreaObstruction(mListener);
      if (emitter.GetProbeCount() == 0) {
        emitter.SetAreaObstructionStatus(CAudioEmitterData::kOT_Clear);
      } else {
        const bool obstructed = IsPathObstructed(emitter.mPosition);
        do {
          emitter.SetAreaObstructionStatus(CAudioEmitterData::EObstructionType(obstructed));
        } while (emitter.StepAreaObstruction());
        emitter.StartAreaObstruction(mListener);
      }
    }
    emitter.mObstruction = emitter.GetAreaObstruction();
  } else {
    emitter.mObstruction = 0.f;
    emitter.mObstructionStarted = false;
  }
}

bool CRoomAcoustics::IsPathObstructed(const CVector3f& position) const {
  const float kNear = 0.1f;
  if (close_enough(mListener, position, kNear)) {
    return false;
  }

  rstl::reserved_vector< SSegment, 33 > segments;
  segments.push_back(SSegment(mListener, position));
  for (const COBBox& box : mClearVolumes) {
    for (SSegment* segment = segments.data(); segment != segments.data() + segments.size();) {
      const CFixedLengthRay ray(segment->mStart, segment->mEnd);
      float enter;
      const NCollisionRayCast::ERayResult entered = NCollisionRayCast::OBBox(ray, box, enter);
      if (entered == NCollisionRayCast::kRR_Miss) {
        ++segment;
        continue;
      }
      const CFixedLengthRay back(ray.GetEnd(), -ray.GetDirection(), ray.GetLength());
      float leave;
      NCollisionRayCast::ERayResult left = NCollisionRayCast::OBBox(back, box, leave);
      if (left == NCollisionRayCast::kRR_Miss) {
        ++segment;
        continue;
      }
      if (leave < kNear && left == NCollisionRayCast::kRR_Hit) {
        left = NCollisionRayCast::kRR_Inside;
      }
      if (entered == NCollisionRayCast::kRR_Inside || (entered == NCollisionRayCast::kRR_Hit && enter < kNear)) {
        if (left == NCollisionRayCast::kRR_Inside) {
          segment = segments.erase(segment, segment + 1);
        } else {
          segment->mStart = back.GetStart() + leave * back.GetDirection();
          ++segment;
        }
      } else {
        if (left == NCollisionRayCast::kRR_Hit) {
          segments.push_back(
              SSegment(back.GetStart() + leave * back.GetDirection(), back.GetStart()));
        }
        segment->mEnd = ray.GetStart() + enter * ray.GetDirection();
        ++segment;
      }
    }
    if (segments.empty()) {
      break;
    }
  }

  for (const COBBox& box : mBlockingVolumes) {
    for (const SSegment& segment : segments) {
      if (NCollisionRayCast::OBBox(CFixedLengthRay(segment.mStart, segment.mEnd), box) !=
          NCollisionRayCast::kRR_Miss) {
        return true;
      }
    }
  }
  const CPhysicsWorld& world = *mLogic->GetStateManager()->PhysicsWorld();
  for (const SSegment& segment : segments) {
    if (NAudioEvaluatorUtils::IsSoundPathObstructed(world, segment.mStart, segment.mEnd, mFilter)) {
      return true;
    }
  }
  return false;
}

inline void CRoomAcoustics::Update() {
  mListener = CAudioManager::GetListenerTransform().GetTranslation();
  for (SOpening& opening : mOpenings) {
    if (const CScriptDoorMP1* const door =
            TCastToConstPtr< CScriptDoorMP1 >(mLogic->GetObjectById(opening.mDoor))) {
      opening.mState = door->IsOpen() ? kOS_Open : kOS_Closed;
    } else if (const rstl::ncrc_ptr< const CAreaGameLogicMP1 > logic =
                   mLogic->GetAreaGameLogic(opening.mArea)) {
      opening.mState =
          logic->GetOcclusionState() != NGameAreaMP1::kOS_Visible ? kOS_Closed : kOS_Open;
    }
  }
  mOcclusionVolumes.clear();
  for (const CAudioManager::SOcclusionVolume& volume : CAudioManager::mOcclusionVolumes) {
    mOcclusionVolumes.push_back(SOcclusionVolume(volume.mBox, volume.mAmount,
                                                 volume.mBox.PointInside(mListener)));
  }
  mBlockingVolumes.clear();
  mClearVolumes.clear();
  for (const CAudioManager::SObstructionVolume& volume : CAudioManager::mObstructionVolumes) {
    (volume.mType == CAudioManager::kOVT_Blocks ? mBlockingVolumes : mClearVolumes)
        .push_back(volume.mBox);
  }
}
} // namespace

CStateManagerGameLogicMP1::CStateManagerGameLogicMP1()
: mStateManager(nullptr)
, mRenderFrameCount(0)
, mPlayer(nullptr)
, mContainer(new CStateManagerContainer())
, mCameraManager(&mContainer->mCameraManager)
, mSortedListManager(&mContainer->mSortedListManager)
, mWeaponMgr(&mContainer->mWeaponMgr)
, mFluidPlaneManager(&mContainer->mFluidPlaneManager)
, mEnvFxManager(&mContainer->mEnvFxManager)
, mActorModelParticles(&mContainer->mActorModelParticles)
, mXRayHintManager(&mContainer->mXRayHintManager)
, mVisorEffectManager(NEW CVisorEffectManagerMP1())
, mPortalFrustumManager(NEW CPortalFrustumManagerMP1())
, mRenderer(NEW CGameRendererMP1())
, mRenderCommandStates(NEW CGameRenderCommandStateCache())
, mGuiRenderCommandStates(NEW CGuiRenderCommandStateCache())
, mGameState(kGS_Running)
, mInitPhase(kIP_LoadWorld)
, mFinalInput(CFinalInput::NoInput(0, PORT_TIME_STEP, nullptr))
, x4e0_(false)
, mCameraFilterPasses()
, mCameraBlurPasses()
, mHintIdx(-1)
, mHintPeriods(0)
, mBillboardExtent{0, 0}
, mBillboardOffset{0, 0}
, mPauseHudMessage(0)
, xb24_(false)
, xb28_(CObjectId::Invalid())
, mEscapeTimer(0.f)
, mEscapeTotalTime(0.f)
, mCurTimeMod900(0.f)
, mBossId(kInvalidUniqueId)
, mTotalBossEnergy(0.f)
, mBossType(kBT_None)
, xb50_(true)
, xb54_(0.f)
, mXRayTime(0.f)
, mThermalColdScale1(0.f)
, mThermalColdScale2(0.f)
, mThermalTime(0.f)
, xb68_(1.f)
, xb6c_(1.f)
, mThermalFlag(2)
, mSkipCineSpecialFunc(kInvalidUniqueId)
, mPlayerActorHead(kInvalidUniqueId)
, mLastTrigger(kInvalidUniqueId)
, xbdc_(kInvalidUniqueId)
, mHudMessageTime(0.f)
, xbe4_(0)
, mHudMessageFrames(-1)
, xbec_(0)
, xbf0_(0.f)
, xbf4_(CObjectId::Invalid())
, mDesiredPauseScreen(kPS_InGame)
, xc08_(1.f)
, mObjectDrawToken(1)
, xc10_0_(false)
, xc10_1_(false)
, xc10_2_(false)
, xc10_3_(false)
, mAiStopped(false)
, xc10_5_(false)
, mHudVisorEffect(NEW CHUDVisorEffectData()) {
  mRenderer->SetDrawableCallback(RendererDrawCallback, this);
}

void CStateManagerGameLogicMP1::RendererDrawCallback(const void* drawable, const void* context,
                                                     int type) {
  const CActorMP1& actor = *static_cast< const CActorMP1* >(drawable);
  const CStateManagerGameLogicMP1& logic = *static_cast< const CStateManagerGameLogicMP1* >(context);
  if (type == 0 || type == 1) {
    if (actor.GetDrawnToken() != logic.mObjectDrawToken) {
      if (actor.GetDrawParent() != kInvalidUniqueId) {
        logic.RecursiveDrawTree(actor.GetDrawParent());
      }
      actor.Render(*logic.mStateManager);
      actor.SetAddedToken(0);
      actor.SetDrawnToken(logic.mObjectDrawToken);
    }
  }
}

CStateManagerGameLogicMP1::~CStateManagerGameLogicMP1() {
  mEnvFxManager->Destroy();
  mWorld->SetQuitReason(*mStateManager);
}

void CStateManagerGameLogicMP1::Initialize(CStateManager& mgr) {
  if (mInitPhase == kIP_LoadWorld) {
    mStateManager = &mgr;
    mActorModelParticles->Initialize(mgr);
    mObjectCreatedConnection = mgr.Signals().mObjectCreated.Connect(
        TFunctorR< void, CStateManager&, CEntityGOC& >(this,
                                                       &CStateManagerGameLogicMP1::GameObjectCreated));
    mObjectDeletedConnection = mgr.Signals().mObjectDeleted.Connect(
        TFunctorR< void, CStateManager&, CEntityGOC& >(this,
                                                       &CStateManagerGameLogicMP1::GameObjectDeleted));
    mRenderer->Initialize();

    const rstl::ncrc_ptr< CSceneProxy > scene = mgr.SceneManager()->GetMasterScene();
    mStreamedGeometry.reset(CStreamedGeometrySceneNodeMPTProxy::Build(
        scene, "CStateManagerGameLogicMP1_StreamedGeoProxy", CTransform4f::skIdentity, true,
        CStreamedGeometrySceneNodeMPTProxy::ESortType(4)));
    mGuiStreamedGeometry.reset(CStreamedGeometrySceneNodeMPTProxy::Build(
        scene, "CStateManagerGameLogicMP1_StreamedGeoGUIProxy", CTransform4f::skIdentity, true,
        CStreamedGeometrySceneNodeMPTProxy::ESortType(5)));
    mSpaceWarp.reset(CSpaceWarpSceneNodeMPTProxy::Build(
        scene, "CStateManagerGameLogicMP1_SpaceWarpProxy", true));
    mDecalManager = NSceneNodeProxy::make_scene_node_proxy_ptr(CDecalContextSceneNodeMPTProxy::Build(
        scene, true, 0, CDecalContextSceneNodeCreateData("DecalManager", false)));
    CDecalManagerMP1::Initialize();
    gpGameState->InitializeWithUniverseInfo(mgr.GetGameState());
    CAudioListenerUpdateMP1* const listener = NEW CAudioListenerUpdateMP1();
    mgr.DisplayManager()->CameraManager()->SetAudioListenerUpdate(
        rstl::single_ptr< IAudioListenerUpdate >(listener));
    mXRayHintManager->Initialize(mgr);
  }

  const CWorldStateMP1& world = gpGameState->GetCurrentWorldState();
  InitializeState(mgr, world.GetWorldAssetId(), world.GetCurrentArea(), gkInvalidAssetId);
}

void CStateManagerGameLogicMP1::GameObjectCreated(CStateManager&, CEntityGOC& entity) {
  const CStateManagerObject& objects = mStateManager->GetObjectManager();
  const IMP1EntityBaseGOC* const goc = TCastToPtr< IMP1EntityBaseGOC >(
      objects.GetComponentById(entity.GetFirstComponentByInterfaceType(objects, kMP1EntityBase)));
  if (goc != nullptr && !goc->GetEntityMP1()->IsInGraveyard()) {
    CEntityMP1& object = *const_cast< CEntityMP1* >(goc->GetEntityMP1());
    rstl::ncrc_ptr< CAreaGameLogicMP1 >(object.Area()->GameLogicMP1())
        ->OnObjectCreated(*mStateManager, object);
  }
}

void CStateManagerGameLogicMP1::GameObjectDeleted(CStateManager&, CEntityGOC& entity) {
  IMP1EntityBaseGOC* const goc = TCastToPtr< IMP1EntityBaseGOC >(
      mStateManager->ObjectManager().ComponentByIdEvenIfInLimbo(
          entity.GetFirstComponentByInterfaceType(mStateManager->GetObjectManager(),
                                                  kMP1EntityBase)));
  if (goc != nullptr) {
    CEntityMP1* const object = goc->EntityMP1();
    if (!object->IsInGraveyard()) {
      object->SetIsInGraveyard(true);
      if (CActorMP1* const actor = TCastToPtr< CActorMP1 >(*object)) {
        mSortedListManager->Remove(actor);
        actor->SetUseInSortedLists(false);
      }
    }
    rstl::ncrc_ptr< CAreaGameLogicMP1 >(object->Area()->GameLogicMP1())->OnObjectDeleted(*object);
  }
}

void CStateManagerGameLogicMP1::InitializeState(CStateManager& mgr, CObjectId world, CObjectId area,
                                                CObjectId x) {
  const bool allowed = mgr.GetScriptMsgsAllowed();
  SetRandomAvailable(true);
  if (mInitPhase == kIP_LoadWorld) {
    CreateStandardGameObjects(mgr);
    mWorld.reset(NEW CWorldMP1(*gpResourceStore, world));
    mInitPhase = kIP_LoadFirstArea;
  }
  if (mInitPhase == kIP_LoadFirstArea) {
    if (!mWorld->CheckWorldComplete(mgr, area, x)) {
      return;
    }
    mInitPhase = kIP_Done;
  }
  MarkAreaVisited(mgr.AreaManager()->GetCurrentAreaAssetId());
  SetRandomAvailable(allowed);
}

inline void CStateManagerUpdateAccess::BeginFrame(float dt) { mStateManager->BeginFrame(dt); }
inline void CStateManagerUpdateAccess::DoPreThinkLogic(float dt) {
  mStateManager->DoPreThinkLogic(dt);
}
inline void CStateManagerUpdateAccess::DoThinkLogic(float dt) { mStateManager->DoThinkLogic(dt); }
inline void CStateManagerUpdateAccess::DoTouchLogic() { mStateManager->DoTouchLogic(); }
inline void CStateManagerUpdateAccess::UpdatePhysicsState(float dt) {
  mStateManager->UpdatePhysicsState(dt);
}
inline void CStateManagerUpdateAccess::UpdateDisplayManager(float dt) {
  mStateManager->UpdateDisplayManager(dt);
}
inline void CStateManagerUpdateAccess::PostCameraMove(float dt) {
  mStateManager->PostCameraMove(dt);
}
inline void CStateManagerUpdateAccess::UpdateRumbleManagers(float dt) {
  mStateManager->UpdateRumbleManagers(dt);
}
inline void CStateManagerUpdateAccess::UpdateEffects(float dt) { mStateManager->UpdateEffects(dt); }
inline void CStateManagerUpdateAccess::EndFrame(float dt) { mStateManager->EndFrame(dt); }

void CStateManagerGameLogicMP1::GameMainLoop(CStateManager& mgr, CStateManagerUpdateAccess& access,
                                             float dt) {
  access.BeginFrame(dt);
  mCurTimeMod900 += dt;
  if (mCurTimeMod900 > 900.f) {
    mCurTimeMod900 -= 900.f;
  }
  mPauseHudMessage = 0;
  mThermalColdScale2 = 0.f;
  const float deathTime = mPlayer->GetDeathTime();
  if (mGameState == kGS_Running) {
    if (TCastToPtr< CCinematicCameraMP1 >(mCameraManager->GetCurrentCinematicCamera(
            *mStateManager)) == nullptr) {
      UpdateRedundantHintSystem(mgr, dt);
    }
    for (int i = 0; i < kCFS_Max; ++i) {
      mCameraFilterPasses[i].Update(dt);
      mCameraBlurPasses[i].Update(dt);
    }
  }
  if (mGameState != kGS_Paused) {
    DoPreThinkLogic(mgr, dt);
    mFluidPlaneManager->Update(dt);
  }
  if (mGameState == kGS_Running) {
    if (deathTime > 0.f) {
      UpdateSortedLists(mgr);
      ProcessPlayerInput(mgr);
      UpdateSortedLists(mgr);
    } else {
      CDecalManagerMP1::Update(dt, mgr);
      UpdateSortedLists(mgr);
      ProcessPlayerInput(mgr);
      access.UpdatePhysicsState(dt);
      UpdateSortedLists(mgr);
      DoTouchLogic(mgr, access);
    }
  } else {
    ProcessPlayerInput(mgr);
  }
  if (!(deathTime > 0.f) && mGameState == kGS_Running) {
    mActorModelParticles->Update(dt, mgr);
  }
  if (mGameState == kGS_Running || mGameState == kGS_SoftPaused) {
    DoThinkLogic(mgr, access, dt);
  }
  UpdateXRay(dt);
  UpdateThermal(mgr, dt);
  mVisorEffectManager->Update(dt, mgr);
  if (mCameraManager != nullptr) {
    mCameraManager->Update(dt, mgr);
  }

  while (xbdc_ != kInvalidUniqueId) {
    if (CEntityMP1* const entity = ObjectById(xbdc_)) {
      entity->Think(dt, *mStateManager);
    } else {
      xbdc_ = kInvalidUniqueId;
      break;
    }
  }

  if (mGameState != kGS_Paused) {
    DoPostThinkLogic(mgr, dt);
  }
  UpdateXRayHints(mgr, dt);
  DoUpdateDisplayManager(mgr, access, dt);
  DoPostCameraMove(mgr, access, dt);

  if (xbe4_ == mHudMessageFrames) {
    EnterMessageScreen(xbec_, xbf0_, false, xbf4_);
    mHudMessageFrames = xbe4_ - 1;
    xbec_ = 0;
  }
  if (!(deathTime > 0.f) && mGameState == kGS_Running && !mCameraManager->IsInCinematicCamera()) {
    UpdateEscapeSequenceTimer(mgr, dt);
  }
  for (const rstl::ncrc_ptr< CGameArea >& area : mgr.AreaManager()->GetLoadedAreas()) {
    const rstl::ncrc_ptr< IAreaGameLogic > logic = area->GameLogic();
    logic->AliveUpdate(dt);
  }
  access.UpdateRumbleManagers(dt);
  if (!(deathTime > 0.f)) {
    UpdateEnvFx(mgr, dt);
  }
  access.UpdateEffects(dt);
  UpdateScreenFxRandom(mgr, dt);
  mStreamedGeometry->AddTime(dt);
  static_cast< CRoomAcoustics* >(mRoomAcoustics.get())->Update();

  xc10_0_ = true;
  if (xc10_2_ && mDesiredPauseScreen == kPS_InGame) {
    CRedundantHintManagerMP1& hints = gpGameState->RedundantHintManager();
    const CRedundantHintManagerMP1::SHintState* const hint = hints.GetHighestPriorityActiveHint();
    if (hint != nullptr && hint->IsOnLastStringIndex()) {
      hints.TriggeredHighestPriorityActiveHint();
    }
    xc10_2_ = false;
  }

  const CObjectId area = mgr.AreaManager()->GetCurrentAreaAssetId();
  gpGameState->CurrentWorldState().SetCurrentArea(area);
  if (NGameInstanceState::IPlayerInstanceState* const state =
          mStateManager->GameInstanceState()->PlayerInstanceStateInterface(*mStateManager)) {
    static_cast< CPlayerInstanceStateMPT* >(state)->SetCurrentArea(area);
  }
  mWorld->TravelToArea(mgr.AreaManager()->GetCurrentAreaId(), mgr, CWorldMP1::EAreaTravelType(0));
  mPortalFrustumManager->UpdateAreaPortals(mgr, CPortalFrustumManagerMP1::kPT_One);
  access.EndFrame(dt);
}

void CStateManagerGameLogicMP1::DoDebugDumps() {}

void CStateManagerGameLogicMP1::UpdateGameState() {}

void CStateManagerGameLogicMP1::UpdateRedundantHintSystem(CStateManager& mgr, float dt) {
  CRedundantHintManagerMP1& hints = gpGameState->RedundantHintManager();
  hints.Update(dt, mgr);

  int hintIdx = -1;
  int periods = -1;
  if (const CRedundantHintManagerMP1::SHintState* const state =
          hints.GetHighestPriorityActiveHint()) {
    const CRedundantHintMP1& hint =
        gpUniverseInfo->GetRedundantHintSet()
            .GetHints()[hints.GetHighestPriorityActiveHintIndex()];
    for (int i = 0; i < hint.GetBeacons().size(); ++i) {
      const CRedundantHintBeaconMP1& beacon = hint.GetBeacons()[i];
      const CObjectId area = beacon.GetAreaAssetId();
      const rstl::ncrc_ptr< CMapWorldInfoMP1 > info =
          gpGameState->StateForWorld(beacon.GetWorldAssetId()).MapWorldInfo();
      info->SetAreaMapped(area, true);
    }
    if (state->mTime < hint.GetTextTime()) {
      hintIdx = hints.GetHighestPriorityActiveHintIndex();
      periods = int(state->mTime / CRedundantHintManagerMP1::kSecondsPerHintString);
    }
  }

  if (hintIdx != mHintIdx || periods != mHintPeriods) {
    if (hintIdx == -1) {
      CSamusHudMP1::DisplayHudMemo(rstl::u16string(u""), "",
                                   CHUDMemoParmsMP1(0.f, true, true, true));
    } else {
      CSamusHudMP1::DisplayHudMemo(
          gpUniverseInfo->GetRedundantHintSet().GetHints()[hintIdx].GetStringId(), periods,
          CHUDMemoParmsMP1(0.f, true, false, true, false));
    }
    mHintIdx = hintIdx;
    mHintPeriods = periods;
  }
}

void CStateManagerGameLogicMP1::DoPreThinkLogic(CStateManager& mgr, float dt) {
  if (IsPlayerAlive(mgr)) {
    if (mGameState == kGS_SoftPaused) {
      for (TMP1ObjectIterator< TEntityMP1List > it(GameObjectSmallList(kGOL_All));
           IMP1EntityBaseGOC* const object = it.Next();) {
        CEntityMP1* const entity = object->EntityMP1();
        if (!entity->IsInGraveyard()) {
          if (CScriptEffectMP1* const effect = TCastToPtr< CScriptEffectMP1 >(*entity)) {
            effect->PreThink(dt, mgr);
          }
        }
      }
    } else {
      for (TMP1ObjectIterator< TActorMP1List > it(GameObjectSmallList(kGOL_Actor));
           IMP1EntityBaseGOC* const object = it.Next();) {
        if (!object->mIsCamera) {
          CActorMP1* const actor = static_cast< CActorMP1* >(object->EntityMP1());
          if (!actor->IsInGraveyard()) {
            actor->PreThink(dt, mgr);
          }
        }
      }
    }
  } else {
    mPlayer->DeadPreThink(dt, mgr);
  }
}

void CStateManagerGameLogicMP1::UpdateSortedLists(CStateManager& mgr) {
  if (mWorld.get() != nullptr) {
    for (TMP1ObjectIterator< TActorMP1List > it(GameObjectSmallList(kGOL_Actor));
         IMP1EntityBaseGOC* const object = it.Next();) {
      CActorMP1* const actor = static_cast< CActorMP1* >(object->EntityMP1());
      if (object->mInSortedLists) {
        UpdateActorInSortedLists(*actor);
      }
    }
  }
  mgr.TouchManager()->UpdateSortedLists(mgr);
}

void CStateManagerGameLogicMP1::ProcessPlayerInput(CStateManager& mgr) {
  if (mPlayer != nullptr) {
    mPlayer->ProcessInput(mFinalInput, mgr);
  }
}

void CStateManagerGameLogicMP1::DoTouchLogic(CStateManager& mgr, CStateManagerUpdateAccess& access) {
  uint done[2048] = {}; // a bit for each object
  for (TMP1ObjectIterator< TActorMP1List > it(GameObjectSmallList(kGOL_Actor));
       IMP1EntityBaseGOC* const object = it.Next();) {
    CActorMP1* const actor = static_cast< CActorMP1* >(object->EntityMP1());
    if (!object->mCanTouch || actor->IsInGraveyard()) {
      continue;
    }
    const rstl::optional_object< CAABox > box = actor->GetTouchBounds();
    if (!box.valid()) {
      continue;
    }

    TEntityList nearList;
    CMaterialFilterMP1 filter = CMaterialFilterMP1::skPassEverything;
    if (actor->GetMaterialList().HasMaterial(kMT_Trigger) &&
        TCastToPtr< CMetroidMP1 >(*actor) == nullptr) {
      filter = CMaterialFilterMP1::MakeExclude(CMaterialListMP1(kMT_Trigger));
    }
    BuildNearList(nearList, *box, filter, actor);
    for (const TUniqueId id : nearList) {
      CActorMP1* const other = static_cast< CActorMP1* >(ObjectById(id));
      if (other == nullptr) {
        continue;
      }
      const rstl::optional_object< CAABox > otherBox = other->GetTouchBounds();
      if (!other->GetActive() || !otherBox.valid()) {
        continue;
      }
      const uint otherIndex = other->GetUniqueId().Value();
      if ((done[otherIndex >> 5] >> (otherIndex & 31) & 1) == 0) {
        if (box->DoBoundsOverlap(*otherBox)) {
          actor->Touch(*other, mgr);
          other->Touch(*actor, mgr);
        }
        const uint index = actor->GetUniqueId().Value();
        done[index >> 5] |= 1 << (index & 31);
      }
    }
  }
  access.DoTouchLogic();
}

void CStateManagerGameLogicMP1::DoThinkLogic(CStateManager& mgr, CStateManagerUpdateAccess& access,
                                             float dt) {
  if (IsPlayerAlive(mgr)) {
    access.DoPreThinkLogic(dt);
    if (mGameState == kGS_SoftPaused) {
      for (TMP1ObjectIterator< TEntityMP1List > it(GameObjectSmallList(kGOL_All));
           IMP1EntityBaseGOC* const object = it.Next();) {
        CEntityMP1* const entity = object->EntityMP1();
        if (!entity->IsInGraveyard()) {
          if (CScriptEffectMP1* const effect = TCastToPtr< CScriptEffectMP1 >(*entity)) {
            effect->Think(dt, mgr);
          }
        }
      }
    } else {
      for (TMP1ObjectIterator< TEntityMP1List > it(GameObjectSmallList(kGOL_All));
           IMP1EntityBaseGOC* const object = it.Next();) {
        if (object->mIsCamera) {
          continue;
        }
        if (object->mIsAi && !ShouldUpdateAi(mgr, *object)) {
          CPhysicsActorMP1* const actor =
              TCastToPtr< CPhysicsActorMP1 >(*object->EntityMP1());
          if (actor != nullptr && actor->GetActive() && actor->GetMass(mgr) != 0.f) {
            DeliverScriptMsg(actor->GetUniqueId(), kInvalidUniqueId, kSM_SuspendedMove);
          }
        } else {
          CEntityMP1* const entity = object->EntityMP1();
          if (!entity->IsInGraveyard()) {
            entity->Think(dt, mgr);
          }
        }
      }
      access.DoThinkLogic(dt);
    }
  } else {
    mPlayer->DeadThink(dt, mgr);
  }
}

void CStateManagerGameLogicMP1::UpdateXRay(float dt) {
  if (gpGameState->PlayerState()->GetActiveVisor(*mStateManager) == CPlayerStateMP1::kPV_XRay) {
    mXRayTime += dt;
  } else {
    mXRayTime = 0.f;
  }
}

void CStateManagerGameLogicMP1::UpdateThermal(CStateManager& mgr, float dt) {
  mThermalColdScale1 = 0.f;
  mThermalTime += dt;
  if (gpGameState->PlayerState()->GetActiveVisor(*mStateManager) != CPlayerStateMP1::kPV_Thermal) {
    mThermalTime = 0.f;
    return;
  }
  const TAreaId current = mStateManager->AreaManager()->GetCurrentAreaId();
  if (current == kInvalidAreaUniqueId) {
    return;
  }

  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const rstl::ncrc_ptr< const CAreaGameLogicMP1 > area = logic.GetAreaGameLogic(current);
  const CVector3f playerPos = mPlayer->GetTranslation();
  float closest = 3.4028235e+38f;
  const CGameArea* closestArea = nullptr;
  for (TMP1ObjectIterator< TDockMP1List > it(logic.GetGameObjectSmallList(kGOL_Dock));
       IMP1EntityBaseGOC* const object = it.Next();) {
    const CScriptDockMP1* const dock = TCastToConstPtr< CScriptDockMP1 >(*object->GetEntityMP1());
    if (dock == nullptr || dock->GetArea() != current) {
      continue;
    }
    const CVector3f center = (dock->GetDockPlanePoints()[0] + dock->GetDockPlanePoints()[1] +
                              dock->GetDockPlanePoints()[2] + dock->GetDockPlanePoints()[3]) *
                             0.25f;
    const CVector3f delta(playerPos.GetX() - center.GetX(), 0.f, playerPos.GetZ() - center.GetZ());
    const float distance = delta.MagSquared();
    if (distance < closest) {
      const TAreaId connected = dock->GetCurrentConnectedAreaId(mgr);
      if (connected != kInvalidAreaUniqueId) {
        const rstl::ncrc_ptr< const CGameArea > other = mgr.AreaManager()->GetArea(connected);
        if (other && other->IsFullyLoaded()) {
          const rstl::ncrc_ptr< CAreaGameLogicMP1 > otherLogic = AreaGameLogic(connected);
          if (otherLogic->GetOcclusionState() == NGameAreaMP1::kOS_Visible) {
            closest = distance;
            closestArea = other.get();
          }
        }
      }
    }
  }

  float heat = area->GetThermalCurrent();
  if (closestArea != nullptr) {
    const float distance = FastSqrtF(closest) - 2.f;
    if (distance < 8.f) {
      const float ours = distance > 0.f ? 0.5f + 0.5f * (distance * 0.125f) : 0.5f;
      const rstl::ncrc_ptr< CAreaGameLogicMP1 > other = closestArea->GameLogicMP1();
      heat = ours * heat + (1.f - ours) * other->GetThermalCurrent();
    }
  }
  mThermalColdScale1 = heat;
}

CEntityMP1* CStateManagerGameLogicMP1::ObjectById(TUniqueId id) {
  return const_cast< CEntityMP1* >(GetObjectById(id));
}

void CStateManagerGameLogicMP1::DoPostThinkLogic(CStateManager& mgr, float dt) {
  mPostThink.Send(dt, mgr);
  if (mCameraManager != nullptr) {
    mCameraManager->UpdateCinematicSignals(mgr);
  }
  mPlayer->DoPostCameraStuff(dt, mgr);
}

void CStateManagerGameLogicMP1::UpdateXRayHints(CStateManager& mgr, float dt) {
  if (mXRayHintManager != nullptr) {
    mXRayHintManager->Update(mgr, dt);
  }
}

void CStateManagerGameLogicMP1::DoUpdateDisplayManager(CStateManager& mgr,
                                                       CStateManagerUpdateAccess& access,
                                                       float dt) {
  const rstl::ncrc_ptr< const CGameArea > area = mgr.AreaManager()->GetCurrentArea();
  if (area) {
    if (const rstl::ncrc_ptr< const CAreaGameLogicMP1 > logic = area->GameLogicMP1()) {
      const float bias = logic->GetWorldLightExposureBias(gpTweakPlayerGun->Get_x424());
      mgr.SceneManager()->PostFXManager()->SetExposureBias(bias);
    }
  }
  access.UpdateDisplayManager(dt);
}

void CStateManagerGameLogicMP1::DoPostCameraMove(CStateManager& mgr,
                                                 CStateManagerUpdateAccess& access, float dt) {
  for (TMP1ObjectIterator< TTriggerMP1List > it(GameObjectSmallList(kGOL_Trigger));
       IMP1EntityBaseGOC* const object = it.Next();) {
    if (CScriptTriggerMP1* const trigger =
            TCastToPtr< CScriptTriggerMP1 >(*object->EntityMP1())) {
      trigger->TestCameraPosition(mgr);
    }
  }
  access.PostCameraMove(dt);
}

void CStateManagerGameLogicMP1::EnterMessageScreen(uint message, float time, bool x,
                                                   const CObjectId& id) {
  mHudMessageTime = time;
  mPauseHudMessage = message;
  xb24_ = x;
  xb28_ = id;
  if (mDesiredPauseScreen == kPS_InGame) {
    mDesiredPauseScreen = kPS_MessageScreen;
  }
}

void CStateManagerGameLogicMP1::UpdateEscapeSequenceTimer(CStateManager& mgr, float dt) {
  static float sNextShake; // zero at first; both names are guesses
  const float kLeast = 1.1920929e-7f;
  if (mEscapeTimer > 0.f) {
    const float totalTime = mEscapeTotalTime;
    mEscapeTimer = rstl::max_val(mEscapeTimer - dt, kLeast);
    if (mEscapeTimer <= kLeast) {
      gpGameState->PlayerState()->Kill(mgr);
    }
    sNextShake -= dt;
    if (sNextShake < 0.f) {
      const float progress = 1.f - mEscapeTimer / totalTime;
      const float factor = progress * progress;
      CRandom16& random = mgr.AreaManager()->CurrentArea()->Random();
      const float magnitude = (factor * 0.2f + 0.f) * random.RangeF(0.5f, 1.f);
      mCameraManager->AddCameraShaker(mgr, CCameraShakeDataMP1::HardVertShake(1.f, magnitude), true,
                                      true);
      sNextShake = factor * -12.f + 15.f;
    }
  }
}

void CStateManagerGameLogicMP1::UpdateEnvFx(CStateManager& mgr, float dt) {
  if (mEnvFxManager != nullptr) {
    mEnvFxManager->Update(mgr, dt);
  }
}

void CStateManagerGameLogicMP1::UpdateScreenFxRandom(CStateManager& mgr, float) {
  if (IsRandomAvailable()) {
    if (CGameArea* const area = mgr.AreaManager()->CurrentArea().get()) {
      mStreamedGeometry->SetNormalizedRandom(area->Random().Float());
    }
  }
}

void CStateManagerGameLogicMP1::UpdateStreamAudio(float) {}

void CStateManagerGameLogicMP1::ProcessInput(CStateManager& mgr, const CFinalInput& input) {
  if (input.GetControllerIndex() == 0) {
    CCommandFrame& commands = mgr.CommandFrame();
    const CGameCameraMP1* const camera = mCameraManager->GetCurrentCinematicCamera(mgr);
    const bool cameraDisables = camera != nullptr && camera->GetDisableInput();
    if (cameraDisables || mPlayer->GetDisableInput()) {
      if (!x4e0_) {
        x4e0_ = true;
        for (int i = 2; i != 0x44; ++i) {
          commands.DisableCommandStartNextFrame(
              NControlCommands::GetDataEnumValueForCommand(NControlCommands::ECommand(i)));
        }
      }
    } else {
      if (x4e0_) {
        x4e0_ = false;
        for (int i = 2; i != 0x44; ++i) {
          commands.DisableCommandStopNextFrame(
              NControlCommands::GetDataEnumValueForCommand(NControlCommands::ECommand(i)));
        }
      }
      mFinalInput = input;
    }
  }
  mCameraManager->Input(mFinalInput, mgr);
}

namespace {
// Those farther along the view come first, but the one the camera is in is the last.
struct SAreaSorter {
  inline SAreaSorter(const CVector3f& forward, TAreaId visArea)
  : mForward(forward), mVisArea(visArea) {}

  inline bool operator()(const rstl::ncrc_ptr< CGameArea >& a,
                         const rstl::ncrc_ptr< CGameArea >& b) const {
    if (a->GetId() == b->GetId()) {
      return false;
    }
    if (a->GetId() == mVisArea) {
      return false;
    }
    if (b->GetId() == mVisArea) {
      return true;
    }
    const float distA =
        CVector3f::Dot(mForward, a->GetStaticCollisionBounds().GetCenterPoint());
    const float distB =
        CVector3f::Dot(mForward, b->GetStaticCollisionBounds().GetCenterPoint());
    return distA > distB;
  }

  CVector3f mForward;
  TAreaId mVisArea;
};
} // namespace

void CStateManagerGameLogicMP1::UpdateRenderState(CStateManager& mgr) {
  mRenderedAreas.clear();
  if (mWorld.get() != nullptr) {
    for (const rstl::ncrc_ptr< CGameArea >& area : mgr.AreaManager()->GetLoadedAreas()) {
      const rstl::ncrc_ptr< CAreaGameLogicMP1 > logic = area->GameLogicMP1();
      if (logic->GetShouldRender()) {
        mRenderedAreas.push_back(area);
      }
    }
  }
  const CGameCamera* const camera =
      mgr.DisplayManager()->GetCameraManager()->GetCurrentCamera(mgr);
  rstl::sort(mRenderedAreas.begin(), mRenderedAreas.end(),
             SAreaSorter(camera->GetTransform().GetColumn(2), GetVisAreaId(mgr)));
  PreRender(mgr);
  DrawWorld(mgr);
  IncrementRenderFrameCount();
}

bool CStateManagerGameLogicMP1::WorldExists() const { return mWorld.get() != nullptr; }

TAreaId CStateManagerGameLogicMP1::GetVisAreaId(CStateManager& mgr) const {
  if (mWorld.get() == nullptr) {
    return kInvalidAreaUniqueId;
  }
  const CGameCameraMP1* const camera = &mCameraManager->GetCurrentCamera(mgr);
  const CBallCameraMP1* const ballCamera = mCameraManager->GetBallCamera();
  const TAreaId current = mStateManager->AreaManager()->GetCurrentAreaId();
  if (camera == ballCamera) {
    const CVector3f cameraPos = ballCamera->GetTranslation();
    const CVector3f playerPos = mPlayer->GetTranslation();
    CAABox box(cameraPos, cameraPos);
    box.AccumulateBounds(playerPos);
    TEntityList nearList;
    BuildNearList(nearList, box, CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_AIBlock)),
                  nullptr);
    for (const TUniqueId* it = nearList.begin(); it != nearList.end(); ++it) {
      const CScriptDockMP1* const dock = TCastToConstPtr< CScriptDockMP1 >(GetObjectById(*it));
      if (dock != nullptr && dock->GetArea() == current && dock->HasPointCrossedDock(cameraPos)) {
        return dock->GetCurrentConnectedAreaId(mgr);
      }
    }
  }
  return current;
}

void CStateManagerGameLogicMP1::PreRender(CStateManager& mgr) {
  if (!xc10_0_) {
    return;
  }
  mRenderCommandState->SetGameRenderState(
      kGR_MP1, gpGameState->PlayerState()->GetActiveVisor(mgr), 0,
      mCameraManager->GetDefaultVerticalFOVForCurrentCameraType());
  const bool portals = mPortalFrustumManager->PortalFrustumsValid();
  if (portals) {
    mRenderCommandState->SetPortalData(mPortalFrustumManager->GetGroupIdToFrustumIndexVec(),
                                       mPortalFrustumManager->ReleasePortalFrustums());
  }
  const CFrustumPlanes& frustum = mPortalFrustumManager->GetCameraFrustum();
  mContainer->mRenderFirstSorted.clear();
  mContainer->mRenderLast.clear();
  mContainer->mRenderLastAfterCameraFilters.clear();
  if (mWorld.get() != nullptr) {
    mWorld->PreRender(mgr);
  }

  for (const rstl::ncrc_ptr< CGameArea >& area : mRenderedAreas) {
    CAreaGameLogicMP1* const logic =
        rstl::ncrc_ptr< CAreaGameLogicMP1 >(area->GameLogicMP1()).get();
    if (logic == nullptr) {
      continue;
    }
    const TActorMP1List* const actors =
        static_cast< const TActorMP1List* >(logic->GameObjectSmallList(kGOL_Actor));
    if (actors == nullptr) {
      continue;
    }
    if (portals) {
      for (IMP1EntityBaseGOC* object = actors->GetObjects().first(); object != nullptr;
           object = TActorMP1List::TObjects::next(*object)) {
        CActorMP1* const actor = static_cast< CActorMP1* >(object->EntityMP1());
        if (!actor->GetPreRenderViaVisorEffectsManager()) {
          if (object->mRenderActive) {
            actor->CalculateRenderBounds();
            actor->PreRender(mgr, mRenderCommandState->GetFrustum(actor->GetGroupId()));
          } else if (object->mBoundsWithoutRender) {
            actor->CalculateRenderBounds();
          }
        }
      }
    } else {
      for (IMP1EntityBaseGOC* object = actors->GetObjects().first(); object != nullptr;
           object = TActorMP1List::TObjects::next(*object)) {
        CActorMP1* const actor = static_cast< CActorMP1* >(object->EntityMP1());
        if (!actor->GetPreRenderViaVisorEffectsManager()) {
          if (object->mRenderActive) {
            actor->CalculateRenderBounds();
            actor->PreRender(mgr, frustum);
          } else if (object->mBoundsWithoutRender) {
            actor->CalculateRenderBounds();
          }
        }
      }
    }
  }

  mVisorEffectManager->PreRenderEffects(mgr);
  if (!(mPlayer->GetDeathTime() > 0.f) && mGameState == kGS_Running) {
    CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    for (CActorModelParticlesMP1::CItem& item : mActorModelParticles->Items()) {
      CActorMP1* const actor = static_cast< CActorMP1* >(logic.ObjectById(item.GetActorId()));
      if (actor != nullptr && actor->HasModelData()) {
        item.GeneratePoints(*actor);
      }
    }
  }
}

void CStateManagerGameLogicMP1::DrawWorld(CStateManager& mgr) {
  mRenderCommandState->SetUnknownDepthSortedDepth(3.4028235e+38f);
  const CFrustumPlanes frustum = SetupViewForDraw(mgr, CAABox2i(0, 0, 1, 1));
  const TAreaId visArea = GetVisAreaId(mgr);
  const CStateManagerContainer& container = *mContainer;

  const CPlayerStateMP1::EPlayerVisorMP1 visor = gpGameState->PlayerState()->GetActiveVisor(mgr);
  const bool thermal = visor == CPlayerStateMP1::kPV_Thermal;
  mThermalFlag = thermal ? 1 : 2;

  SGameCommandThermalState thermalState;
  thermalState.mColor = gpTweakGui->GetThermalVisorColor();
  thermalState.mScale = mThermalColdScale2 + mThermalColdScale1;
  thermalState.mTime = mThermalTime;
  mRenderCommandState->SetThermalRenderState(thermalState);

  SGameCommandXRayState xrayState;
  xrayState.mAmount = xb54_;
  xrayState.x4_ = gpTweakGui->GetXrayBlurScaleLinear();
  xrayState.x8_ = gpTweakGui->GetXrayBlurScaleQuadratic();
  xrayState.mTime = mXRayTime;
  mRenderCommandState->SetXRayRenderState(xrayState);

  for (const TUniqueId id : container.mRenderFirstSorted) {
    if (const CActorMP1* const actor = static_cast< const CActorMP1* >(GetObjectById(id))) {
      if (!thermal || actor->GetThermalFlags() != CActorMP1::kTF_None) {
        actor->Render(mgr);
      }
    }
  }

  bool morphingPlayerVisible = false;
  rstl::reserved_vector< const CActorMP1*, 1024 > hotActors;
  for (int i = mRenderedAreas.size() - 1; i >= 0; --i) {
    const CAreaGameLogicMP1* const logic =
        rstl::ncrc_ptr< CAreaGameLogicMP1 >(mRenderedAreas[i]->GameLogicMP1()).get();
    if (logic == nullptr) {
      continue;
    }
    const TActorMP1List* const actors =
        static_cast< const TActorMP1List* >(logic->GetGameObjectSmallList(kGOL_Actor));
    if (actors == nullptr) {
      continue;
    }
    for (const IMP1EntityBaseGOC* object = actors->GetObjects().first(); object != nullptr;
         object = TActorMP1List::TObjects::next(*object)) {
      if (!object->mRenderActive) {
        continue;
      }
      const CActorMP1* const actor = static_cast< const CActorMP1* >(object->GetEntityMP1());
      if (actor->GetPreRenderViaVisorEffectsManager()) {
        continue;
      }
      if (actor == mPlayer) {
        if (!thermal) {
          const CPlayerMP1::EPlayerMorphBallStateMP1 state = mPlayer->GetMorphballTransitionState();
          if (state == CPlayerMP1::kMS_Unmorphed || state == CPlayerMP1::kMS_Morphed) {
            mPlayer->AddToRenderer(frustum, mgr);
          } else {
            if (mPlayer->GetDrawShadow() && mPlayer->GetPreventRenderRequests() <= 0) {
              mPlayer->AddShadowToRenderer(frustum, mgr);
            }
            morphingPlayerVisible = true;
          }
        }
      } else if (thermal) {
        if ((actor->GetThermalFlags() & CActorMP1::kTF_Cold) != 0) {
          actor->AddToRenderer(frustum, mgr);
        }
        if ((actor->GetThermalFlags() & CActorMP1::kTF_Hot) != 0) {
          hotActors.push_back(actor);
        }
      } else {
        actor->AddToRenderer(frustum, mgr);
      }
    }
  }

  mVisorEffectManager->AddEffectsToRenderer(mgr, frustum);
  if (!thermal) {
    CDecalManagerMP1::AddToRenderer(frustum, mgr);
    mActorModelParticles->AddStragglersToRenderer(mgr);
  }
  mPlayer->GetMorphBall()->RenderBallShadow(mgr);
  mObjectDrawToken = GetNextDrawToken();
  mRenderer->DrawSortedGeometry(mgr, *mRenderCommandState, 0, 0);
  if (mSpaceWarp.get() != nullptr) {
    for (const SSpaceWarpRequest& request : mSpaceWarps) {
      mSpaceWarp->DrawSpaceWarp(*mRenderCommandState, request.mPosition, request.mStrength);
    }
  }
  mSpaceWarps.clear();
  mEnvFxManager->UpdateRenderData(mgr);
  if (morphingPlayerVisible) {
    mPlayer->Render(mgr);
  }

  if (thermal) {
    for (const TUniqueId id : container.mRenderLast) {
      if (const CActorMP1* const actor = static_cast< const CActorMP1* >(GetObjectById(id))) {
        if ((actor->GetThermalFlags() & CActorMP1::kTF_Cold) != 0) {
          actor->Render(mgr);
        }
      }
    }
    mThermalFlag = 0;
    for (const TUniqueId id : container.mRenderFirstSorted) {
      if (const CActorMP1* const actor = static_cast< const CActorMP1* >(GetObjectById(id))) {
        if ((actor->GetThermalFlags() & CActorMP1::kTF_Hot) != 0) {
          actor->Render(mgr);
        }
      }
    }
    mObjectDrawToken = GetNextDrawToken();
    for (int i = 0; i < mRenderedAreas.size(); ++i) {
      const TAreaId area = mRenderedAreas[i]->GetId();
      if (area == visArea) {
        for (const CActorMP1* const actor : hotActors) {
          if (!actor->Get_x1af() || actor->GetAreaId() == visArea ||
              actor->GetAreaId() == kInvalidAreaUniqueId) {
            actor->AddToRenderer(frustum, mgr);
          }
        }
      } else {
        for (const CActorMP1* const actor : hotActors) {
          if (actor->GetAreaId() == area) {
            actor->AddToRenderer(frustum, mgr);
          }
        }
      }
      if (i == mRenderedAreas.size() - 1) {
        mActorModelParticles->AddStragglersToRenderer(mgr);
        CDecalManagerMP1::AddToRenderer(frustum, mgr);
        if (mPlayer != nullptr) {
          mPlayer->AddToRenderer(frustum, mgr);
        }
      }
      mObjectDrawToken = GetNextDrawToken();
      mRenderer->DrawSortedGeometry(mgr, *mRenderCommandState, 0, 0);
    }
  }

  mFluidPlaneManager->EndFrame();
  mRenderCommandState->AddUnknownDepthSortedCommands();
  mRenderCommandState->SetUnknownDepthSortedDepth(-3.4028235e+38f);
  if (mPlayer != nullptr) {
    mPlayer->RenderGun(mgr, mCameraManager->GetGlobalCameraTranslation(mgr));
  }
  if (!container.mRenderLast.empty()) {
    for (const TUniqueId id : container.mRenderLast) {
      if (const CActorMP1* const actor = static_cast< const CActorMP1* >(GetObjectById(id))) {
        if (!thermal || (actor->GetThermalFlags() & CActorMP1::kTF_Hot) != 0) {
          actor->Render(mgr);
        }
      }
    }
  }
  if (thermal) {
    mThermalFlag = 2;
  }

  DrawDebugStuff();
  RenderCamerasAndAreaLights();
  DrawE3DeathEffect();
  DrawAdditionalFilters();
  for (const TUniqueId id : container.mRenderLastAfterCameraFilters) {
    if (const CActorMP1* const actor = static_cast< const CActorMP1* >(GetObjectById(id))) {
      actor->Render(mgr);
    }
  }
  if (mDesiredPauseScreen == kPS_InGame) {
    mStreamedGeometry->RequestReleaseFrameCapture(*mRenderCommandState, 0);
  } else {
    mStreamedGeometry->RequestFullScreenFrameCapture(*mRenderCommandState, 0);
  }
}

void CStateManagerGameLogicMP1::IncrementRenderFrameCount() {
  ++mRenderFrameCount;
  if (mRenderFrameCount >= 0xffffffff - 1) { // the last two mean something else
    mRenderFrameCount += 2;
  }
}

void CStateManagerGameLogicMP1::OnUnloadAreasForShutdown(CStateManager& mgr) {
  mVisorEffectManager->Shutdown(mgr);
  {
    const NCameraFilterMP1::CCameraFilterPass none;
    for (int i = 0; i < kCFS_Max; ++i) {
      mCameraFilterPasses[i] = none;
    }
  }
  {
    const NCameraFilterMP1::CCameraBlurPass none;
    for (int i = 0; i < kCFS_Max; ++i) {
      mCameraBlurPasses[i] = none;
    }
  }
  mStreamedGeometry.reset();
  mGuiStreamedGeometry.reset();
  CreateRenderCommandStates();
  PushRenderCommandStates();
  mRenderCommandStates.reset();
  mGuiRenderCommandStates.reset();
  mSpaceWarp.reset();
  CDecalManagerMP1::ShutDown(mgr);
}

void CStateManagerGameLogicMP1::Shutdown(CStateManager&) {
  CAudioManager::ClearAudioEnvironmentEvaluator();
  mRoomAcoustics = rstl::ncrc_ptr< IAudioEnvironmentEvaluator >();
  mRenderer->Shutdown();
  mDecalManager = rstl::ncrc_ptr< CDecalContextSceneNodeMPTProxy >();
  mContainer.reset();
}

void CStateManagerGameLogicMP1::AreaLoaded(CStateManager& mgr, TAreaId id) {
  const rstl::ncrc_ptr< const CGameArea > area = mgr.AreaManager()->GetArea(id);
  if (area) {
    if (CScriptMailboxMP1* const mailbox = gpGameState->CurrentWorldState().Mailbox().get()) {
      mailbox->SendMsgsForArea(mgr, area->GetAssetId());
    }
  }
  if (IsFullyInitialized()) {
    mEnvFxManager->ResetCellCache();
  }
}

void CStateManagerGameLogicMP1::OnAllInitialAreasLoaded(CStateManager& mgr) {
  mRoomAcoustics = rstl::make_ncrc_ptr< CRoomAcoustics >(*this);
  CAudioManager::RegisterAudioEnvironmentEvaluator(mRoomAcoustics);
  UpdateRoomAcoustics(mgr.AreaManager()->GetCurrentAreaId());

  for (TMP1ObjectIterator< TEntityMP1List > it(GameObjectSmallList(kGOL_All));
       IMP1EntityBaseGOC* const object = it.Next();) {
    CEntityMP1* const entity = object->EntityMP1();
    if (!entity->IsInGraveyard()) {
      entity->AcceptScriptMsg(kSM_WorldInitialized, kInvalidUniqueId, *mStateManager);
    }
  }

  for (TMP1ObjectIterator< TEntityMP1List > it(GameObjectSmallList(kGOL_All));
       IMP1EntityBaseGOC* const object = it.Next();) {
    const CScriptSpawnPointMP1* const spawn =
        TCastToPtr< CScriptSpawnPointMP1 >(object->EntityMP1());
    if (spawn == nullptr || !spawn->GetActive() || !spawn->FirstSpawn()) {
      continue;
    }
    const CVector3f position = spawn->GetTransform().GetTranslation();
    const CVector3f ahead = spawn->GetTransform().GetColumn(2);
    const CVector3f forward(ahead.GetX(), 0.f, ahead.GetZ());
    if (forward.IsNormalizable()) {
      mPlayer->Teleport(CTransform4f::LookAt(position, position + forward,
                                             CVector3f::skUpVector, 1.9073486e-06f),
                        *mStateManager, true);
    }
    mPlayer->SetSpawnedMorphBallState(
        CPlayerMP1::EPlayerMorphBallStateMP1(spawn->GetMorphed()), mgr);

    if (gpGameState->GetInitPowerupsAtFirstSpawn()) {
      gpGameState->SetInitPowerupsAtFirstSpawn(false);
      for (int i = 0; i < CPlayerStateMP1::kIT_Max; ++i) {
        const CPlayerStateMP1::EItemType item = CPlayerStateMP1::EItemType(i);
        CPlayerStateMP1* const state = gpGameState->PlayerState().get();
        if (state->GetPowerUp(item) < spawn->GetPowerup(item)) {
          state->AddPowerUp(item, spawn->GetPowerup(item) - state->GetPowerUp(item));
        }
        if (state->GetItemAmount(item) < spawn->GetPowerup(item)) {
          state->IncrPickUp(item, spawn->GetPowerup(item) - state->GetItemAmount(item));
        }
      }
    }
    break;
  }

  mPlayer->AsyncLoadSuit(*mStateManager);
  mCameraManager->ResetCameras(*mStateManager);
  mEnvFxManager->Initialize(*mStateManager);
}

void CStateManagerGameLogicMP1::UpdateRoomAcoustics(TAreaId id) {
  CRoomAcoustics& acoustics = static_cast< CRoomAcoustics& >(*mRoomAcoustics);
  acoustics.SetArea(id);

  {
    rstl::reserved_vector< const CScriptDockMP1*, 10 > docks;
    for (TMP1ObjectIterator< TDockMP1List > it(GameObjectSmallList(kGOL_Dock));
         IMP1EntityBaseGOC* const object = it.Next();) {
      if (const CScriptDockMP1* const dock = TCastToPtr< CScriptDockMP1 >(*object->EntityMP1())) {
        const CObjectId& connected = dock->GetCurrentConnectedAreaAssetId();
        if (dock->GetAreaId() == id && connected != CObjectId::Invalid()) {
          docks.push_back(dock);
        }
      }
    }

    for (TMP1ObjectIterator< TPlatformAndDoorMP1List > it(
             GameObjectSmallList(kGOL_PlatformAndDoor));
         !docks.empty();) {
      const IMP1EntityBaseGOC* const object = it.Next();
      if (object == nullptr) {
        break;
      }
      const CScriptDoorMP1* const door = TCastToConstPtr< CScriptDoorMP1 >(*object->GetEntityMP1());
      if (door == nullptr) {
        continue;
      }
      for (const CScriptDockMP1*& dock : docks) {
        if (door->GetDockId() == dock->GetUniqueId()) {
          acoustics.AddOpening(dock->GetCurrentConnectedAreaAssetId(), door->GetUniqueId(),
                               door->GetOwnerGOC()->EntityGOC()->Placement().mTranslation,
                               door->IsOpen() ? CRoomAcoustics::kOS_Open
                                              : CRoomAcoustics::kOS_Closed);
          if (&dock != docks.end()) {
            dock = docks.back();
            docks.pop_back();
          }
          break;
        }
      }
    }

    for (const CScriptDockMP1* const dock : docks) {
      acoustics.AddOpening(dock->GetCurrentConnectedAreaAssetId(), kInvalidUniqueId,
                           dock->GetTranslation(), CRoomAcoustics::kOS_Closed);
    }
  }

  rstl::reserved_vector< CScriptRoomAcousticsMP1*, 10 > rooms;
  for (TMP1ObjectIterator< TRoomAcousticsMP1List > it(GameObjectSmallList(kGOL_RoomAcoustics));
       IMP1EntityBaseGOC* const object = it.Next();) {
    if (CScriptRoomAcousticsMP1* const room =
            TCastToPtr< CScriptRoomAcousticsMP1 >(*object->EntityMP1())) {
      if (room->GetAreaId() == id && room->GetActive()) {
        rooms.push_back(room);
      }
    }
  }
  if (rooms.empty()) {
    CScriptRoomAcousticsMP1::DisableAuxCallbacks();
  } else {
    const rstl::ncrc_ptr< CGameArea > area = mStateManager->AreaManager()->Area(id);
    int index = 0;
    if (area) {
      index = IsRandomAvailable() ? area->Random().RangeI(0, rooms.size() - 1) : 0;
    }
    rooms[index]->EnableAuxCallbacks();
  }
}

TGameObjectSmallLists& CStateManagerGameLogicMP1::GameObjectSmallList(EGameObjectListMP1 list) {
  return mStateManager->ObjectManager().GameObjectSmallListByIndex(kFirstList + list);
}

void CStateManagerGameLogicMP1::DeliverScriptMsg(CEntityMP1* to, TUniqueId from,
                                                 EScriptObjectMessage msg) {
  if (to != nullptr && !to->IsInGraveyard()) {
    to->AcceptScriptMsg(msg, from, *mStateManager);
  }
}

bool CStateManagerGameLogicMP1::IsPlayerAlive(const CStateManager&) const {
  return gpGameState->PlayerState()->IsPlayerAlive();
}

const CPlayerStateMP1* CStateManagerGameLogicMP1::GetPlayerState() const {
  return gpGameState->PlayerState().get();
}

CObjectId CStateManagerGameLogicMP1::GetWorldTransitionAreaId(uint) const {
  return skWorldTransitionArea;
}

IGameRenderer* CStateManagerGameLogicMP1::GameRenderer() { return mRenderer.get(); }

const IGameRenderer* CStateManagerGameLogicMP1::GetGameRenderer() const { return mRenderer.get(); }

const rstl::ncrc_ptr< CDecalContextSceneNodeMPTProxy >&
CStateManagerGameLogicMP1::GetDecalManagerMP1() const {
  return mDecalManager;
}

void CStateManagerGameLogicMP1::CreateRenderCommandStates() {
  mRenderCommandStates->FindAndResetFreeCommandState(mRenderCommandState);
  mGuiRenderCommandStates->FindAndResetFreeCommandState(mGuiRenderCommandState);
  if (mRenderCommandState) {
    mRenderCommandState->SetFrameCount(mRenderFrameCount);
  }
  if (mGuiRenderCommandState) {
    mGuiRenderCommandState->SetFrameCount(mRenderFrameCount);
  }
}

uint CStateManagerGameLogicMP1::GetRenderFrameCount() const { return mRenderFrameCount; }

void CStateManagerGameLogicMP1::PushRenderCommandStates() {
  if (mRenderCommandState) {
    mRenderCommandState->FinalizeForRenderer();
  }
  mRenderer->SetRenderCommandStates(mRenderCommandState, mGuiRenderCommandState);
  mRenderCommandState = rstl::ncrc_ptr< CGameRenderCommandState >();
  mGuiRenderCommandState = rstl::ncrc_ptr< CGuiRenderCommandState >();
}

TAreaId CStateManagerGameLogicMP1::GetCurrentAreaId() const {
  return mStateManager->AreaManager()->GetCurrentAreaId();
}

CObjectId CStateManagerGameLogicMP1::GetCurrentAreaAssetId() const {
  return mStateManager->AreaManager()->GetCurrentAreaAssetId();
}

void CStateManagerGameLogicMP1::SetCurrentAreaId(CObjectId asset, TAreaId area) {
  if (area != mStateManager->AreaManager()->GetCurrentAreaId()) {
    mStateManager->AreaManager()->SetCurrentArea(*mStateManager, area);
    UpdateRoomAcoustics(area);
  }
  MarkAreaVisited(asset);
}

void CStateManagerGameLogicMP1::MarkAreaVisited(CObjectId asset) {
  const rstl::ncrc_ptr< const CGameArea > area =
      mStateManager->AreaManager()->GetLoadedAreaByAssetId(asset);
  if (area && !area->IsGlobalArea() &&
      !gpGameState->CurrentWorldState().MapWorldInfo()->IsAreaVisited(asset)) {
    gpGameState->CurrentWorldState().MapWorldInfo()->SetAreaVisited(asset, true);
    if (mWorld.get() != nullptr && mWorld->IHasMapWorld()) {
      const CMapWorldMP1* const map = mWorld->GetMapWorld();
      map->RecalculateWorldSphere(*mStateManager, *gpGameState->CurrentWorldState().MapWorldInfo(),
                                  *mWorld);
    }
  }
}

CMapWorldInfoMP1* CStateManagerGameLogicMP1::MapWorldInfo() {
  return gpGameState->CurrentWorldState().MapWorldInfo().get();
}

const CMapWorldInfoMP1* CStateManagerGameLogicMP1::GetMapWorldInfo() const {
  return gpGameState->CurrentWorldState().MapWorldInfo().get();
}

const CEntityMP1*
CStateManagerGameLogicMP1::GetObjectByEntityGOC(const CEntityGOC& entity) const {
  const CStateManagerObject& objects = mStateManager->GetObjectManager();
  const IMP1EntityBaseGOC* const goc = TCastToPtr< IMP1EntityBaseGOC >(
      objects.GetComponentById(entity.GetFirstComponentByInterfaceType(objects, kMP1EntityBase)));
  if (goc != nullptr && !goc->GetEntityMP1()->IsInGraveyard()) {
    return goc->GetEntityMP1();
  }
  return nullptr;
}

CEntityMP1* CStateManagerGameLogicMP1::ObjectByEntityGOC(CEntityGOC& entity) {
  const CStateManagerObject& objects = mStateManager->GetObjectManager();
  IMP1EntityBaseGOC* const goc = TCastToPtr< IMP1EntityBaseGOC >(
      objects.GetComponentById(entity.GetFirstComponentByInterfaceType(objects, kMP1EntityBase)));
  if (goc != nullptr && !goc->GetEntityMP1()->IsInGraveyard()) {
    return const_cast< CEntityMP1* >(goc->GetEntityMP1());
  }
  return nullptr;
}

const CEntityMP1*
CStateManagerGameLogicMP1::GetObjectByEntityGOCEvenOutOfLookup(const CEntityGOC& entity) const {
  const CStateManagerObject& objects = mStateManager->GetObjectManager();
  const IMP1EntityBaseGOC* const goc = TCastToPtr< IMP1EntityBaseGOC >(
      objects.GetComponentById(entity.GetFirstComponentByInterfaceType(objects, kMP1EntityBase)));
  return goc != nullptr ? goc->mEntityMP1 : nullptr;
}

CEntityMP1* CStateManagerGameLogicMP1::ObjectByEntityGOCEvenOutOfLookup(CEntityGOC& entity) {
  const CStateManagerObject& objects = mStateManager->GetObjectManager();
  IMP1EntityBaseGOC* const goc = TCastToPtr< IMP1EntityBaseGOC >(
      objects.GetComponentById(entity.GetFirstComponentByInterfaceType(objects, kMP1EntityBase)));
  return goc != nullptr ? goc->mEntityMP1 : nullptr;
}

// The id may be that of the entity itself or that of its Prime 1 component.
[[gnu::noinline]] const CEntityMP1* CStateManagerGameLogicMP1::GetObjectById(TUniqueId id) const {
  const CStateManagerObject& objects = mStateManager->GetObjectManager();
  const CGameObjectComponent* const component = objects.GetComponentById(id);
  if (component == nullptr) {
    return nullptr;
  }
  if (component->GetInterfaceType() == kMP1EntityBase) {
    const IMP1EntityBaseGOC* const goc = static_cast< const IMP1EntityBaseGOC* >(component);
    return goc->GetEntityMP1()->IsInGraveyard() ? nullptr : goc->GetEntityMP1();
  }
  if (component != component->EntityGOC()) {
    return nullptr;
  }
  const IMP1EntityBaseGOC* const goc = TCastToPtr< IMP1EntityBaseGOC >(
      objects.GetComponentById(component->EntityGOC()->GetFirstComponentByInterfaceType(
          objects, kMP1EntityBase)));
  if (goc != nullptr && !goc->GetEntityMP1()->IsInGraveyard()) {
    return goc->GetEntityMP1();
  }
  return nullptr;
}

const CEntityMP1* CStateManagerGameLogicMP1::GetObjectByIdEvenOutOfLookup(TUniqueId id) const {
  const CStateManagerObject& objects = mStateManager->GetObjectManager();
  const CGameObjectComponent* const component = objects.GetComponentById(id);
  if (component == nullptr) {
    return nullptr;
  }
  if (component->GetInterfaceType() == kMP1EntityBase) {
    return static_cast< const IMP1EntityBaseGOC* >(component)->mEntityMP1;
  }
  const IMP1EntityBaseGOC* const goc = TCastToPtr< IMP1EntityBaseGOC >(
      objects.GetComponentById(component->EntityGOC()->GetFirstComponentByInterfaceType(
          objects, kMP1EntityBase)));
  return goc != nullptr ? goc->mEntityMP1 : nullptr;
}

CEntityMP1* CStateManagerGameLogicMP1::ObjectByIdEvenOutOfLookup(TUniqueId id) {
  return const_cast< CEntityMP1* >(GetObjectByIdEvenOutOfLookup(id));
}

CGameRenderCommandState* CStateManagerGameLogicMP1::RenderCommandState() const {
  return mRenderCommandState.get();
}

const CGameRenderCommandState* CStateManagerGameLogicMP1::GetRenderCommandState() const {
  return mRenderCommandState.get();
}

CGuiRenderCommandState* CStateManagerGameLogicMP1::GuiRenderCommandState() const {
  return mGuiRenderCommandState.get();
}

const CGuiRenderCommandState* CStateManagerGameLogicMP1::GetGuiRenderCommandState() const {
  return mGuiRenderCommandState.get();
}

TUniqueId CStateManagerGameLogicMP1::GetIdForScript(const SConnectionTarget& target) const {
  return mStateManager->GetObjectManager().GetUniqueIdForConnection(target);
}

TUniqueId CStateManagerGameLogicMP1::GetIdForScript(CGuid id) const {
  return mStateManager->GetObjectManager().GetUniqueIdForEditorId(id);
}

CGuid CStateManagerGameLogicMP1::GetEditorIdForUniqueId(TUniqueId id) const {
  return mStateManager->GetObjectManager().GetEditorIdForUniqueId(id);
}

uint CStateManagerGameLogicMP1::GetUpdateCount() const { return mStateManager->GetFrameCount(); }

bool CStateManagerGameLogicMP1::IsRandomAvailable() const {
  return mStateManager->GetScriptMsgsAllowed();
}

void CStateManagerGameLogicMP1::SetRandomAvailable(bool available) {
  mStateManager->SetScriptMsgsAllowed(available);
}

const CSinglePathMazeMP1* CStateManagerGameLogicMP1::GetSinglePathMaze() const {
  return mCurrentMaze.get();
}

CSinglePathMazeMP1* CStateManagerGameLogicMP1::SinglePathMaze() { return mCurrentMaze.get(); }

void CStateManagerGameLogicMP1::SetSinglePathMaze(rstl::single_ptr< CSinglePathMazeMP1 >&& maze) {
  mCurrentMaze = rstl::move(maze);
}

void CStateManagerGameLogicMP1::SetGameState(EGameState state) {
  typedef NMP1AudioUtils::CSfxManager CSfxManager;
  if (mGameState == state) {
    return;
  }
  if (state == kGS_SoftPaused) {
    CSfxManager::SetChannel(CSfxManager::kSC_Paused);
    for (TMP1ObjectIterator< TActorMP1List > it(GameObjectSmallList(kGOL_Actor));
         IMP1EntityBaseGOC* const object = it.Next();) {
      if (CActorMP1* const actor = TCastToPtr< CActorMP1 >(*object->EntityMP1())) {
        actor->Notify_GameStateNoTimerUpdates();
      }
    }
  } else if (state == kGS_Running) {
    if (CSfxManager::mCurrentChannel == CSfxManager::kSC_Paused) {
      CSfxManager::KillAll(CSfxManager::kSC_Paused);
    }
    CSfxManager::SetChannel(CSfxManager::kSC_Game);
    for (TMP1ObjectIterator< TActorMP1List > it(GameObjectSmallList(kGOL_Actor));
         IMP1EntityBaseGOC* const object = it.Next();) {
      if (CActorMP1* const actor = TCastToPtr< CActorMP1 >(*object->EntityMP1())) {
        actor->Notify_GameStateNormal();
      }
    }
  }
  mGameState = state;
}

CScriptMailboxMP1* CStateManagerGameLogicMP1::ScriptMailbox() {
  return gpGameState->CurrentWorldState().Mailbox().get();
}

const CScriptMailboxMP1* CStateManagerGameLogicMP1::GetScriptMailbox() const {
  return gpGameState->CurrentWorldState().GetMailbox().get();
}

void CStateManagerGameLogicMP1::BuildNearList(TEntityList& out, const CAABox& box,
                                              const CMaterialFilterMP1& filter,
                                              const CActorMP1* actor) const {
  mSortedListManager->BuildNearList(out, box, filter, actor);
}

rstl::optional_object< CAABox >
CStateManagerGameLogicMP1::CalculateObjectBounds(const CActorMP1& actor) {
  const CPhysicsActorMP1* const physicsActor = TCastToConstPtr< CPhysicsActorMP1 >(actor);
  const rstl::optional_object< CAABox > touchBounds = actor.GetTouchBounds();
  if (touchBounds.valid()) {
    CAABox bounds(CVector3f(1e+12f, 1e+12f, 1e+12f), CVector3f(-1e+12f, -1e+12f, -1e+12f));
    bounds.AccumulateBounds(touchBounds->GetMinPoint());
    bounds.AccumulateBounds(touchBounds->GetMaxPoint());
    if (physicsActor != nullptr) {
      const CAABox box = physicsActor->GetBoundingBox();
      bounds.AccumulateBounds(box.GetMinPoint());
      bounds.AccumulateBounds(box.GetMaxPoint());
    }
    return bounds;
  }
  if (physicsActor != nullptr) {
    return physicsActor->GetBoundingBox();
  }
  return rstl::optional_object< CAABox >();
}

void CStateManagerGameLogicMP1::UpdateActorInSortedLists(CActorMP1& actor) {
  if (!actor.GetNotInSortedLists() || !actor.GetUseInSortedLists()) {
    return;
  }
  const rstl::optional_object< CAABox > bounds = CalculateObjectBounds(actor);
  const bool inLists = mSortedListManager->ActorInLists(&actor);
  if (!inLists && !bounds.valid()) {
    return;
  }
  actor.SetNotInSortedLists(false);
  const bool active = actor.GetActive();
  if (inLists) {
    if (active && bounds.valid()) {
      mSortedListManager->Move(&actor, *bounds);
    } else {
      mSortedListManager->Remove(&actor);
    }
  } else if (active && bounds.valid()) {
    mSortedListManager->Insert(&actor, *bounds);
  }
}

void CStateManagerGameLogicMP1::UpdateObjectInLists(CEntityMP1& entity) {
  CAreaGameLogicMP1* const logic =
      rstl::ncrc_ptr< CAreaGameLogicMP1 >(entity.Area()->GameLogicMP1()).get();
  if (logic != nullptr) {
    for (int i = 0; i < kGOL_Max; ++i) {
      if (IGameObjectSmallList* const list = logic->GameObjectSmallList(EGameObjectListMP1(i))) {
        list->UpdateObjectInList(mStateManager->GetObjectManager(), *entity.GetOwnerGOC(),
                                 NGameObjectList::EUpdate(0));
      }
    }
  }
}

void CStateManagerGameLogicMP1::BuildColliderList(TEntityList& out, const CActorMP1& actor,
                                                  const CAABox& box) const {
  mSortedListManager->BuildNearList(out, actor, box);
}

void CStateManagerGameLogicMP1::BuildNearList(TEntityList& out, const CVector3f& pos,
                                              const CVector3f& dir, float length,
                                              const CMaterialFilterMP1& filter,
                                              const CActorMP1* actor) const {
  mSortedListManager->BuildNearList(out, pos, dir, length, filter, actor);
}

bool CStateManagerGameLogicMP1::CanCreateProjectile(TUniqueId owner, EWeaponType type,
                                                    int max) const {
  return mWeaponMgr->GetNumActive(owner, type) < max;
}

void CStateManagerGameLogicMP1::AddWeaponId(TUniqueId owner, EWeaponType type) {
  mWeaponMgr->IncrCount(owner, type);
}

void CStateManagerGameLogicMP1::RemoveWeaponId(TUniqueId owner, EWeaponType type) {
  mWeaponMgr->DecrCount(owner, type);
}

int CStateManagerGameLogicMP1::GetWeaponIdCount(TUniqueId owner, EWeaponType type) {
  return mWeaponMgr->GetNumActive(owner, type);
}

void CStateManagerGameLogicMP1::DrawSpaceWarp(const CStateManager& mgr, const CVector3f& pos,
                                              float strength, bool now) const {
  const CPlayerStateMP1::EPlayerVisorMP1 visor =
      gpGameState->PlayerState()->GetActiveVisor(*mStateManager);
  if (visor == CPlayerStateMP1::kPV_XRay || visor == CPlayerStateMP1::kPV_Thermal ||
      mSpaceWarp.get() == nullptr) {
    return;
  }
  const CVector3f place = mgr.DisplayManager()->ConvertToNormalizedSpace(mgr, pos);
  if (now) {
    mSpaceWarp->DrawSpaceWarp(*mRenderCommandState, place, strength);
  } else {
    const ulong needed = long(mSpaceWarps.size()) + 1;
    if (mSpaceWarps.capacity() < needed) {
      ulong room = rstl::max_val(ulong(mSpaceWarps.capacity() * 2), 1ul);
      while (room < needed) {
        room *= 2;
      }
      mSpaceWarps.reserve(room);
    }
    mSpaceWarps.push_back(SSpaceWarpRequest{place, strength});
  }
}

void CStateManagerGameLogicMP1::TouchPlayerActor(CStateManager& mgr) const {
  if (mPlayerActorHead != kInvalidUniqueId) {
    if (const CScriptPlayerActorMP1* const actor =
            static_cast< const CScriptPlayerActorMP1* >(GetObjectById(mPlayerActorHead))) {
      actor->TouchModels(mgr);
    }
  }
}

void CStateManagerGameLogicMP1::DisplayPlayerCoord() const {}

void CStateManagerGameLogicMP1::ResetEscapeSequenceTimer(float time) {
  mEscapeTimer = time;
  mEscapeTotalTime = time;
}

bool CStateManagerGameLogicMP1::SpecialSkipCinematic() {
  if (mSkipCineSpecialFunc == kInvalidUniqueId) {
    return false;
  }
  CScriptSpecialFunctionMP1* const function =
      static_cast< CScriptSpecialFunctionMP1* >(ObjectById(mSkipCineSpecialFunc));
  if (function == nullptr || !function->CanSkipCinematic(*mStateManager)) {
    return false;
  }
  const bool available = IsRandomAvailable();
  SetRandomAvailable(true);
  mCameraManager->StopCinematics(*mStateManager);
  function->SkipCinematic(*mStateManager);
  SetRandomAvailable(available);
  return true;
}

void CStateManagerGameLogicMP1::AddDrawableActor(const CActorMP1& actor, const CVector3f& pos,
                                                 const CAABox& box, float bias,
                                                 NGameWater::EWaterSortType sort) const {
  actor.SetAddedToken(GetNextDrawToken());
  mRenderer->AddDrawable(&actor, pos, box, bias,
                         uchar(sort) == 1   ? NSceneRenderSort::kST_Water
                         : uchar(sort) == 2 ? NSceneRenderSort::kST_InWater
                                     : NSceneRenderSort::kST_Normal,
                         0, CGameRendererMP1::kDS_SortedCallback);
}

void CStateManagerGameLogicMP1::AddDrawableActorParticle(const CActorMP1& actor,
                                                         const CVector3f& pos, const CAABox& box,
                                                         float bias,
                                                         NSceneRenderSort::ESortType sort) const {
  actor.SetAddedToken(GetNextDrawToken());
  mRenderer->AddDrawable(&actor, pos, box, bias, sort, 1, CGameRendererMP1::kDS_SortedCallback);
}

void CStateManagerGameLogicMP1::AddPlaneObject(const CActorMP1& actor, const CPlane& plane,
                                               const CAABox& box) const {
  actor.SetAddedToken(GetNextDrawToken());
  mRenderer->AddPlaneObject(&actor, box, plane, 0);
}

void CStateManagerGameLogicMP1::AddParticleGen(const CParticleGen& gen, float bias) const {
  mRenderer->AddParticleGen(gen, bias);
}

void CStateManagerGameLogicMP1::AddParticleGenExplicit(const CParticleGen& gen,
                                                       const CVector3f& pos, const CAABox& box,
                                                       float bias) const {
  mRenderer->AddParticleGenExplicit(gen, pos, box, bias);
}

void CStateManagerGameLogicMP1::AddProjectile(const CGameProjectileMP1& projectile) const {
  mRenderer->AddProjectile(projectile);
}

void CStateManagerGameLogicMP1::SendScriptMsg(TUniqueId from, CGuid to, EScriptObjectMessage msg,
                                              EScriptObjectState) {
  const CUniqueIdEnumerator::TRange range =
      mStateManager->GetObjectManager().GetUniqueIdListForEditorId(to);
  for (TEditorIdMap::const_iterator it = range.first; it != range.second; ++it) {
    CEntityMP1* const entity = ObjectById(it->second);
    if (entity != nullptr && !entity->IsInGraveyard()) {
      entity->AcceptScriptMsg(msg, from, *mStateManager);
    }
  }
}

void CStateManagerGameLogicMP1::DeliverScriptMsg(TUniqueId to, TUniqueId from,
                                                 EScriptObjectMessage msg) {
  if (CEntityMP1* const entity = ObjectById(to)) {
    entity->AcceptScriptMsg(msg, from, *mStateManager);
  }
}

void CStateManagerGameLogicMP1::SetDesiredPauseScreen(EPauseScreen screen) {
  if (screen == kPS_InGame) {
    if (mDesiredPauseScreen != kPS_InGame) {
      mDesiredPauseScreen = kPS_InGame;
      CSamusHudMP1::ReparseHudMemo();
    }
  } else if (mDesiredPauseScreen == kPS_InGame) {
    mDesiredPauseScreen = screen;
  }
}

bool CStateManagerGameLogicMP1::CanEnterMapScreen() const {
  const CRedundantHintManagerMP1::SHintState* const hint =
      gpGameState->RedundantHintManager().GetHighestPriorityActiveHint();
  if ((hint == nullptr || hint->IsOnLastStringIndex()) && mWorld.get() != nullptr) {
    return mWorld->IHasMapWorld();
  }
  return false;
}

void CStateManagerGameLogicMP1::SetEnergyBarActorInfo(TUniqueId boss, float totalEnergy,
                                                      EBossType type, bool x) {
  mBossId = boss;
  mTotalBossEnergy = totalEnergy;
  mBossType = type;
  xb50_ = x;
}

const char* CStateManagerGameLogicMP1::GetEnergyBarActorStringId() const {
  switch (mBossType) {
  case kBT_ParasiteQueen:
    return gpGameState->GetGameOptions().GetIsEnglishHud() ? "[0B6267A0]_Boss0ParasiteQueen"
                                       : "[6A403A19]_Boss0ParasiteQueen";
  case kBT_Flaahgra:
    return gpGameState->GetGameOptions().GetIsEnglishHud() ? "[0B6267A0]_Boss1Flagra" : "[6A403A19]_Boss1Flagra";
  case kBT_Thardus:
    return gpGameState->GetGameOptions().GetIsEnglishHud() ? "[0B6267A0]_Boss2Thardus" : "[6A403A19]_Boss2Thardus";
  case kBT_OmegaPirate:
    return gpGameState->GetGameOptions().GetIsEnglishHud() ? "[0B6267A0]_Boss3OmegaPirate"
                                       : "[6A403A19]_Boss3OmegaPirate";
  case kBT_Ridley:
    return gpGameState->GetGameOptions().GetIsEnglishHud() ? "[0B6267A0]_Boss4Ridley" : "[6A403A19]_Boss4Ridley";
  case kBT_MetroidPrime:
  case kBT_MetroidPrimeEssence:
    return gpGameState->GetGameOptions().GetIsEnglishHud() ? "[0B6267A0]_Boss5MetroidPrime"
                                       : "[6A403A19]_Boss5MetroidPrime";
  default:
    return nullptr;
  }
}

void CStateManagerGameLogicMP1::SetBillboardParams(const rstl::string& texture,
                                                   const CVector2i& extent,
                                                   const CVector2i& offset) {
  mBillboardTexture = texture;
  mBillboardExtent = extent;
  mBillboardOffset = offset;
}

void CStateManagerGameLogicMP1::ClearBillboardParams() {
  mBillboardTexture = rstl::string();
  mBillboardExtent = CVector2i(0, 0);
  mBillboardOffset = CVector2i(0, 0);
}

const TGameObjectSmallLists&
CStateManagerGameLogicMP1::GetGameObjectSmallList(EGameObjectListMP1 list) const {
  return mStateManager->GetObjectManager().GetGameObjectSmallListByIndex(kFirstList + list);
}

float CStateManagerGameLogicMP1::GetPlayerDeadAlpha(EPlayerDeadAlphaType type) const {
  const bool ball = mPlayer->GetMorphballTransitionState() != CPlayerMP1::kMS_Unmorphed;
  const float deathTime = mPlayer->GetDeathTime();
  if (deathTime > 0.f && (type == kPDA_Ball) == ball) {
    return CMath::Clamp(0.f, deathTime / (ball ? gkBallDeathTime * 0.2f : gkFirstPersonDeathTime * 0.3f), 1.f);
  }
  return 0.f;
}

void CStateManagerGameLogicMP1::AddObjectToSmallLists(CEntityMP1& entity) {
  rstl::ncrc_ptr< CAreaGameLogicMP1 >(entity.GetOwnerGOC()->EntityGOC()->GetArea()->GameLogicMP1())
      ->OnObjectCreated(*mStateManager, entity);
}

void CStateManagerGameLogicMP1::RemoveObjectFromSmallLists(CEntityMP1& entity) {
  rstl::ncrc_ptr< CAreaGameLogicMP1 >(entity.GetOwnerGOC()->EntityGOC()->GetArea()->GameLogicMP1())
      ->OnObjectDeleted(entity);
}

void CStateManagerGameLogicMP1::DeleteObjectRequest(TUniqueId id) {
  if (CEntityMP1* const entity = ObjectById(id)) {
    DeleteObjectRequest(*entity);
  }
}

void CStateManagerGameLogicMP1::DeleteObjectRequest(CEntityMP1& entity) {
  if (entity.IsInGraveyard()) {
    return;
  }
  mStateManager->ObjectManager().DeleteEntityRequest(*entity.GetOwnerGOC());
  entity.SetIsInGraveyard(true);
  if (CActorMP1* const actor = TCastToPtr< CActorMP1 >(entity)) {
    mSortedListManager->Remove(actor);
    actor->SetUseInSortedLists(false);
  }
}

CRayCastResultMP1 CStateManagerGameLogicMP1::RayWorldIntersection(
    TUniqueId& idOut, const CVector3f& pos, const CVector3f& dir, float length,
    const CIncludeExcludeCollisionFilterMP1& filter, const TEntityList& list) const {
  return NCollisionMP1::RayWorldIntersection(*mStateManager, idOut, pos, dir, length, filter, list);
}

CRayCastResultMP1 CStateManagerGameLogicMP1::RayStaticIntersection(
    const CVector3f& pos, const CVector3f& dir, float length,
    const CIncludeExcludeCollisionFilterMP1& filter) const {
  return NCollisionMP1::RayStaticIntersection(*mStateManager, pos, dir, length, filter);
}

bool CStateManagerGameLogicMP1::LineOfSightTest(const CVector3f& start, const CVector3f& end,
                                                const TEntityList& nearList,
                                                const CIncludeExcludeCollisionFilterMP1& filter,
                                                const CActorMP1* damagee) const {
  return LineOfSightTestInternal(start, end, filter, nearList, damagee);
}

bool CStateManagerGameLogicMP1::LineOfSightTestInternal(
    const CVector3f& start, const CVector3f& end, const CIncludeExcludeCollisionFilterMP1& filter,
    const TEntityList& nearList, const CActorMP1* damagee) const {
  CVector3f dir = end - start;
  if (!dir.IsNormalizable()) {
    return true;
  }
  const float length = dir.Magnitude();
  dir *= 1.f / length;
  if (!NCollisionMP1::RayStaticLineOfSightTest(*mStateManager, start, dir, length, filter)) {
    return false;
  }
  return NCollisionMP1::RayDynamicLineOfSightTest(*mStateManager, start, dir, length, filter,
                                                  nearList, damagee);
}

bool CStateManagerGameLogicMP1::LineOfSightTest(const CVector3f& start, const CVector3f& end,
                                                const CMaterialFilterMP1& filter,
                                                const CActorMP1* damagee) const {
  CVector3f dir = end - start;
  if (!dir.IsNormalizable()) {
    return true;
  }
  const float length = dir.Magnitude();
  dir *= 1.f / length;
  TEntityList nearList;
  BuildNearList(nearList, start, dir, length, filter, damagee);
  return LineOfSightTestInternal(start, end, CIncludeExcludeCollisionFilterMP1(filter), nearList,
                                 damagee);
}

void CStateManagerGameLogicMP1::SetEntityAreaId(CEntityMP1& entity, TAreaId area) {
  if (entity.GetAreaId() != area) {
    entity.SetAreaId(area);
    entity.OnAreaIdChanged(*mStateManager, area);
  }
}

void CStateManagerGameLogicMP1::CreateStandardGameObjects(CStateManager& mgr) {
  CPlayerMP1GOC::CreateGlobalPlayerGameObject(mgr);
  mCameraManager->CreateCameras(mgr);
}

CFrustumPlanes CStateManagerGameLogicMP1::SetupViewForDraw(const CStateManager& mgr,
                                                           const CAABox2i&) const {
  const CDisplayManager* const display = mgr.DisplayManager();
  const CGameCamera* const camera = display->GetCameraForVisibility(mgr);
  const CTransform4f& xf = camera->GetTransform();
  const float aspect = display->GetAspectRatioForVisibility(mgr);
  const float nearZ = camera->GetClipNear();
  const float farZ = camera->GetClipFar();
  mRenderer->SetCameraToWorldTransform(xf);
  const CFrustumPlanes frustum = CFrustumPlanes::BuildPerspectiveFromFOV(
      xf, camera->GetVerticalFOV(), aspect, nearZ, farZ, CFrustumPlanes::TPlaneMask(uchar(0xff)));
  mFluidPlaneManager->StartFrame(false);
  return frustum;
}

void CStateManagerGameLogicMP1::DrawDebugStuff() const {}

void CStateManagerGameLogicMP1::RenderCamerasAndAreaLights() const {
  mCameraManager->Render(*mStateManager);
  for (int i = 0; i < kCFS_Max; ++i) {
    mCameraFilterPasses[i].Draw(*mStateManager, 2);
  }
}

void CStateManagerGameLogicMP1::DrawE3DeathEffect() const {
  typedef NCameraFilterMP1::CCameraBlurPass CCameraBlurPass;
  typedef NCameraFilterMP1::CCameraFilterPass CCameraFilterPass;
  const float deathTime = mPlayer->GetDeathTime();
  if (deathTime > 0.f) {
    if (mPlayer->GetMorphballTransitionState() != CPlayerMP1::kMS_Unmorphed) {
      const float blur = CMath::Clamp(0.f, (deathTime - 1.f) / (gkBallDeathTime - 1.f), 1.f);
      if (blur > 0.f) {
        CCameraBlurPass pass;
        pass.SetBlur(CCameraBlurPass::kBT_HiBlur, blur * 7.f, 0.f);
        pass.Draw(*mStateManager);
      }
    }
    CCameraFilterPass::DrawFilter(
        *mStateManager, 2, *mStreamedGeometry, CCameraFilterPass::kFT_Add,
        CCameraFilterPass::kFS_Fullscreen,
        CColor4f(1.f, 1.f, 1.f, CMath::Clamp(0.f, 1.f - deathTime / (gkBallDeathTime * 0.05f), 1.f)),
        rstl::optional_object< CToken >(), 1.f);
  }
}

void CStateManagerGameLogicMP1::DrawAdditionalFilters() const {
  typedef NCameraFilterMP1::CCameraFilterPass CCameraFilterPass;
  if (mEscapeTimer < 1.f && mEscapeTimer > 0.f && !mCameraManager->IsInCinematicCamera()) {
    CCameraFilterPass::DrawFilter(*mStateManager, 2, *mStreamedGeometry,
                                  CCameraFilterPass::kFT_Add, CCameraFilterPass::kFS_Fullscreen,
                                  CColor4f(1.f, 1.f, 1.f, 1.f - mEscapeTimer),
                                  rstl::optional_object< CToken >(), 1.f);
  }
}

void CStateManagerGameLogicMP1::ApplyDamageDirectly(CStateManager& mgr, TUniqueId damager,
                                                    TUniqueId damagee, TUniqueId radiusSender,
                                                    const CDamageInfoMP1& info, float damage) {
  if (damage <= 0.f) {
    return;
  }
  CEntityMP1* const damagerEntity = ObjectById(damager);
  CEntityMP1* const damageeEntity = ObjectById(damagee);
  const CActorMP1* const sender = TCastToPtr< CActorMP1 >(damagerEntity);
  CActorMP1* const actor = TCastToPtr< CActorMP1 >(damageeEntity);
  const CPlayerMP1* const player = TCastToPtr< CPlayerMP1 >(damageeEntity);
  if (actor == nullptr) {
    return;
  }
  if (player != nullptr) {
    if (mCameraManager->IsInCinematicCamera()) {
      return;
    }
    if (info.GetWeaponMode().GetType() == kWT_Phazon &&
        gpGameState->PlayerState()->HasPowerUp(CPlayerStateMP1::kIT_PhazonSuit)) {
      return;
    }
  }

  if (actor->HealthInfo(*mStateManager) != nullptr) {
    CVector3f pos(0.f, 0.f, 0.f);
    CVector3f dir(-1.f, 0.f, 0.f);
    const CDamageVulnerabilityMP1* vulnerability;
    if (sender != nullptr) {
      pos = sender->GetTransform().GetColumn(3);
      dir = sender->GetTransform().GetColumn(2);
    }
    if (sender != nullptr || player != nullptr) {
      vulnerability = actor->GetDamageVulnerability(damager, pos, dir, info);
    } else {
      vulnerability = actor->GetDamageVulnerability();
    }
    CVector3f toActor = actor->GetTransform().GetColumn(3) - pos;
    if (toActor.IsNormalizable()) {
      toActor = toActor.AsNormalized();
    } else {
      toActor = actor->GetTransform().GetColumn(2);
    }

    ApplyLocalDamage(pos, dir, *actor, damage, info, radiusSender, true);
    actor->SendScriptMsgs(kSS_Damage, *mStateManager, kSM_None);
    if (!actor->IsInGraveyard()) {
      actor->AcceptScriptMsg(kSM_Damage, damager, *mStateManager);
    }
    actor->NotifyDamageEvent(*mStateManager, damager, radiusSender, info, damage, true, pos,
                             toActor);

    CVector3f knockBack(0.f, 0.f, 0.f);
    CVector3f shotFrom(0.f, -1.f, 0.f);
    if (sender != nullptr && info.GetKnockBackPower(*vulnerability, 0.f) > 0.f) {
      const CVector3f from = sender->GetTransform().GetColumn(3);
      knockBack = actor->GetTransform().GetColumn(3) - from;
      shotFrom = sender->GetTransform().GetColumn(2);
    }
    actor->Set_x1c4(shotFrom);
    ApplyKnockBack(mgr, *actor, info, *vulnerability, knockBack, 0.f);
  }

  CWallCrawlerSwarmMP1* const swarm = TCastToPtr< CWallCrawlerSwarmMP1 >(damageeEntity);
  if (sender != nullptr && swarm != nullptr) {
    swarm->ApplyRadiusDamage(sender->GetTransform().GetColumn(3), info, *mStateManager);
  }
}

bool CStateManagerGameLogicMP1::ApplyLocalDamage(const CVector3f& pos, const CVector3f& dir,
                                                 CActorMP1& damagee, float damage,
                                                 const CDamageInfoMP1& info, TUniqueId sender,
                                                 bool x) {
#ifdef REPRIMED
  CHealthInfoMP1* health = damagee.HealthInfo(*mStateManager);
  if (health != nullptr && TCastToPtr< CPlayerMP1 >(damagee) != nullptr) {
    health = reprimed_player_hit(health);
  }
#else
  CHealthInfoMP1* const health = damagee.HealthInfo(*mStateManager);
#endif
  if (damage < 0.f || health == nullptr) {
    return false;
  }
  const float oldHP = health->GetHP();
  if (oldHP <= 0.f) {
    return true;
  }
  CPlayerMP1* const player = TCastToPtr< CPlayerMP1 >(damagee);
  CAiMP1* ai = TCastToPtr< CPatternedMP1 >(damagee);
  if (ai == nullptr) {
    ai = TCastToPtr< CDestroyableRockMP1 >(damagee);
  }
  if (player != nullptr) {
    if (mCameraManager->IsInCinematicCamera()) {
      return false;
    }
    if (info.GetWeaponMode().GetType() == kWT_Phazon &&
        gpGameState->PlayerState()->HasPowerUp(CPlayerStateMP1::kIT_PhazonSuit)) {
      return false;
    }
    damage *= gpGameState->GetDamageMultiplier();
    float reduction = gpGameState->PlayerState()->HasPowerUp(CPlayerStateMP1::kIT_VariaSuit)
                          ? gpTweakPlayer->GetVariaDamageReduction()
                          : 0.f;
    if (gpGameState->PlayerState()->HasPowerUp(CPlayerStateMP1::kIT_GravitySuit)) {
      reduction = CMath::FastMax(reduction, gpTweakPlayer->GetGravityDamageReduction());
    }
    if (gpGameState->PlayerState()->HasPowerUp(CPlayerStateMP1::kIT_PhazonSuit)) {
      reduction = CMath::FastMax(reduction, gpTweakPlayer->GetPhazonDamageReduction());
    }
    damage -= damage * reduction;
  }

  const float newHP = oldHP - damage;
  const bool significant = !(close_enough(newHP, oldHP));
  health->SetHP(newHP);
  if (player != nullptr) {
    EWeaponType type = info.GetWeaponMode().GetType();
    if (type == kWT_Phazon && TCastToPtr< CFlyingPirateMP1 >(ObjectById(sender)) != nullptr) {
      type = kWT_AI;
    }
    player->TakeDamage(significant, pos, damage, type, info, *mStateManager, x);
    if (newHP <= 0.f) {
      gpGameState->PlayerState()->Kill(*mStateManager);
    }
  } else if (ai != nullptr) {
    if (significant) {
      ai->TakeDamage(dir, damage);
    }
    if (newHP <= 0.f) {
      ai->Death(*mStateManager, dir, kSS_DeathRattle);
    }
  }
  return significant;
}

void CStateManagerGameLogicMP1::ApplyKnockBack(CStateManager& mgr, CActorMP1& actor,
                                               const CDamageInfoMP1& info,
                                               const CDamageVulnerabilityMP1& vulnerability,
                                               const CVector3f& dir, float dampen) {
  if (vulnerability.GetVulnerability(info.GetWeaponMode(), CDamageVulnerabilityMP1::kRD_No) ==
      kVN_Deflect) {
    return;
  }
  const CHealthInfoMP1* const health = actor.HealthInfo(*mStateManager);
  if (health == nullptr) {
    return;
  }
  const float resistance = health->GetKnockBackResistance();
  float force = (1.f - dampen) * info.GetKnockBackPower();
  CPlayerMP1* const player = TCastToPtr< CPlayerMP1 >(actor);
  CPatternedMP1* const patterned = TCastToPtr< CPatternedMP1 >(actor);
  if (player != nullptr) {
    if (info.GetDamage() == 0.f && info.GetWeaponMode().GetType() == kWT_AI &&
        player->GetOrbitState() != CPlayerMP1::kOS_NoOrbit &&
        player->GetPlayerMovementState() == NPlayer::kMS_OnGround) {
      force *= 0.1f;
    }
    // The last one isn't used; what the game passes can't be seen.
    ApplyPlayerKnockBackForce(mgr, *player, dir, force, resistance);
  } else if (patterned != nullptr) {
    patterned->KnockBack(dir, *mStateManager, info, force, dampen == 0.f, false);
  } else if (force > resistance && health->GetHP() <= 0.f) {
    if (CPhysicsActorMP1* const physics = TCastToPtr< CPhysicsActorMP1 >(actor)) {
      const CVector3f impulse = dir * ((force - resistance) * physics->GetMass(mgr) * 1.5f);
      if (physics->GetMaterialList().HasMaterial(kMT_Solid) &&
          !physics->GetMaterialList().HasMaterial(kMT_Immovable)) {
        physics->ApplyImpulseWR(mgr, impulse, CAxisAngle::ZeroRotation());
      }
    }
  }
}

void CStateManagerGameLogicMP1::ApplyDamage(CStateManager& mgr, TUniqueId damager,
                                            TUniqueId damagee, TUniqueId radiusSender,
                                            const CDamageInfoMP1& info,
                                            const CMaterialFilterMP1& filter,
                                            const CVector3f& knockback,
                                            const rstl::optional_object< CVector3f >& position,
                                            bool x) {
  CEntityMP1* const damagerEntity = ObjectById(damager);
  CEntityMP1* const damageeEntity = ObjectById(damagee);
  const CActorMP1* const sender = TCastToPtr< CActorMP1 >(damagerEntity);
  CActorMP1* const actor = TCastToPtr< CActorMP1 >(damageeEntity);
  const CPlayerMP1* const player = TCastToPtr< CPlayerMP1 >(damageeEntity);
  if (actor == nullptr) {
    return;
  }

  if (const CHealthInfoMP1* const health = actor->HealthInfo(*mStateManager)) {
    CVector3f pos(0.f, 0.f, 0.f);
    CVector3f dir(-1.f, 0.f, 0.f);
    const float hp = health->GetHP();
    if (position.valid()) {
      pos = *position;
    } else if (sender != nullptr) {
      pos = sender->GetTransform().GetColumn(3);
    }
    if (sender != nullptr) {
      dir = sender->GetTransform().GetColumn(2);
    }
    const CDamageVulnerabilityMP1* const vulnerability =
        sender != nullptr || player != nullptr
            ? actor->GetDamageVulnerability(damager, pos, dir, info)
            : actor->GetDamageVulnerability();
    CVector3f toActor = actor->GetTransform().GetColumn(3) - pos;
    if (toActor.IsNormalizable()) {
      toActor = toActor.AsNormalized();
    } else {
      toActor = actor->GetTransform().GetColumn(2);
    }

    if (info.GetWeaponMode().GetType() == kWT_None ||
        vulnerability->WeaponHurts(info.GetWeaponMode(), CDamageVulnerabilityMP1::kRD_No)) {
      const float damage = info.GetDamage(*vulnerability);
      if (damage > 0.f) {
        ApplyLocalDamage(pos, dir, *actor, damage, info, radiusSender, x);
      }
      actor->SendScriptMsgs(kSS_Damage, *mStateManager, kSM_None);
      if (!actor->IsInGraveyard()) {
        actor->AcceptScriptMsg(kSM_Damage, damager, *mStateManager);
      }
      actor->NotifyDamageEvent(*mStateManager, damager, radiusSender, info, damage, true, pos,
                               toActor);
    } else {
      actor->SendScriptMsgs(kSS_InvulnDamage, *mStateManager, kSM_None);
      if (!actor->IsInGraveyard()) {
        actor->AcceptScriptMsg(kSM_InvulnDamage, damager, *mStateManager);
      }
      actor->NotifyDamageEvent(*mStateManager, damager, radiusSender, info, 0.f, false, pos,
                               toActor);
    }

    if (hp > 0.f && sender != nullptr && info.GetKnockBackPower() > 0.f) {
      const CVector3f from = sender->GetTransform().GetColumn(3);
      const CVector3f delta = actor->GetTransform().GetColumn(3) - from;
      const bool isZero =
          knockback.GetX() == 0.f && knockback.GetY() == 0.f && knockback.GetZ() == 0.f;
      const CVector3f& away = isZero ? delta : knockback;
      ApplyKnockBack(mgr, *actor, info, *vulnerability,
                     CVector3f(away.GetX(), 0.0001f, away.GetZ()).AsNormalized(), 0.f);
    }
  }

  if (sender != nullptr && info.GetRadius() > 0.f) {
    ProcessRadiusDamage(mgr, *sender, *actor, radiusSender, info, filter);
  }
  CWallCrawlerSwarmMP1* const swarm = TCastToPtr< CWallCrawlerSwarmMP1 >(damageeEntity);
  if (sender != nullptr && swarm != nullptr) {
    swarm->ApplyRadiusDamage(sender->GetTransform().GetColumn(3), info, *mStateManager);
  }
}

void CStateManagerGameLogicMP1::ProcessRadiusDamage(CStateManager& mgr, const CActorMP1& damager,
                                                    CActorMP1& damagee, TUniqueId sender,
                                                    const CDamageInfoMP1& info,
                                                    const CMaterialFilterMP1& filter) {
  const CMaterialFilterMP1 nearFilter = filter;
  const float radius = info.GetRadius();
  const TUniqueId damagerId = damager.GetUniqueId();
  const TUniqueId damageeId = damagee.GetUniqueId();
  const CVector3f pos = damager.GetTransform().GetColumn(3);
  const CVector3f extent(radius, radius, radius);
  const CAABox box(pos - extent, pos + extent);
  TEntityList nearList;
  mSortedListManager->BuildNearList(nearList, box, nearFilter, nullptr);
  for (TEntityList::const_iterator it = nearList.begin(); it != nearList.end(); ++it) {
    CActorMP1* const actor = TCastToPtr< CActorMP1 >(ObjectById(*it));
    if (actor == nullptr || actor->GetUniqueId() == damageeId ||
        actor->GetUniqueId() == damagerId || actor->GetUniqueId() == sender) {
      continue;
    }
    TestBombHittingWater(damager, pos, *actor);
    if (CanDamage(pos, *actor, nearList)) {
      ApplyRadiusDamage(mgr, damager, pos, sender, *actor, info);
    }
  }
}

void CStateManagerGameLogicMP1::ApplyDamageToWorld(CStateManager& mgr, TUniqueId sender,
                                                   const CActorMP1& actor, const CVector3f& pos,
                                                   const CDamageInfoMP1& info,
                                                   const CMaterialFilterMP1& filter) {
  const CMaterialFilterMP1 nearFilter = filter;
  const float radius = info.GetRadius();
  const CVector3f extent(radius, radius, radius);
  const CAABox box(pos - extent, pos + extent);
  const CWeaponMP1* const weapon = TCastToConstPtr< CWeaponMP1 >(&actor);
  const bool bomb = weapon != nullptr && (weapon->HasAttrib(CWeaponMP1::kPA_Bombs) ||
                                          weapon->HasAttrib(CWeaponMP1::kPA_PowerBombs));
  TEntityList nearList;
  mSortedListManager->BuildNearList(nearList, box, nearFilter, &actor);
  for (const TUniqueId* it = nearList.begin(); it != nearList.end(); ++it) {
    const TUniqueId& id = *it;
    CActorMP1* const damagee = TCastToPtr< CActorMP1 >(ObjectById(id));
    CPlayerMP1* const player = TCastToPtr< CPlayerMP1 >(damagee);
    CWallCrawlerSwarmMP1* const swarm = TCastToPtr< CWallCrawlerSwarmMP1 >(ObjectById(id));
    CSnakeWeedSwarmMP1* const weed = TCastToPtr< CSnakeWeedSwarmMP1 >(ObjectById(id));
    if (bomb && player != nullptr) {
      if (player->GetFrozenState()) {
        gpGameState->SystemState().IncNumFreezeInstructionsPrintedMorphBall();
        CSamusHudMP1::ClearHudMemo();
        player->BreakFrozenState(*mStateManager);
      } else if (weapon->HasAttrib(CWeaponMP1::kPA_Bombs)) {
        // The bit isn't one of the GameCube game's.
        player->BombJump(pos, *mStateManager, (weapon->GetAttribField() & (1 << 18)) != 0);
      }
    } else if (damagee != nullptr && damagee->GetUniqueId() != sender) {
      TestBombHittingWater(actor, pos, *damagee);
      if (CanDamage(pos, *damagee, nearList)) {
        ApplyRadiusDamage(mgr, actor, pos, sender, *damagee, info);
      }
    }
    if (swarm != nullptr) {
      swarm->ApplyRadiusDamage(pos, info, *mStateManager);
    }
    if (weed != nullptr) {
      weed->ApplyRadiusDamage(pos, info, *mStateManager);
    }
  }
}

void CStateManagerGameLogicMP1::TestBombHittingWater(const CActorMP1& bomb, const CVector3f& pos,
                                                     CActorMP1& waterActor) {
  // A bomb's, then a power bomb's.
  static const float skDepths[2] = {2.f, 4.f};
  static const float skHeights[2] = {1.f, 2.f};
  static const float skRipplesBelow[2] = {0.75f, 1.f};
  static const float skRipplesAbove[2] = {0.65f, 0.75f};

  const CWeaponMP1* const weapon = TCastToConstPtr< CWeaponMP1 >(bomb);
  if (weapon == nullptr) {
    return;
  }
  const int attributes = weapon->GetAttribField();
  if ((attributes & (CWeaponMP1::kPA_Bombs | CWeaponMP1::kPA_PowerBombs)) == 0) {
    return;
  }
  CScriptWaterMP1* const water = TCastToPtr< CScriptWaterMP1 >(waterActor);
  if (water == nullptr) {
    return;
  }
  const bool powerBomb = (attributes & CWeaponMP1::kPA_PowerBombs) != 0;
  const CVector3f surface(pos.GetX(), water->GetTriggerBoundsWR().GetMaxPoint().GetY(),
                          pos.GetZ());
  const float height = CVector3f::Dot(CVector3f::skUpVector, pos) -
                       water->GetTriggerBoundsWR().GetMaxPoint().GetY();
  const float maxDepth = skDepths[powerBomb];
  if (maxDepth >= -height && height < 0.f) {
    const float closeness = height / maxDepth + 1.f;
    if (mFluidPlaneManager->GetLastRippleDeltaTime(bomb.GetUniqueId()) >= 0.15f) {
      const float ripple = skRipplesBelow[powerBomb];
      float scale = ripple * 0.6f + ripple * 0.4f * CMath::FastSinR(closeness * (2.f * CMath::skPi) * 0.25f);
      scale *= powerBomb ? water->Get_x588() : 1.f;
      water->FluidPlane().CreateRipple(bomb.GetUniqueId(), surface, scale, *water, *mStateManager);
    }
    if (!powerBomb) {
      mFluidPlaneManager->CreateSplash(bomb.GetUniqueId(), *mStateManager, *water, surface,
                                       closeness, true, true);
    }
  } else {
    const float maxHeight = skHeights[powerBomb];
    if (height > 0.f && height < maxHeight) {
      const CRayCastResultMP1 hit = NCollisionMP1::RayStaticIntersection(
          *mStateManager, pos, CVector3f(-0.f, -1.f, 0.f), height, skAnythingFilter);
      if (!hit.IsValid() &&
          mFluidPlaneManager->GetLastRippleDeltaTime(bomb.GetUniqueId()) >= 0.15f) {
        const float ripple = skRipplesAbove[powerBomb];
        const float scale =
            ripple * 0.6f +
            ripple * 0.4f * CMath::FastSinR(height / maxHeight * (2.f * CMath::skPi) * 0.25f);
        water->FluidPlane().CreateRipple(bomb.GetUniqueId(), surface, scale, *water,
                                         *mStateManager);
      }
    }
  }
}

bool CStateManagerGameLogicMP1::CanDamage(const CVector3f& pos, const CActorMP1& damagee,
                                          TEntityList& nearList) {
  if (damagee.GetHealthInfo(*mStateManager) == nullptr || damagee.RS14_ForceFailCanDamageTest()) {
    return false;
  }
  const rstl::optional_object< CAABox > bounds = damagee.GetTouchBounds();
  if (!bounds.valid()) {
    return false;
  }
  const CVector3f center = bounds->GetCenterPoint();
  CVector3f dir = center - pos;
  if (!dir.IsNormalizable()) {
    return true;
  }
  const float length = dir.NormalizeWithMagnitude();
  if (LineOfSightTestInternal(pos, center, skBlastFilter, nearList, &damagee)) {
    return true;
  }
  const CFixedLengthRay ray(pos, CUnitVector3f(dir.GetX(), dir.GetY(), dir.GetZ()), length);
  if (!CanDamageStaticTest(ray, skBlastFilter)) {
    return false;
  }
  CUnitVector3f normal(0.f, 1.f, 0.f);
  float distance = 0.f;
  if (NCollisionRayCast::AABox(ray, *bounds, normal, distance) < NCollisionRayCast::kRR_Hit) {
    return true;
  }
  return NCollisionMP1::RayDynamicLineOfSightTest(*mStateManager, pos, dir, distance,
                                                  skBlastFilter, nearList, &damagee);
}

void CStateManagerGameLogicMP1::ApplyRadiusDamage(CStateManager& mgr, const CActorMP1& damager,
                                                  const CVector3f& pos, TUniqueId sender,
                                                  CActorMP1& damagee,
                                                  const CDamageInfoMP1& info) {
  CVector3f delta = damagee.GetTransform().GetColumn(3) - pos;
  if (!(delta.MagSquared() < info.GetRadius() * info.GetRadius())) {
    const rstl::optional_object< CAABox > bounds = damagee.GetTouchBounds();
    if (!bounds.valid()) {
      return;
    }
    if (!NCollisionBoolean::Sphere_AABox(CSphere(pos, info.GetRadius()),
                                         *damagee.GetTouchBounds())) {
      return;
    }
  }

  bool hasDirection = false;
  float dampen = 0.f;
  if (info.GetRadius() > 1.1920929e-07f) {
    dampen = delta.Magnitude() / info.GetRadius();
    if (dampen > 0.f) {
      delta.Normalize();
      hasDirection = true;
    }
  }
  const CHealthInfoMP1* const health = damagee.HealthInfo(*mStateManager);
  const bool alive = health != nullptr && health->GetHP() > 0.f;
  const CDamageVulnerabilityMP1* const vulnerability =
      hasDirection ? damagee.GetDamageVulnerability(damager.GetUniqueId(), pos, delta, info)
                   : damagee.GetDamageVulnerability();
  if (vulnerability->WeaponHurts(info.GetWeaponMode(), CDamageVulnerabilityMP1::kRD_Yes)) {
    const float damage = info.GetRadiusDamage(*vulnerability);
    if (damage > 0.f) {
      ApplyLocalDamage(pos, delta, damagee, damage, info, sender, true);
    }
    damagee.SendScriptMsgs(kSS_Damage, *mStateManager, kSM_None);
    if (!damagee.IsInGraveyard()) {
      damagee.AcceptScriptMsg(kSM_Damage, damager.GetUniqueId(), *mStateManager);
    }
    damagee.NotifyDamageEvent(*mStateManager, damager.GetUniqueId(), sender, info, damage, true,
                              pos, delta);
  } else {
    damagee.SendScriptMsgs(kSS_InvulnDamage, *mStateManager, kSM_None);
    if (!damagee.IsInGraveyard()) {
      damagee.AcceptScriptMsg(kSM_InvulnDamage, damager.GetUniqueId(), *mStateManager);
    }
    damagee.NotifyDamageEvent(*mStateManager, damager.GetUniqueId(), sender, info, 0.f, false, pos,
                              delta);
  }

  if (alive && info.GetKnockBackPower() > 0.f) {
    const CVector3f from = damager.GetTransform().GetColumn(3);
    const CVector3f away = damagee.GetTransform().GetColumn(3) - from;
    ApplyKnockBack(mgr, damagee, info, *vulnerability,
                   CVector3f(away.GetX(), 0.0001f, away.GetZ()).AsNormalized(), dampen);
  }
}

void CStateManagerGameLogicMP1::InformListeners(const CVector3f& pos, EListenNoiseType type) {
  for (TMP1ObjectIterator< TListeningAiMP1List > it(GameObjectSmallList(kGOL_ListeningAi));
       IMP1EntityBaseGOC* const object = it.Next();) {
    CPatternedMP1* const patterned = TCastToPtr< CPatternedMP1 >(*object->EntityMP1());
    if (patterned == nullptr || !patterned->GetActive()) {
      continue;
    }
    if (AreaGameLogic(patterned->GetAreaId())->GetOcclusionState() != NGameAreaMP1::kOS_Occluded) {
      patterned->Listen(pos, type);
    }
  }
}

rstl::ncrc_ptr< CAreaGameLogicMP1 >
CStateManagerGameLogicMP1::AreaGameLogic(const TAreaId& area) const {
  const rstl::ncrc_ptr< CGameArea > gameArea = mStateManager->AreaManager()->Area(area);
  if (gameArea.get() == nullptr) {
    return rstl::ncrc_ptr< CAreaGameLogicMP1 >();
  }
  return gameArea->GameLogicMP1();
}

void CStateManagerGameLogicMP1::DoCollisionResponse(CStateManager& mgr,
                                                    const CCollisionResponseData& data,
                                                    const CRayCastResultMP1& hit, TUniqueId id,
                                                    const CDamageInfoMP1& info, bool a, bool b) {
  if (!hit.IsValid()) {
    return;
  }
  CTransform4f xf = CTransform4f::LookAt(CVector3f::skZeroVector, hit.GetPlane().GetNormal(),
                                         CVector3f::skUpVector, 1.9073486e-06f);
  xf.SetTranslation(hit.GetPoint());
  EWeaponCollisionResponseTypes type;
  if (id == kInvalidUniqueId) {
    type = CCollisionResponseData::GetWorldCollisionResponseType(
        CMaterialListMP1::BitPosition(hit.GetMaterial().GetValue() & 0xe3fffe)); // what it is made of
  } else if (CActorMP1* const actor = TCastToPtr< CActorMP1 >(ObjectById(id))) {
    type = actor->GetCollisionResponseType(mgr, hit.GetPoint(), hit.GetPlane().GetNormal(),
                                           info.GetWeaponMode(), 0);
  } else {
    type = kWCR_Default;
  }

  const rstl::optional_object< TLockedToken< CGenDescription > > particle =
      data.GetParticleDescription(type);
  if (particle.valid()) {
    CExplosionMP1GOC::CreateExplosionGameObject(
        *mStateManager, *particle, *mPlayer->GetOwnerGOC()->EntityGOC()->GetArea(),
        rstl::string_l("Proj col resp"), xf, (a ? 2 : 0) | (b ? 0 : 1), CVector3f(1.f, 1.f, 1.f),
        skWhite);
  }
  const rstl::optional_object< TLockedToken< CAudioSoundEffect > > sound =
      data.GetSoundEffect(type);
  if (sound.valid()) {
    NMP1AudioUtils::C3DEmitterParmData parms(data.GetAudibleRange(), data.GetAudibleFallOff(), 1,
                                             NMP1AudioUtils::CAudioSys::kMaxVolume, 20);
    parms.mTransform.SetTranslation(hit.GetPoint());
    NMP1AudioUtils::CSfxManager::AddEmitter(sound, parms, true, false, 127, 0);
  }
}

rstl::ncrc_ptr< const CAreaGameLogicMP1 >
CStateManagerGameLogicMP1::GetAreaGameLogic(const TAreaId& area) const {
  const rstl::ncrc_ptr< const CGameArea > gameArea = mStateManager->AreaManager()->GetArea(area);
  if (gameArea.get() == nullptr) {
    return rstl::ncrc_ptr< const CAreaGameLogicMP1 >();
  }
  return gameArea->GameLogicMP1();
}

void CStateManagerGameLogicMP1::SetMessageAfterScreenCounter(uint frames, uint message, float time,
                                                             const CObjectId& id) {
  mHudMessageFrames = frames;
  xbec_ = message;
  xbf0_ = time;
  xbf4_ = id;
}

float CStateManagerGameLogicMP1::AdjustFogVolumeHeight(float height) const {
  if (gpGameState->PlayerState()->GetActiveVisor(*mStateManager) == CPlayerStateMP1::kPV_Scan) {
    return (1.f - gpGameState->PlayerState()->GetVisorTransitionFactor()) * height;
  }
  return height;
}

bool CStateManagerGameLogicMP1::IsAreaFullyLoaded(const TAreaId& area) const {
  const rstl::ncrc_ptr< const CGameArea > gameArea = mStateManager->AreaManager()->GetArea(area);
  return gameArea.get() != nullptr && gameArea->IsFullyLoaded();
}

rstl::ncrc_ptr< const CAreaGameLogicMP1 >
CStateManagerGameLogicMP1::GetAreaGameLogic(const CObjectId& asset) const {
  const rstl::ncrc_ptr< const CGameArea > gameArea =
      mStateManager->AreaManager()->GetLoadedAreaByAssetId(asset);
  if (gameArea.get() == nullptr) {
    return rstl::ncrc_ptr< const CAreaGameLogicMP1 >();
  }
  return gameArea->GameLogicMP1();
}

TAreaId CStateManagerGameLogicMP1::GetAreaIdFromWe2AssetId(const CStateManager& mgr,
                                                           CObjectId asset) const {
  if (asset != gkInvalidAssetId) {
    const CGameAreaManager::TAreas& areas = mgr.AreaManager()->GetLoadedAreas();
    for (const rstl::ncrc_ptr< CGameArea >& area : areas) {
      const rstl::ncrc_ptr< CAreaGameLogicMP1 > logic = area->GameLogicMP1();
      if (logic->GetWe2AssetId() == asset) {
        return area->GetId();
      }
    }
  }
  return TAreaId(uint(-1));
}

bool CStateManagerGameLogicMP1::CanDamageStaticTest(
    const CFixedLengthRay& ray, const CIncludeExcludeCollisionFilterMP1& filter) {
  // Four rays around the one given; one that gets through is enough.
  const CVector3f& dir = ray.GetDirection();
  const CVector3f side =
      CVector3f::Cross(dir, CVector3f(dir.GetZ(), dir.GetX(), dir.GetY())).AsNormalized();
  const float offset = 0.35355338f;
  const CVector3f up = CVector3f::Cross(dir, side) * offset;
  const CVector3f right = side * offset;
  const CVector3f start = ray.GetStart() - dir * offset;
  return NCollisionMP1::RayStaticLineOfSightTest(*mStateManager, start - right + up, dir,
                                                 ray.GetLength(), filter) ||
         NCollisionMP1::RayStaticLineOfSightTest(*mStateManager, start + right + up, dir,
                                                 ray.GetLength(), filter) ||
         NCollisionMP1::RayStaticLineOfSightTest(*mStateManager, start - right - up, dir,
                                                 ray.GetLength(), filter) ||
         NCollisionMP1::RayStaticLineOfSightTest(*mStateManager, start + right - up, dir,
                                                 ray.GetLength(), filter);
}

void CStateManagerGameLogicMP1::ApplyPlayerKnockBackForce(CStateManager& mgr, CPlayerMP1& player,
                                                          const CVector3f& dir, float force,
                                                          float) {
  if (player.GetMaterialList().HasMaterial(kMT_Immovable)) {
    return;
  }
  const bool morphed = player.GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed;
  if (morphed) {
    force *= 500.f;
  } else {
    force *= 1000.f;
    if (player.GetSurfaceRestraint() != CPlayerMP1::kSR_Normal &&
        player.GetOrbitState() == CPlayerMP1::kOS_NoOrbit) {
      force /= 7.f;
    }
  }
  const float maxSpeed =
      rstl::max_val(player.GetVelocityWR(mgr).Magnitude(), morphed ? 35.f : 70.f);
  const float angle = CVector3f::GetAngleDiff(dir, -player.GetVelocityWR(mgr));
  player.ApplyImpulseWR(mgr, dir * (force * (angle * -0.5f / CMath::skPi + 1.f)),
                        CAxisAngle::ZeroRotation());
  const CVector3f velocity = player.CalculateNextFrameVelocityWR(mgr);
  const float speed = velocity.Magnitude();
  if (speed > maxSpeed && velocity.IsNormalizable()) {
    const CVector3f back = (speed - maxSpeed) * -velocity.AsNormalized();
    player.ApplyImpulseWR(mgr, player.GetMass(mgr) * back, CAxisAngle::ZeroRotation());
  }
  player.UseCollisionImpulses(mgr);
  player.SetAccelerationChangeTimer(0.25f);
}

bool CStateManagerGameLogicMP1::IsAi(const CEntityMP1* entity) const {
  return TCastToConstPtr< CPatternedMP1 >(entity) != nullptr ||
         TCastToConstPtr< CWallCrawlerSwarmMP1 >(entity) != nullptr ||
         TCastToConstPtr< CScriptGunTurretMP1 >(entity) != nullptr;
}

bool CStateManagerGameLogicMP1::ShouldUpdateAi(CStateManager&,
                                               const IMP1EntityBaseGOC& entity) const {
  if (mAiStopped) {
    return false;
  }
  const rstl::ncrc_ptr< const CAreaGameLogicMP1 > logic =
      entity.EntityGOC()->GetArea()->GameLogicMP1();
  return logic.get() == nullptr || !(logic->GetOcclusionTime() > 5.f);
}

rstl::single_ptr< ISlot > CStateManagerGameLogicMP1::ConnectPostThink(
    const TFunctorR< void, const float, CStateManager& >& callback) {
  return mPostThink.Connect(callback);
}

const CActorMP1* CStateManagerGameLogicMP1::GetPlayerPhysicsActor() const { return mPlayer; }

CActorMP1* CStateManagerGameLogicMP1::PlayerPhysicsActor() { return mPlayer; }

const CActorMP1* CStateManagerGameLogicMP1::GetPlayerActor() const { return mPlayer; }

CActorMP1* CStateManagerGameLogicMP1::PlayerActor() { return mPlayer; }

void CStateManagerGameLogicMP1::RecursiveDrawTree(TUniqueId id) const {
  const CActorMP1* const actor = TCastToConstPtr< CActorMP1 >(GetObjectById(id));
  if (actor == nullptr || uint(actor->GetDrawnToken()) == mObjectDrawToken) {
    return;
  }
  if (actor->GetDrawParent() != kInvalidUniqueId) {
    RecursiveDrawTree(actor->GetDrawParent());
  }
  if (uint(actor->GetAddedToken()) == mObjectDrawToken) {
    actor->Render(*mStateManager);
  }
  actor->SetAddedToken(0);
  actor->SetDrawnToken(mObjectDrawToken);
}

bool CStateManagerGameLogicMP1::RenderLast(const TUniqueId& id) {
  if (mContainer->mRenderLast.size() == mContainer->mRenderLast.capacity()) {
    return false;
  }
  mContainer->mRenderLast.push_back(id);
  return true;
}

bool CStateManagerGameLogicMP1::RenderFirstSorted(const TUniqueId& id) {
  if (mContainer->mRenderFirstSorted.size() == mContainer->mRenderFirstSorted.capacity()) {
    return false;
  }
  mContainer->mRenderFirstSorted.push_back(id);
  return true;
}

bool CStateManagerGameLogicMP1::RenderLastAfterCameraFilters(const TUniqueId& id) {
  if (mContainer->mRenderLastAfterCameraFilters.size() ==
      mContainer->mRenderLastAfterCameraFilters.capacity()) {
    return false;
  }
  mContainer->mRenderLastAfterCameraFilters.push_back(id);
  return true;
}

CPlayerStateMP1* CStateManagerGameLogicMP1::PlayerState() { return gpGameState->PlayerState().get(); }

bool CStateManagerGameLogicMP1::IsHudMessageActive() const {
  return mPauseHudMessage != 0 || xbec_ != 0;
}

uint CStateManagerGameLogicMP1::GetGameLogicType() const {
  return CFourCC('M', 'P', 'R', '1').GetValue();
}

bool CStateManagerGameLogicMP1::IsFullyInitialized() const { return mInitPhase == kIP_Done; }

bool CStateManagerGameLogicMP1::RequiresLegacyGraveyard() { return false; }

bool CStateManagerGameLogicMP1::IsPaused() const { return mDesiredPauseScreen != kPS_InGame; }
