#include "MetroidPrime/ScriptObjects/CFishCloudModifierMP1.hpp"

#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptObjects/CFishCloudMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"

CFishCloudModifierMP1::CFishCloudModifierMP1(const CEntityInfoMP1& info, const CVector3f& pos,
                                             bool isRepulsor, bool swirl, float radius,
                                             float priority)
: CActorMP1(info, CTransform4f::Translate(pos), CModelDataMP1(), CMaterialListMP1(kMT_NoStepLogic),
            CActorParametersMP1(), kInvalidUniqueId)
, mRadius(radius)
, mPriority(priority)
, mIsRepulsor(isRepulsor)
, mSwirl(swirl) {}

void CFishCloudModifierMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender,
                                            CStateManager& mgr) {
  CActorMP1::AcceptScriptMsg(msg, sender, mgr);
  switch (msg) {
  case kSM_Activate:
  case kSM_InitializedInArea:
    if (GetActive()) {
      AddSelf(mgr);
    }
    break;
  case kSM_Deactivate:
  case kSM_Deleted:
    RemoveSelf(mgr);
    break;
  default:
    break;
  }
}

void CFishCloudModifierMP1::AddSelf(CStateManager& mgr) {
  for (const SConnection* it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
    if (!IsMP1Connection(mgr, *it, kSS_Modify, kSM_Follow, true)) {
      continue;
    }
    const TUniqueId uid = GameLogicMP1(mgr).GetIdForScript(it->mTarget);
    if (uid == kInvalidUniqueId) {
      continue;
    }
    if (CFishCloudMP1* cloud = TCastToPtr< CFishCloudMP1 >(GameLogicMP1(mgr).ObjectById(uid))) {
      if (mIsRepulsor) {
        cloud->AddRepulsor(GetUniqueId(), mSwirl, mRadius, mPriority);
      } else {
        cloud->AddAttractor(GetUniqueId(), mSwirl, mRadius, mPriority);
      }
    }
  }
}

void CFishCloudModifierMP1::RemoveSelf(CStateManager& mgr) {
  for (const SConnection* it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
    if (!IsMP1Connection(mgr, *it, kSS_Modify, kSM_Follow, true)) {
      continue;
    }
    const TUniqueId uid = GameLogicMP1(mgr).GetIdForScript(it->mTarget);
    if (uid == kInvalidUniqueId) {
      continue;
    }
    if (CFishCloudMP1* cloud = TCastToPtr< CFishCloudMP1 >(GameLogicMP1(mgr).ObjectById(uid))) {
      if (mIsRepulsor) {
        cloud->RemoveRepulsor(GetUniqueId());
      } else {
        cloud->RemoveAttractor(GetUniqueId());
      }
    }
  }
}
