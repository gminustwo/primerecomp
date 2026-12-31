#include "MetroidPrime/Enemies/CPhazonHealingNoduleMP1.hpp"

#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CAABoxOptional.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CParticleElectric.hpp"
#include "Kyoto/Particles/CParticleElectric2.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateInfoMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Enemies/CKnockBackMgrMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"

CPhazonHealingNoduleMP1::CPhazonHealingNoduleMP1(
    const CStateManager& mgr, const CEntityInfoMP1& info, const CTransform4f& xf,
    const CModelDataMP1& mData, const CActorParametersMP1& actParams,
    const CPatternedInfoMP1& pInfo, CObjectId electricId, const rstl::string& actorLctr)
: CPatternedMP1(kPA_PhazonHealingNodule, kFT_Zero, info, xf, mData, pInfo, kMT_Flyer, kCT_One,
                CBodyStateInfoMP1::kBT_Restricted, actParams, CKnockBackMgrMP1::kCS_Medium)
, mParticleData(mgr)
, mActive(0)
, mEmitting(false)
, mConnId(kInvalidUniqueId)
, mElectricDesc(
      gpResourceStore->GetObj(CObjectTag(CParticleElectric2::StaticResType(), electricId,
                                         GetOwnerGOC()->EntityGOC()->GetAreaAssetId(), nullptr)))
, mInitialHealthInfo(pInfo.GetHealthInfo())
, mState(-1)
, mActorLctr(actorLctr) {}

void CPhazonHealingNoduleMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid,
                                              CStateManager& mgr) {
  switch (msg) {
  case kSM_Registered: {
    CPatternedMP1::AcceptScriptMsg(msg, uid, mgr);
    mParticleData.SetupProxy(mgr, *GetOwnerGOC());
    if (!GetBodyCtrl()->GetIsActive()) {
      BodyCtrl()->Activate(mgr);
    }
    *DamageVulnerability() = CDamageVulnerabilityMP1(kVN_Deflect, kDT_None);
    KnockBackCtrl().EnableKnockBackPhysics(false);
    BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    RemoveMaterial(kMT_Target, mgr);
    RemoveMaterial(kMT_Orbit, mgr);
    AddMaterial(kMT_Immovable, mgr);
    CMaterialListMP1 exclude = GetMaterialFilter().GetExcludeList();
    exclude.Add(kMT_Character);
    exclude.Add(kMT_NoStaticCollision);
    SetMaterialFilter(
        mgr, CMaterialFilterMP1::MakeIncludeExclude(GetMaterialFilter().GetIncludeList(), exclude));
    break;
  }
  case kSM_InitializedInArea: {
    CPatternedMP1::AcceptScriptMsg(msg, uid, mgr);
    const SConnectionList& connections = GetConnectionList();
    for (auto conn = connections.begin(); conn != connections.end(); ++conn) {
      const TUniqueId connId = GameLogicMP1(mgr).GetIdForScript(conn->mTarget);
      if (connId != kInvalidUniqueId &&
          IsMP1Connection(mgr, *conn, kSS_Patrol, kSM_Activate, true)) {
        mConnId = connId;
      }
    }
    break;
  }
  case kSM_Increment:
    mActive = 1;
    break;
  case kSM_Decrement:
    mActive = 0;
    mParticleElectric = rstl::ncrc_ptr< CParticleElectric2 >();
    mEmitting = false;
    break;
  case kSM_Reset:
    *HealthInfo(mgr) = mInitialHealthInfo;
    break;
  default:
    CPatternedMP1::AcceptScriptMsg(msg, uid, mgr);
    break;
  }
}

void CPhazonHealingNoduleMP1::DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node,
                                              EUserEventType type, float dt) {
  switch (type) {
  case kUE_BeginAction:
    mEmitting = true;
    mParticleElectric.reset(static_cast< CParticleElectric2* >(NParticleUtilsMP1::electric2_build(
        Area()->GetSceneProxy(), mElectricDesc,
        NParticleUtilsMP1::build_params(mgr, *Area(), this, mParticleData.mData), false)));
    mParticleElectric->SetParticleEmission(true, CParticleGen::kR_Yes);
    break;
  case kUE_EndAction:
    mEmitting = false;
    mParticleElectric = rstl::ncrc_ptr< CParticleElectric2 >();
    break;
  default:
    CPatternedMP1::DoUserAnimEvent(mgr, node, type, dt);
    break;
  }
}

void CPhazonHealingNoduleMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }

  CPatternedMP1::Think(dt, mgr);
  if (HealthInfo(mgr)->GetHP() <= 0.f) {
    mParticleElectric = rstl::ncrc_ptr< CParticleElectric2 >();
    mEmitting = false;
    StateMachineState().SetState(mgr, *this, GetStateMachine(), rstl::string_l("Patrol"));
    mActive = 0;
  }
  if (mParticleElectric.get() != nullptr) {
    UpdateElectricEffectLocations(mgr);
    mParticleElectric->Update(dt, NParticle::TUpdateFlags(1));
  }
}

void CPhazonHealingNoduleMP1::Patrol(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    RemoveMaterial(kMT_Target, mgr);
    RemoveMaterial(kMT_Orbit, mgr);
    break;
  case kStateMsg_Update:
  case kStateMsg_Deactivate:
    break;
  }
}

void CPhazonHealingNoduleMP1::Lurk(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    BodyCtrl()->SetLocomotionType(pas::kLT_Lurk);
    break;
  case kStateMsg_Update:
  case kStateMsg_Deactivate:
    break;
  }
}

bool CPhazonHealingNoduleMP1::InDetectionRange(CStateManager& mgr, float p2) {
  return mActive == 1;
}

bool CPhazonHealingNoduleMP1::InRange(CStateManager& mgr, float p2) { return mActive == 0; }

void CPhazonHealingNoduleMP1::Render(const CStateManager& mgr) const {
  if (mParticleElectric.get() != nullptr) {
    NParticleUtilsMP1::render_particle(mgr, *GameLogicMP1(mgr).RenderCommandState(),
                                       *mParticleElectric, 1.f);
  }
  CPatternedMP1::Render(mgr);
}

void CPhazonHealingNoduleMP1::CalculateRenderBounds() {
  CPatternedMP1::CalculateRenderBounds();
  if (mParticleElectric.get() != nullptr) {
    const CAABoxOptional particleBounds = mParticleElectric->GetBounds();
    CAABox bounds = GetRenderBoundsCached();
    if (particleBounds.valid()) {
      bounds.AccumulateBounds((*particleBounds).GetMinPoint());
      bounds.AccumulateBounds((*particleBounds).GetMaxPoint());
    }
    SetRenderBounds(bounds);
  }
}

void CPhazonHealingNoduleMP1::Growth(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mState = kSS_Start;
    break;
  case kStateMsg_Update:
    switch (mState) {
    case kSS_Start:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Step) {
        mState = kSS_Stepping;
        BodyCtrl()->SetLocomotionType(pas::kLT_Lurk);
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(CBCStepCmdMP1(pas::kSD_Forward, pas::kStep_Normal));
      }
      break;
    case kSS_Stepping:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Step) {
        mState = kSS_Over;
      }
      break;
    default:
      break;
    }
    break;
  default:
    break;
  }
}

void CPhazonHealingNoduleMP1::Faint(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mState = kSS_Start;
    break;
  case kStateMsg_Update:
    switch (mState) {
    case kSS_Start:
      if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Step) {
        mState = kSS_Stepping;
        BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
      } else {
        BodyCtrl()->CommandMgr().DeliverCmd(CBCStepCmdMP1(pas::kSD_Backward, pas::kStep_Normal));
      }
      break;
    case kSS_Stepping:
      if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Step) {
        mState = kSS_Over;
      }
      break;
    default:
      break;
    }
    break;
  default:
    break;
  }
}

bool CPhazonHealingNoduleMP1::AnimOver(CStateManager& mgr, float p2) { return mState == kSS_Over; }

void CPhazonHealingNoduleMP1::UpdateElectricEffectLocations(const CStateManager& mgr) {
  if (mParticleElectric.get() != nullptr) {
    if (const CPatternedMP1* actor =
            static_cast< const CPatternedMP1* >(GameLogicMP1(mgr).GetObjectById(mConnId))) {
      const CVector3f start = GetLctrTransform(rstl::string_l("Electricity_LCTR")).GetTranslation();
      const CVector3f end = actor->GetLctrTransform(mActorLctr).GetTranslation();
      mParticleElectric->Nodule_SetStartAndEndLocationAndUpdateExistingParticle(start, end);
    }
  }
}

void CPhazonHealingNoduleMP1::Death(CStateManager& mgr, const CVector3f& p2,
                                    EScriptObjectState p3) {
  SendScriptMsgs(kSS_Dead, mgr, kSM_None);
  SendScriptMsgs(kSS_DeathRattle, mgr, kSM_None);
}

void CPhazonHealingNoduleMP1::MassiveDeath(CStateManager& mgr, CPatternedMP1::EPlaySound p2) {
  Death(mgr, CVector3f::skZeroVector, kSS_Dead);
}

void CPhazonHealingNoduleMP1::MassiveFrozenDeath(CStateManager& mgr) {
  Death(mgr, CVector3f::skZeroVector, kSS_Dead);
}

void CPhazonHealingNoduleMP1::PhazeOut(CStateManager& mgr) {
  Death(mgr, CVector3f::skZeroVector, kSS_Dead);
}

void CPhazonHealingNoduleMP1::KnockBack(const CVector3f& p1, CStateManager& mgr,
                                        const CDamageInfoMP1& p3, float p4, bool p5, bool p6) {}

CPhazonHealingNoduleMP1::~CPhazonHealingNoduleMP1() {}
