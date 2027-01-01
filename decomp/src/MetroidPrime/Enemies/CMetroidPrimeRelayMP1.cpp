#include "MetroidPrime/Enemies/CMetroidPrimeRelayMP1.hpp"

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Components/CMetroidPrimeMP1GOC.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NGameArea.hpp"
#include "MetroidPrime/SGameAreaHeader.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/TMP1ObjectIterator.hpp"
#include "rstl/string.hpp"
#include "types.h"

CMetroidPrimeRelayMP1::CMetroidPrimeRelayMP1(const CEntityInfoMP1& info, const CTransform4f& xf,
                                             const CVector3f& scale,
                                             const CMetroidPrimeDataMP1& parms, float f1, float f2,
                                             float f3, int w1, bool b1, int w2,
                                             const CHealthInfoMP1& hInfo1,
                                             const CHealthInfoMP1& hInfo2, const rstl::string& name,
                                             int w3, int w4, const TRoomParms& roomParms)
: CEntityMP1(info)
, mMpUid(kInvalidUniqueId)
, mXf(xf)
, mScale(scale)
, mParms(parms)
, mF1(f1)
, mF2(f2)
, mF3(f3)
, mW1(w1)
, mB1(b1)
, mW2(w2)
, mHInfo1(hInfo1)
, mHInfo2(hInfo2)
, mName(name)
, mW3(w3)
, mW4(w4)
, mRoomParms(roomParms) {}

CMetroidPrimeRelayMP1::~CMetroidPrimeRelayMP1() {}

void* CMetroidPrimeRelayMP1::TypesMatch(int type) const {
  if (type == kTI_CMetroidPrimeRelayMP1) {
    return const_cast< CMetroidPrimeRelayMP1* >(this);
  }
  return CEntityMP1::TypesMatch(type);
}

void CMetroidPrimeRelayMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid,
                                            CStateManager& mgr) {
  CEntityMP1::AcceptScriptMsg(msg, uid, mgr);
  switch (msg) {
  case kSM_Start:
  case kSM_Activate:
    CreateMetroidPrime(mgr);
    break;
  }
  if (uid != mMpUid) {
    ForwardScriptMessageToMP(msg, mgr);
  }
}

void CMetroidPrimeRelayMP1::CreateMetroidPrime(CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }
  for (TMP1ObjectIterator< TPhysicsActorMP1List > it(
           GameLogicMP1(mgr).GetGameObjectSmallList(kGOL_PhysicsActor));
       const IMP1EntityBaseGOC* const object = it.Next();) {
    if (TCastToConstPtr< CMetroidPrimeMP1 >(object->GetEntityMP1()) != nullptr) {
      return;
    }
  }

  TAreaId areaId = GetOwnerGOC()->EntityGOC()->GetAreaId();
  const CGameArea* zone = GetOwnerGOC()->EntityGOC()->GetArea()->GetParentArea(mgr);
  if (zone != nullptr && zone->GetRoomType() == NGameArea::kRT_Zone) {
    areaId = zone->GetId();
  }
  mMpUid =
      CMetroidPrimeMP1GOC::CreateMetroidPrimeGameObject(mgr, true, areaId, mXf, mScale, mParms);
}

void CMetroidPrimeRelayMP1::ForwardScriptMessageToMP(EScriptObjectMessage msg,
                                                     CStateManager& mgr) const {
  CMetroidPrimeMP1* prime = TCastToPtr< CMetroidPrimeMP1 >(GameLogicMP1(mgr).ObjectById(mMpUid));
  if (prime == nullptr) {
    return;
  }
  if (msg < kSM_WorldInitialized && msg >= kSM_Registered) {
    return;
  }
  GameLogicMP1(mgr).DeliverScriptMsg(prime, GetUniqueId(), msg);
}
