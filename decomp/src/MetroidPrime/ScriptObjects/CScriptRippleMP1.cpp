#include "MetroidPrime/ScriptObjects/CScriptRippleMP1.hpp"

#include "MetroidPrime/CFluidPlaneMP1.hpp"
#include "MetroidPrime/CRippleMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaterMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"

CScriptRippleMP1::CScriptRippleMP1(const CEntityInfoMP1& info, const CVector3f& position,
                                   float magnitude)
: CEntityMP1(info)
, mMagnitude(magnitude >= 0.f ? magnitude : CRippleMP1::kDefaultScale)
, mCenter(position) {}

void CScriptRippleMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender,
                                       CStateManager& mgr) {
  switch (msg) {
  case kSM_Play: {
    if (!GetActive()) {
      return;
    }
    CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    for (auto it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
      if (!IsMP1Connection(mgr, *it, kSS_Active, kSM_Next, true)) {
        continue;
      }
      CUniqueIdEnumerator ids = mgr.ObjectManager().GetUniqueIdListForConnection(it->GetTarget());
      if (ids.HasNext()) {
        if (CScriptWaterMP1* water =
                TCastToPtr< CScriptWaterMP1 >(logic.ObjectById(ids.GetNext()))) {
          water->FluidPlane().CreateRipple(GetUniqueId(), mCenter, mMagnitude, *water, mgr);
        }
      }
    }
    break;
  }
  default:
    CEntityMP1::AcceptScriptMsg(msg, sender, mgr);
    break;
  }
}

void CScriptRippleMP1::Think(float dt, CStateManager& mgr) {}
