#include "MetroidPrime/ScriptObjects/CScriptCameraFilterKeyframeMP1.hpp"

#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Components/CCameraFilterKeyframeMP1GOC.hpp"

using NCameraFilterMP1::CCameraFilterPass;

CScriptCameraFilterKeyframeMP1::CScriptCameraFilterKeyframeMP1(const CEntityInfoMP1& info, uint type, uint shape,
                                                               uint filterIdx, uint unknown, const CColor4f& color,
                                                               float timeIn, float timeOut, CObjectId texture)
: CEntityMP1(info)
, mType(CCameraFilterPass::EFilterType(type))
, mShape(CCameraFilterPass::EFilterShape(shape))
, mFilterIdx(CStateManagerGameLogicMP1::ECameraFilterStage(filterIdx))
, x28_(unknown)
, mColor(color)
, mTimeIn(timeIn)
, mTimeOut(timeOut)
, mFilterOn(false)
, mOnlyInCinematic(false)
, mTimeToIn(-1.f)
, mTimeToOut(-1.f) {
  if (gpResourceStore != nullptr && !(texture == CObjectId::Invalid())) {
    const CObjectId area = info.GetOwner()->EntityGOC()->GetArea()->GetAssetId();
    mTexture = gpResourceStore->GetObj(NTextureFormat::build_texture_tag(texture, area));
    mTexture->Lock();
  }
}

CScriptCameraFilterKeyframeMP1::~CScriptCameraFilterKeyframeMP1() {}

void CScriptCameraFilterKeyframeMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  switch (msg) {
  case kSM_Increment:
    if (GetActive()) {
      logic.CameraFilterPass(mFilterIdx)
          .SetFilter(mType, mShape, mTimeIn, mColor, mTexture,
                     rstl::optional_object< NCameraFilterMP1::SRadialGradientColorData >());
      mFilterOn = true;
      mOnlyInCinematic = logic.GetCameraManager()->IsInCinematicCamera() ||
                         mShape == CCameraFilterPass::kFS_CinemaBars;
      mTimeToIn = mTimeIn;
    }
    break;
  case kSM_Decrement:
    if (GetActive()) {
      logic.CameraFilterPass(mFilterIdx).DisableFilter(mTimeOut);
      mFilterOn = false;
      mTimeToOut = mTimeOut;
    }
    break;
  case kSM_Deactivate:
  case kSM_Deleted:
    if (GetActive() && mFilterOn) {
      logic.CameraFilterPass(mFilterIdx).DisableFilter(0.f);
      mFilterOn = false;
    }
    break;
  default:
    break;
  }
  CEntityMP1::AcceptScriptMsg(msg, sender, mgr);
}

void CScriptCameraFilterKeyframeMP1::Think(float dt, CStateManager& mgr) {
  if (mFilterOn && mOnlyInCinematic && !GameLogicMP1(mgr).GetCameraManager()->IsInCinematicCamera()) {
    AcceptScriptMsg(kSM_Decrement, kInvalidUniqueId, mgr);
  }
  if (CCameraFilterKeyframeMP1GOC* component = CCameraFilterKeyframeMP1GOC::CastToPtr(mOwner)) {
    const NScriptMsg::EScriptEvent& in = component->GetInterpolateInCompleteEvent();
    if (mTimeToIn >= 0.f) {
      mTimeToIn -= dt;
      if (mTimeToIn < 0.f) {
        component->QueueScriptMsgs(in, mgr);
      }
    }
    const NScriptMsg::EScriptEvent& out = component->GetInterpolateOutCompleteEvent();
    if (mTimeToOut >= 0.f) {
      mTimeToOut -= dt;
      if (mTimeToOut < 0.f) {
        component->QueueScriptMsgs(out, mgr);
      }
    }
  }
}
