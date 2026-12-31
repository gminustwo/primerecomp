#include "MetroidPrime/ScriptObjects/CCameraHintTriggerMP1.hpp"

#include "Kyoto/Math/CAABox.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"

CCameraHintTriggerMP1::CCameraHintTriggerMP1(const CEntityInfoMP1& info, const CVector3f& scale,
                                             const CTransform4f& xf, bool deactivateOnEnter, bool deactivateOnExit)
: CActorMP1(info, xf, CModelDataMP1(), CMaterialListMP1(kMT_Trigger), CActorParametersMP1(), kInvalidUniqueId)
, mBox(xf, scale)
, mScale(scale)
, mDeactivateOnEnter(deactivateOnEnter)
, mDeactivateOnExit(deactivateOnExit)
, mPlayerInside(false)
, mPlayerWasInside(false) {}

rstl::optional_object< CAABox > CCameraHintTriggerMP1::GetTouchBounds() const {
  return mBox.CalculateAABox(CTransform4f::skIdentity);
}

void CCameraHintTriggerMP1::Touch(CActorMP1& other, CStateManager& mgr) {
  if (TCastToPtr< CPlayerMP1 >(other)) {
    const rstl::optional_object< CAABox > bounds = other.GetTouchBounds();
    if (bounds.valid()) {
      const COBBox box = COBBox::FromAABox(*bounds, CTransform4f::skIdentity);
      mPlayerInside = mBox.OBBIntersectsBox(box);
    }
  }
}

void CCameraHintTriggerMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (mPlayerInside && !mPlayerWasInside) {
    mPlayerWasInside = true;
    SendScriptMsgs(kSS_Entered, mgr, kSM_None);
    if (mDeactivateOnEnter) {
      logic.DeliverScriptMsg(this, kInvalidUniqueId, kSM_Deactivate);
    }
  }
  if (!mPlayerInside && mPlayerWasInside) {
    mPlayerWasInside = false;
    SendScriptMsgs(kSS_Exited, mgr, kSM_None);
    if (mDeactivateOnExit) {
      logic.DeliverScriptMsg(this, kInvalidUniqueId, kSM_Deactivate);
    }
  }
  if (mPlayerInside) {
    SendScriptMsgs(kSS_Inside, mgr, kSM_None);
  }
  mPlayerInside = false;
}
