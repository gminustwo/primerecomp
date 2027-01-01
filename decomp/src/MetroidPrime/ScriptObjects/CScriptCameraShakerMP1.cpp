#include "MetroidPrime/ScriptObjects/CScriptCameraShakerMP1.hpp"

#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/TCastTo.hpp"

void* CScriptCameraShakerMP1::TypesMatch(int type) const {
  if (type == kTI_CScriptCameraShakerMP1) {
    return const_cast< CScriptCameraShakerMP1* >(this);
  }
  return CEntityMP1::TypesMatch(type);
}

CScriptCameraShakerMP1::CScriptCameraShakerMP1(const CEntityInfoMP1& info, const CCameraShakeDataMP1& shakeData)
: CEntityMP1(info), mShakeData(shakeData) {
  if (info.GetOwner() != nullptr) {
    mShakeData.SetTranslation(info.GetOwner()->EntityGOC()->Placement().mTranslation);
  }
}

CScriptCameraShakerMP1::~CScriptCameraShakerMP1() {}

void CScriptCameraShakerMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  switch (msg) {
  case kSM_Activate:
    if (mOwner->EntityGOC()->IsGenerated()) {
      AddCameraShaker(mgr);
      mgr.ObjectManager().DeleteEntityRequest(*mOwner->EntityGOC());
    }
    break;
  case kSM_Action:
    if (GetActive()) {
      AddCameraShaker(mgr);
    }
    break;
  case kSM_Deactivate:
    if (GetActive()) {
      GameLogicMP1(mgr).GetCameraManager()->RemoveCameraShaker(mShakeData.GetId());
    }
    break;
  default:
    break;
  }
  CEntityMP1::AcceptScriptMsg(msg, sender, mgr);
}

bool CScriptCameraShakerMP1::AddCameraShaker(CStateManager& mgr) {
  const TAreaId area = GetAreaId();
  if (area != kInvalidAreaUniqueId) {
    CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    if (logic.GetAreaGameLogic(area)->GetOcclusionState() != NGameAreaMP1::kOS_Occluded) {
      mShakeData.SetId(logic.GetCameraManager()->AddCameraShaker(mgr, mShakeData, false, true));
      return true;
    }
  }
  return false;
}

void CScriptCameraShakerMP1::SetTranslation(const CVector3f& translation) {
  mShakeData.SetTranslation(translation);
  mOwner->EntityGOC()->SetTranslation(translation);
}

void CScriptCameraShakerMP1::SetTransform(const CTransform4f& xf) {
  mShakeData.SetTranslation(xf.GetTranslation());
  mOwner->EntityGOC()->SetTransform(xf);
}
