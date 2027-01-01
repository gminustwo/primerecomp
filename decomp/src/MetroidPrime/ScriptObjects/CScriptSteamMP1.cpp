#include "MetroidPrime/ScriptObjects/CScriptSteamMP1.hpp"

#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CVisorEffectManagerMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CGameCameraMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NGOCIter.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/algorithm.hpp"

CScriptSteamMP1::CScriptSteamMP1(const CEntityInfoMP1& info, const CVector3f& pos, const CAABox& bounds,
                                 const CDamageInfoMP1& damage, const CVector3f& forceField, uint triggerFlags,
                                 const CColor4f& color, const CObjectId& particle, const CMayaSpline& spline1,
                                 float f1, float f2, NScriptMsg::EScriptLink sources, const CObjectId& texture,
                                 float strength, float fadeInTime, float fadeOutTime, float maxDistance,
                                 const CMayaSpline& spline2, float f3, float f4, float f5, bool b1, bool b2)
: CScriptTriggerMP1(info, pos, bounds, damage, forceField, triggerFlags, false, false, false, false)
, mColor(color)
, mParticleId(particle)
, x290_(spline1)
, x2c8_(f1)
, x2cc_(f2)
, x2d0_(spline2)
, x308_(f3)
, x30c_(f4)
, x310_(f5)
, mSources(sources)
, x318_(b2)
, x319_(b1)
, mTexture(texture)
, mStrength(strength)
, mAlphaInDur(fadeInTime / strength)
, mAlphaOutDur(fadeOutTime / strength)
, mMaxDist(0.f)
, mOOMaxDist(0.f) {
  const float smallest = rstl::min_val(rstl::min_val(bounds.GetMaxPoint().GetZ(), bounds.GetMaxPoint().GetY()),
                                       bounds.GetMaxPoint().GetX());
  mMaxDist = close_enough(maxDistance, 0.f) ? smallest : rstl::min_val(smallest, maxDistance);
  mOOMaxDist = 1.f / mMaxDist;

  if (mParticleId != CObjectId::Invalid()) {
    mParticle = TLockedToken< CGenDescription >(NParticleUtilsMP1::build_unlocked_gen_description(
        mParticleId, GetOwnerGOC()->EntityGOC()->GetAreaAssetId()));
  }
}

CScriptSteamMP1::~CScriptSteamMP1() {}

void* CScriptSteamMP1::TypesMatch(int type) const {
  if (type == kTI_CScriptSteamMP1) {
    return const_cast< CScriptSteamMP1* >(this);
  }
  return CScriptTriggerMP1::TypesMatch(type);
}

void CScriptSteamMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  CScriptTriggerMP1::AcceptScriptMsg(msg, sender, mgr);
}

CVector3f CScriptSteamMP1::GetAveragedSteamSourcePos(const CStateManager& mgr, uint sourceCount) const {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CVector3f pos = GetTranslation();

  if (sourceCount == 1) {
    const CEntityGOC* const source =
        NGOCUtils::GetRepresentativeEntity(GetOwnerGOC()->FindOneLinkedObject(mgr.GetObjectManager(), mSources), mgr);
    if (source != nullptr) {
      pos = source->Placement().mTranslation;
    }
  } else if (sourceCount != 0) {
    // The nearer one is to the eyes the more it counts.
    const CVector3f eyePos = logic.GetPlayer()->GetEyePosition();
    CVector3f sum = CVector3f::skZeroVector;
    float weights = 0.f;
    const NGOCUtils::CIsActiveGOCPredicate predicate;
    for (const TUniqueId id : GetOwnerGOC()->LinkedObjectRange(mgr.GetObjectManager(), mSources, &predicate)) {
      const CEntityGOC* const source = NGOCUtils::GetRepresentativeEntity(id, mgr);
      if (source == nullptr) {
        continue;
      }
      const CVector3f sourcePos = source->Placement().mTranslation;
      const float distanceSquared = (sourcePos - eyePos).MagSquared();
      const float weight = distanceSquared <= 0.001f ? 0.f : 1.f / distanceSquared;
      sum += sourcePos * weight;
      weights += weight;
    }
    if (!(weights <= 0.001f)) {
      pos = sum * (1.f / weights);
    }
  }
  return pos;
}

CVector3f CScriptSteamMP1::GetSteamDirectionCameraSpace(const CStateManager& mgr, const CVector3f& pos) const {
  const CTransform4f cameraXf = GameLogicMP1(mgr).GetCameraManager()->GetCurrentCamera(mgr).GetTransform();
  CVector3f direction = cameraXf.TransposeRotate(pos - cameraXf.GetTranslation());
  direction.SetZ(0.f);
  if (close_enough(direction.MagSquared(), 0.f)) {
    return CVector3f::skZeroVector;
  }
  return -direction.AsNormalized();
}

void CScriptSteamMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CScriptTriggerMP1::Think(dt, mgr);

  if (GetPlayerInside() && !logic.GetCameraManager()->GetInsideFluid(mgr) &&
      !logic.GetVisorEffectManager()->HasActiveManagedEffect(CVisorEffectManagerMP1::kME_Steam)) {
    const uint sourceCount = GetOwnerGOC()->BuildLinkedUniqueObjectCount(mgr.GetObjectManager(), mSources);
    const CVector3f sourcePos = GetAveragedSteamSourcePos(mgr, sourceCount);

    CPlayerMP1::SVisorSteamShip1Parameters parameters;
    parameters.x0_ = x318_;
    parameters.mColor = mColor;
    if (sourceCount != 0) {
      parameters.x14_ = GetSteamDirectionCameraSpace(mgr, sourcePos);
    } else {
      parameters.x14_ = CVector3f(0.f, 0.f, 0.f);
    }
    parameters.x20_ = x2cc_;
    const float distance = (sourcePos - logic.GetPlayer()->GetEyePosition()).Magnitude();
    parameters.x28_ = x290_.EvaluateAt(distance, nullptr);
    parameters.x30_ = x2d0_.EvaluateAt(distance, nullptr);
    parameters.x2c_ = CMath::FastMax(x2c8_, 0.001f);
    parameters.x34_ = x308_;
    parameters.x38_ = x30c_;
    parameters.x24_ = x310_;

    if (logic.GetPlayer()->VisorSteamShip1().GetEffectId() == kInvalidUniqueId) {
      logic.GetPlayer()->SetVisorSteamShip1(GetOwnerGOC()->GetUniqueId(), parameters, mgr);
    } else {
      logic.GetPlayer()->VisorSteamShip1().SetTarget(parameters);
    }
    logic.GetPlayer()->VisorSteamShip1().SetActive(true);
  }
}
