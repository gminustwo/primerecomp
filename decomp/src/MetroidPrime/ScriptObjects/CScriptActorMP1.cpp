#include "MetroidPrime/ScriptObjects/CScriptActorMP1.hpp"

#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CUniqueIdEnumerator.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CGameCameraMP1.hpp"
#include "MetroidPrime/Cameras/CCinematicCameraMP1.hpp"
#include "MetroidPrime/Components/CGenericSplineControlGOC.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGenericSplineControl.hpp"
#include "MetroidPrime/ScriptObjects/CScriptColorModulateMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptTriggerMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"

CScriptActorMP1::CScriptActorMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& model,
                                 const CAABox& box, const CMaterialListMP1& material, float mass, float zMomentum,
                                 const CHealthInfoMP1& health, const CDamageVulnerabilityMP1& vulnerability,
                                 const CActorParametersMP1& params, bool looping, int shaderIdx, float xrayAlpha,
                                 bool noThermalHotZ, bool b17, bool b18, bool castsShadow,
                                 NActorMP1::EReceiveShadowDecal shadowDecal, NActorMP1::EReceiveDecal decal,
                                 bool scaleAdvancementDelta, bool materialFlag54, bool projectilePassthrough,
                                 float sortingScale, bool useAnimationAdvancement)
: CPhysicsActorMP1(info, xf, model, material, box, SMoverData(mass), params, 0.3f, 0.1f)
, mInitialHealth(health)
, mCurrentHealth(health)
, mDamageVulnerability(vulnerability)
, mFadeInTime(params.GetFadeInTime())
, mFadeOutTime(params.GetFadeOutTime())
, mXrayAlpha(xrayAlpha)
, mTriggerId(kInvalidUniqueId)
, mSortingScale(sortingScale)
, mZMomentum(zMomentum)
, mFade(kInvalidUniqueId)
, mNoThermalHotZ(noThermalHotZ)
, x450_1_(b17)
, mDead(false)
, mAnimating(true)
, mXrayAlphaEnabled(!close_enough(xrayAlpha, 1.f))
, mProcessModelFlags(mXrayAlphaEnabled || mNoThermalHotZ)
, mSetsTransformDirectly(false)
, mScaleAdvancementDelta(scaleAdvancementDelta)
, mMaterialFlag54(materialFlag54)
, mProjectilePassthrough(projectilePassthrough)
, x451_2_(false)
, mUseAnimationAdvancement(useAnimationAdvancement)
, mFadeWritesZBufferFirst(params.GetFlag7())
, mReceiveDecal(decal)
, mSplineControl(kInvalidUniqueId) {
  if (HasModelData()) {
    if (castsShadow) {
      SetDrawShadow(true);
    }
    UpdateDecalFlags(b18, shadowDecal);
    if (HasAnimation()) {
      AnimationData()->SetIsAnimating(true);
    }
  }
  SetX31d(!close_enough(mZMomentum, 0.f));
  if (x450_1_) {
    SetModelFlags(GetModelFlags().WithOtherFlags(CModelFlagsMPT::TFlags(0x80000)));
  }
}

void* CScriptActorMP1::TypesMatch(int type) const {
  if (type == kTI_CScriptActorMP1) {
    return const_cast< CScriptActorMP1* >(this);
  }
  return CPhysicsActorMP1::TypesMatch(type);
}

CActorMP1::EDecalClassification CScriptActorMP1::GetDecalClassification() const {
  return EDecalClassification(mReceiveDecal);
}

void CScriptActorMP1::UpdateDecalFlags(bool b, NActorMP1::EReceiveShadowDecal shadowDecal) {
  if (!HasModelData()) {
    return;
  }
  ModelData()->SetX20_2(b);
  if (GetDecalClassification() == kDC_Unknown1) {
    ModelData()->SetReceiveDecals(true);
    ModelData()->SetReceiveWeaponDecals(true);
  }
  if (shadowDecal == NActorMP1::kRSD_DynamicShadows) {
    ModelData()->SetReceiveDecals(true);
    ModelData()->SetReceiveShadowDynamicDecals(true);
  } else if (shadowDecal == NActorMP1::kRSD_Shadows) {
    ModelData()->SetReceiveDecals(true);
    ModelData()->SetReceiveShadowDecals(true);
  }
}

CHealthInfoMP1* CScriptActorMP1::HealthInfo(CStateManager&) { return &mCurrentHealth; }

const CDamageVulnerabilityMP1* CScriptActorMP1::GetDamageVulnerability() const { return &mDamageVulnerability; }

void CScriptActorMP1::Touch(CActorMP1&, CStateManager&) {}

rstl::optional_object< CAABox > CScriptActorMP1::GetTouchBounds() const {
  if (GetActive() && GetMaterialList().HasMaterial(kMT_Solid)) {
    return GetBoundingBox();
  }
  return rstl::optional_object< CAABox >();
}

void CScriptActorMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }

  if (HasAnimation()) {
    const bool over = GetAnimationData()->IsAnimOver();
    const CAdvancementDeltas deltas = UpdateAnimation(dt, mgr, true);
    if (over) {
      if (mAnimating) {
        SendScriptMsgs(kSS_MaxReached, mgr, kSM_None);
        mAnimating = false;
      }
    } else {
      mAnimating = true;
      if (mUseAnimationAdvancement) {
        if (!mSetsTransformDirectly) {
          if (mScaleAdvancementDelta) {
            CVector3f offset = GetTransform().TransposeRotate(deltas.mPosDelta);
            const CVector3f& scale = GetModelData()->GetScale();
            offset = CVector3f(offset.GetX() * scale.GetX(), offset.GetY() * scale.GetY(),
                               offset.GetZ() * scale.GetZ());
            offset = GetTransform().Rotate(offset);
            MoveToOR(mgr, offset, dt);
          } else {
            MoveToOR(mgr, deltas.mPosDelta, dt);
          }
          RotateToOR(mgr, deltas.mRotDelta, dt);
        } else if (deltas.mMoved) {
          const CTransform4f& xf = GetTransform();
          const CVector3f& scale = GetModelData()->GetScale();
          const CVector3f pos = xf * CVector3f(scale.GetX() * deltas.mPosDelta.GetX(),
                                               scale.GetY() * deltas.mPosDelta.GetY(),
                                               scale.GetZ() * deltas.mPosDelta.GetZ());
          const CQuaternion rot = 
              CQuaternion::Multiply(CQuaternion::FromMatrix(GetTransform()), deltas.mRotDelta).BuildNormalized();
          SetTransform(rot.BuildTransform4f(pos));
        }
      }
    }
  }

  if (!mDead && HealthInfo(mgr)->GetHP() <= 0.f) {
    mDead = true;
    SendScriptMsgs(kSS_Dead, mgr, kSM_None);
  }
}

void CScriptActorMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  switch (msg) {
  case kSM_Increment:
    if (!GetActive()) {
      GameLogicMP1(mgr).DeliverScriptMsg(this, GetUniqueId(), kSM_Activate);
      if (CGenericSplineControlGOC* spline =
              CGenericSplineControlGOC::CastToPtr(mgr.ObjectManager().GetComponentById(mSplineControl))) {
        spline->SetTime(mgr, 0.f);
        spline->SetDeltaTimeScalar(FastReciprocalF(mFadeInTime));
        spline->SetDirection(CTimePlaybackManager::kD_Forward);
        spline->Start();
      } else {
        mFade = CScriptColorModulateMP1::FadeInHelper(mgr, GetUniqueId(), mFade, mFadeInTime,
                                                      mFadeWritesZBufferFirst);
      }
    }
    break;
  case kSM_Decrement:
    if (CGenericSplineControlGOC* spline =
            CGenericSplineControlGOC::CastToPtr(mgr.ObjectManager().GetComponentById(mSplineControl))) {
      spline->SetTime(mgr, static_cast< const SLdrGenericSplineControl& >(spline->GetProperties()).mSpline.GetMaxTime());
      spline->SetDeltaTimeScalar(FastReciprocalF(mFadeOutTime));
      spline->SetDirection(CTimePlaybackManager::kD_Backward);
      spline->Start();
    } else {
      mFade = CScriptColorModulateMP1::FadeOutHelper(mgr, GetUniqueId(), mFade, mFadeOutTime,
                                                     mFadeWritesZBufferFirst);
    }
    break;
  case kSM_InitializedInArea: {
    SetConstantForceWR(mgr, CVector3f(0.f, -mZMomentum, 0.f));
    CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    for (auto it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
      if (!IsMP1Connection(mgr, *it, kSS_InheritBounds, kSM_Activate, false)) {
        continue;
      }
      CUniqueIdEnumerator ids = mgr.GetObjectManager().GetUniqueIdListForConnection(it->mTarget);
      while (ids.HasNext()) {
        const TUniqueId id = ids.GetNext();
        if (TCastToConstPtr< CScriptTriggerMP1 >(logic.GetObjectById(id))) {
          mTriggerId = id;
        }
      }
    }
    if (mMaterialFlag54) {
      AddMaterial(kMT_Unknown54, mgr);
    }
    if (mProjectilePassthrough) {
      AddMaterial(kMT_ProjectilePassthrough, mgr);
    }
    break;
  }
  case kSM_Reset:
    mDead = false;
    mCurrentHealth = mInitialHealth;
    break;
  default:
    break;
  }
  CPhysicsActorMP1::AcceptScriptMsg(msg, sender, mgr);
}

void CScriptActorMP1::PreRender(CStateManager& mgr, const CFrustumPlanes& planes) {
  CActorMP1::PreRender(mgr, planes);
  if (GetPreRenderClipped()) {
    if (TCastToPtr< CCinematicCameraMP1 >(GameLogicMP1(mgr).GetCameraManager()->GetCurrentCamera(mgr))) {
      SetPreRenderClipped(false);
    }
  }

  if (!GetPreRenderClipped() && mProcessModelFlags) {
    if (mXrayAlphaEnabled) {
      if (GameLogicMP1(mgr).GetPlayerState()->GetActiveVisor(mgr) == CPlayerStateMP1::kPV_XRay) {
        SetAlpha(mXrayAlpha);
      } else {
        ClearAlpha();
      }
    }
    if (mNoThermalHotZ && GetThermalFlags() == kTF_Hot) {
      const bool z = GameLogicMP1(mgr).GetPlayerState()->GetActiveVisor(mgr) != CPlayerStateMP1::kPV_Thermal;
      SetModelFlags(GetModelFlags().DepthCompareUpdate(z, z));
    }
  }

  if (GameLogicMP1(mgr).GetObjectById(mTriggerId) == nullptr) {
    mTriggerId = kInvalidUniqueId;
  }
}

EWeaponCollisionResponseTypes CScriptActorMP1::GetCollisionResponseType(CStateManager& mgr, const CVector3f& pos,
                                                                        const CVector3f& dir,
                                                                        const CWeaponModeMP1& mode,
                                                                        int attributes) const {
  const CDamageVulnerabilityMP1* vulnerability = GetDamageVulnerability();
  if (vulnerability->GetVulnerability(mode, CDamageVulnerabilityMP1::kRD_No) == kVN_Deflect) {
    const EDeflectionType deflection = vulnerability->GetDeflectionType(mode);
    if (deflection == kDT_Ricochet || deflection == kDT_RetargetPlayer || deflection == kDT_RetargetPlayerCombo) {
      return kWCR_Unknown16;
    }
  }
  return CActorMP1::GetCollisionResponseType(mgr, pos, dir, mode, attributes);
}

CAABox CScriptActorMP1::GetSortingBounds(const CStateManager& mgr) const {
  if (mTriggerId == kInvalidUniqueId) {
    if (!close_enough(mSortingScale, 1.f)) {
      const CAABox bounds = CActorMP1::GetSortingBounds(mgr);
      const CVector3f center = bounds.GetCenterPoint();
      const CVector3f half = 0.5f * mSortingScale * (bounds.GetMaxPoint() - bounds.GetMinPoint());
      return CAABox(center - half, center + half);
    }
  } else if (const CEntityMP1* trigger = GameLogicMP1(mgr).GetObjectById(mTriggerId)) {
    return static_cast< const CScriptTriggerMP1* >(trigger)->GetTriggerBoundsWR();
  }
  return CActorMP1::GetSortingBounds(mgr);
}
