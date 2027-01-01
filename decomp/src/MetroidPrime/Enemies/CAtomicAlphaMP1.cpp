#include "MetroidPrime/Enemies/CAtomicAlphaMP1.hpp"

#include "Collision/CCollisionInfoListMP1.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Graphics/CModelSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/NBakedLighting.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateInfoMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CModelSceneNodeProxyMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CWorldMP1.hpp"
#include "MetroidPrime/Enemies/CKnockBackMgrMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchAdapterMP1.hpp"
#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "MetroidPrime/Player/CPlayerGunMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Weapons/CProjectileInfoMP1.hpp"
#include "MetroidPrime/Weapons/CWeaponMP1.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"

CAtomicAlphaMP1::CAtomicAlphaMP1(const CEntityInfoMP1& info, const CTransform4f& xf,
                                 const CModelDataMP1& mData, const CActorParametersMP1& actParms,
                                 const CPatternedInfoMP1& pInfo, CObjectId bombWeapon,
                                 const CDamageInfoMP1& bombDamage, float bombDropDelay,
                                 CObjectId cmdl, float bombReappearDelay, float bombRappearTime,
                                 bool invisible, bool applyBeamAttraction)
: CPatternedMP1(kPA_AtomicAlpha, kFT_Zero, info, xf, mData, pInfo, kMT_Flyer, kCT_One,
                CBodyStateInfoMP1::kBT_Flyer, actParms, CKnockBackMgrMP1::kCS_Medium)
, mInRange(false)
, mInvisible(invisible)
, mApplyBeamAttraction(applyBeamAttraction)
, mBombDropDelay(bombDropDelay)
, mBombReappearDelay(bombReappearDelay)
, mBombRappearTime(bombRappearTime)
, mBombTime(0.f)
, mCurBomb(0)
, mPathFind(nullptr, 3, pInfo.GetPathfindingIndex(), 1.f, 1.f)
, mBombProjectile(bombWeapon, GetOwnerGOC()->EntityGOC()->GetAreaAssetId(), bombDamage)
, mBombModel(cmdl) {
  mBombProjectile.Token().Lock();
  mBombLocators.push_back(SBomb(rstl::string_l("bomb1_LCTR"), pas::kLT_Internal10, 3.4028235e+38f));
  mBombLocators.push_back(SBomb(rstl::string_l("bomb2_LCTR"), pas::kLT_Internal11, 3.4028235e+38f));
  mBombLocators.push_back(SBomb(rstl::string_l("bomb3_LCTR"), pas::kLT_Internal12, 3.4028235e+38f));
  mBombLocators.push_back(SBomb(rstl::string_l("bomb4_LCTR"), pas::kLT_Internal13, 3.4028235e+38f));
  if (Shadow() != nullptr) {
    Shadow()->SetDecalMode(NSimpleShadow::EDecalMode(0));
    Shadow()->SetUserScale(0.55f);
  }
}

CAtomicAlphaMP1::~CAtomicAlphaMP1() {}

void* CAtomicAlphaMP1::TypesMatch(int type) const {
  if (type == kTI_CAtomicAlphaMP1) {
    return const_cast< CAtomicAlphaMP1* >(this);
  }
  return CPatternedMP1::TypesMatch(type);
}

void CAtomicAlphaMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) {
  CPatternedMP1::AcceptScriptMsg(msg, uid, mgr);

  switch (msg) {
  case kSM_Registered:
    BodyCtrl()->Activate(mgr);
    CreateBombRenderProxies(mBombLocators.size());
    mNoXrayModel = false;
    break;
  case kSM_Deleted:
    mBombs.clear();
    break;
  case kSM_SuspendedMove:
    GameLogicMP1(mgr).GetPlayer()->TryToBreakOrbit(GetUniqueId(),
                                                   CPlayerMP1::kOB_ActivateOrbitSource, mgr);
    break;
  case kSM_AddSplashInhabitant:
    if (IsAlive()) {
      mPendingDeath = true;
    }
    break;
  case kSM_InitializedInArea:
    const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->Area(GetAreaId());
    if (area) {
      const rstl::ncrc_ptr< CAreaGameLogicMP1 > logic = area->GameLogicMP1();
      mPathFind.SetArea(logic->GetPathArea());
    }
    TrySetupModernPathFindSearch(mgr);
    break;
  }
}

void CAtomicAlphaMP1::Think(float dt, CStateManager& mgr) {
  CPatternedMP1::Think(dt, mgr);

  if (!GetActive()) {
    return;
  }

  mBombTime += dt;

  for (int i = 0; i < mBombLocators.size(); ++i) {
    mBombLocators[i].mScaleTime += dt;
  }
}

void CAtomicAlphaMP1::CollidedWith(const TUniqueId& id, const CCollisionInfoListMP1& list,
                                   CStateManager& mgr) {
  if (IsAlive()) {
    if (TCastToConstPtr< CPlayerMP1 >(GameLogicMP1(mgr).GetObjectById(id))) {
      if (mCurDamageRemTime <= 0.f) {
        GameLogicMP1(mgr).PlayerState()->StaticInterference().AddSource(GetUniqueId(), 0.5f, 0.25f);

        for (int i = 0; i < mBombLocators.size(); ++i) {
          mBombLocators[i].mScaleTime = 0.f;
        }
      }
    }
  }

  CPatternedMP1::CollidedWith(id, list, mgr);
}

void CAtomicAlphaMP1::Render(const CStateManager& mgr) const {
  const bool xrayActive =
      GameLogicMP1(mgr).GetPlayerState()->GetActiveVisor(mgr) == CPlayerStateMP1::kPV_XRay;
  if (mInvisible && !xrayActive) {
    return;
  }
  CPatternedMP1::Render(mgr);

  const CTransform4f modelScale = CTransform4f::Scale(GetModelData()->GetScale());
  for (int i = 0; i < mBombLocators.size(); ++i) {
    float scale = 1.f;
    if (!close_enough(mBombLocators[i].mScaleTime, 3.4028235e+38f, 0.00001f)) {
      const float grown = CMath::NeonMax(mBombLocators[i].mScaleTime - mBombReappearDelay, 0.f) /
                          mBombReappearDelay;
      scale = rstl::min_val(1.f, grown);
      if (scale <= 0.001f) {
        continue;
      }
    }
    const CTransform4f locatorXf = GetTransform() *
                                   GetScaledLocatorTransform(mBombLocators[i].mLocatorName) *
                                   CTransform4f::Scale(scale);
    mBombs[i]->SetTransform(locatorXf * modelScale);
    mBombs[i]->QueueRenderDefault_Unsorted(*GameLogicMP1(mgr).RenderCommandState(),
                                           CModelFlagsMPT::Normal());
  }
}

void CAtomicAlphaMP1::AddToRenderer(const CFrustumPlanes& frustum, const CStateManager& mgr) const {
  const bool xrayActive =
      GameLogicMP1(mgr).GetPlayerState()->GetActiveVisor(mgr) == CPlayerStateMP1::kPV_XRay;
  if (mInvisible && !xrayActive) {
    return;
  }

  CPatternedMP1::AddToRenderer(frustum, mgr);
}

void CAtomicAlphaMP1::Patrol(CStateManager& mgr, EStateMsg msg, float arg) {
  CPatternedMP1::Patrol(mgr, msg, arg);
  switch (msg) {
  case kStateMsg_Activate:
    mBombTime = 0.f;
    break;
  case kStateMsg_Update:
    if (mInRange) {
      const bool inRoom = GetAreaId() == GameLogicMP1(mgr).GetCurrentAreaId();
      if (mBombTime >= mBombDropDelay) {
        const bool ready = mBombLocators[0].mScaleTime > mBombReappearDelay + mBombRappearTime;
        CBodyControllerMP1* const body = BodyCtrl();
        if (ready && inRoom) {
          body->SetLocomotionType(mBombLocators[mCurBomb].mLocomotionType);
        } else {
          body->SetLocomotionType(pas::kLT_Relaxed);
          if (!inRoom && ready) {
            mBombTime = 0.f;
          }
        }
      } else {
        BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
      }

      if (Leash(mgr, arg)) {
        mInRange = false;
      }
    } else {
      BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
      if (InMaxRange(mgr, arg)) {
        mInRange = true;
      }
    }
    break;
  case kStateMsg_Deactivate:
    mInRange = false;
    break;
  }
}

bool CAtomicAlphaMP1::Leash(CStateManager& mgr, float arg) {
  const CVector3f diff = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
  return diff.MagSquared() > mPlayerLeashRadius * mPlayerLeashRadius &&
         mCurPlayerLeashTime > mPlayerLeashTime;
}

void CAtomicAlphaMP1::DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node,
                                      EUserEventType type, float dt) {

  bool skip = false;
  switch (type) {
  case kUE_Projectile: {
    const CTransform4f lctrXf = GetLctrTransform(node);
    const CVector3f origin = lctrXf.GetTranslation();
    const CTransform4f xf = CTransform4f::LookAt(origin, origin + CVector3f::skDownVector,
                                                 CVector3f::skUpVector, 1.9073486e-06f);
    LaunchProjectile(xf, mgr, 4, CWeaponMP1::kPA_None, false,
                     rstl::optional_object< TLockedToken< CGenDescription > >(),
                     CObjectId::Invalid(), false, CVector3f(1.f, 1.f, 1.f), false);
  }
    mBombTime = 0.f;
    mBombLocators[mCurBomb].mScaleTime = 0.f;
    mCurBomb = (mCurBomb + 1) % mBombLocators.size();
    skip = true;
    break;
  }

  if (!skip) {
    CPatternedMP1::DoUserAnimEvent(mgr, node, type, dt);
  }
}

bool CAtomicAlphaMP1::AggressionCheck(CStateManager& mgr, float arg) {
  const CPlayerGunMP1* gun = GameLogicMP1(mgr).GetPlayer()->GetPlayerGun();
  if (mApplyBeamAttraction) {
    const float factor = gun->GetChargePercentage();
    if (factor > 0.1f) {
      return true;
    }
  }
  return false;
}

void CAtomicAlphaMP1::Attack(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    BodyCtrl()->SetLocomotionType(pas::kLT_Internal8);
    break;
  case kStateMsg_Update: {
    const CVector3f playerEyePos = GameLogicMP1(mgr).GetPlayer()->GetEyePosition();
    CBodyControllerMP1* const body = BodyCtrl();
    const CVector3f seekVec = mSteeringBehaviors.Seek(*this, playerEyePos);
    body->CommandMgr().DeliverCmd(CBCLocomotionCmdMP1(seekVec, CVector3f::skZeroVector, 1.f));
  } break;
  case kStateMsg_Deactivate:
    BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    break;
  }
}

EWeaponCollisionResponseTypes CAtomicAlphaMP1::GetCollisionResponseType(CStateManager& mgr,
                                                                        const CVector3f& p2,
                                                                        const CVector3f& p3,
                                                                        const CWeaponModeMP1& wMode,
                                                                        int attrib) const {
  return GetDamageVulnerability()->WeaponHits(wMode, CDamageVulnerabilityMP1::kRD_No)
             ? kWCR_AtomicAlpha
             : kWCR_AtomicAlphaReflect;
}

CProjectileInfoMP1* CAtomicAlphaMP1::ProjectileInfo() { return &mBombProjectile; }

CPathFindSearchAdapterMP1* CAtomicAlphaMP1::GetSearchPath() { return &mPathFind; }

void CAtomicAlphaMP1::CreateBombRenderProxies(int count) {
  mBombs.reserve(count);
  const CEntityGOC& entity = *GetOwnerGOC()->EntityGOC();
  const CGameArea& area = *entity.GetArea();
  const CObjectId& areaAssetId = entity.GetAreaAssetId();
  const CTransform4f& entityXf = entity.Placement().mTransform;
  const CVector3f& scale = entity.Placement().mScale;
  const float x = scale.GetX();
  const float y = scale.GetY();
  const float z = scale.GetZ();
  const CTransform4f xf(entityXf.Get(0, 0) * x, entityXf.Get(0, 1) * y, entityXf.Get(0, 2) * z,
                        entityXf.Get(0, 3), entityXf.Get(1, 0) * x, entityXf.Get(1, 1) * y,
                        entityXf.Get(1, 2) * z, entityXf.Get(1, 3), entityXf.Get(2, 0) * x,
                        entityXf.Get(2, 1) * y, entityXf.Get(2, 2) * z, entityXf.Get(2, 3));
  for (int i = 0; i < count; ++i) {
    const CModelSceneNodeCreateData data(
        CRenderSceneNodeCreateData("Atomic Alpha Bomb"), gpResourceStore, mBombModel, areaAssetId,
        CModelLightingData::Default(), NBakedLighting::SAtlasLookup(),
        SRenderMaterialOverrideData(), SRenderDepthBiasOverrideData(), NModelSceneNode::TFlags(),
        0.f, uint(-1));
    mBombs.push_back(NSceneNodeProxy::make_scene_node_proxy_ptr(
        CModelSceneNodeProxyMP1::Build(area.GetSceneProxy(), data, xf, true)));
  }
}
