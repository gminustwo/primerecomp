#include "MetroidPrime/Enemies/CDestroyableRockMP1.hpp"

#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Enemies/CAiMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/string.hpp"
#include "types.h"

CDestroyableRockMP1::CDestroyableRockMP1(
    const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& modelData, float mass,
    const CHealthInfoMP1& health, const CDamageVulnerabilityMP1& vulnerability,
    const CMaterialListMP1& material, CObjectId stateMachine, const CActorParametersMP1& params,
    const CModelDataMP1& phazonModel, EOnThardus onThardus, rstl::string joint)
: CAiMP1(info, xf, modelData, modelData.GetBounds(), mass, health, vulnerability, material,
         stateMachine, params, 0.3f, 0.8f)
, mPhazonModel(phazonModel)
, mDamageTime(0.f)
, x510_(0.f)
, mRockThermalHeat(params.GetThermalHeat())
, mDamageColor(1.f, 1.f, 1.f, 1.f)
, mCold(false)
, mUsePhazonModel(false)
, mRockHealthInfo(health)
, mOnThardus(onThardus == kOT_Yes)
, mJoint(joint) {
  SetDoTargetDistanceTest(false);
  mPhazonModel->SetSortThermal(true);
  SetDrawShadow(false);
}

void* CDestroyableRockMP1::TypesMatch(int type) const {
  if (type == kTI_CDestroyableRockMP1) {
    return const_cast< CDestroyableRockMP1* >(this);
  }
  return CAiMP1::TypesMatch(type);
}

void CDestroyableRockMP1::PreThink(float dt, CStateManager& mgr) {
  CPhysicsActorMP1::PreThink(dt, mgr);
}

void CDestroyableRockMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }

  float heat = mRockThermalHeat;
  if (mDamageTime > 0.f) {
    mDamageTime = CMath::FastMax(0.f, mDamageTime - dt);
    mDamageColor =
        CColor4f::Lerp(CColor4f(0.f, 0.f, 0.f, 1.f), CColor4f(0.5f, 0.f, 0.f, 1.f), mDamageTime);
    if (mUsePhazonModel) {
      heat += mDamageTime * 0.5f;
    } else {
      heat += mDamageTime * 0.25f;
    }
  }
  SetThermalHeat(heat);
  CEntityMP1::Think(dt, mgr);
}

void CDestroyableRockMP1::PreRender(CStateManager& mgr, const CFrustumPlanes& frustum) {
  if (GetActive()) {
    if (GameLogicMP1(mgr).GetPlayerState()->GetActiveVisor(mgr) == CPlayerStateMP1::kPV_Thermal) {
      SetModelFlags(CModelFlagsMPT::Normal().DepthCompareUpdate(true, true));
    } else if (mDamageColor.GetRed() < 1.f || mDamageColor.GetGreen() < 1.f ||
               mDamageColor.GetBlue() < 1.f) {
      mDamageColor.SetAlpha(1.f);
      const CColor4f color = mDamageColor;
      SetModelFlags(CModelFlagsMPT::ColorAdd(color).WithOtherFlags(
          CModelFlagsMPT::TFlags(1 << kMF_Unknown14)));
    } else {
      SetModelFlags(CModelFlagsMPT::Normal());
    }
  }
  CActorMP1::PreRender(mgr, frustum);
}

void CDestroyableRockMP1::Render(const CStateManager& mgr) const { CPhysicsActorMP1::Render(mgr); }

void CDestroyableRockMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid,
                                          CStateManager& mgr) {
  CAiMP1::AcceptScriptMsg(msg, uid, mgr);
  switch (msg) {
  case kSM_Registered:
    AddMaterial(kMT_ProjectilePassthrough, mgr);
    AddMaterial(kMT_CameraPassthrough, mgr);
    break;
  case kSM_Deleted:
    mPhazonModel.clear();
    break;
  }
}

rstl::optional_object< CAABox > CDestroyableRockMP1::GetTouchBounds() const {
  return GetModelData()->GetBounds(GetTransform());
}

void CDestroyableRockMP1::Death(CStateManager& mgr, const CVector3f& direction,
                                EScriptObjectState state) {
  mCold = true;
}

void CDestroyableRockMP1::KnockBack(const CVector3f& backVec, CStateManager& mgr,
                                    const CDamageInfoMP1& info, float magnitude, bool direct,
                                    bool inDeferred) {}

CVector3f CDestroyableRockMP1::GetOrbitPosition(const CStateManager& mgr) const {
  return GetTranslation();
}

CVector3f CDestroyableRockMP1::GetAimPosition(const CStateManager& mgr, float dt) const {
  return GetTranslation();
}

void CDestroyableRockMP1::TakeDamage(const CVector3f& direction, float magnitude) {
  mDamageTime = 1.f;
  x510_ = 2.f;
}

bool CDestroyableRockMP1::CanRenderUnsorted(const CStateManager& mgr) const { return true; }
