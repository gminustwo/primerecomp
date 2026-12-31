#include "MetroidPrime/ScriptObjects/CScriptShadowProjectorMP1.hpp"

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/TCastTo.hpp"

CScriptShadowProjectorMP1::CScriptShadowProjectorMP1(const CEntityInfoMP1& info, const CTransform4f& xf, float scale,
                                                     const CVector3f& offset, float zOffsetAdjust, float opacity,
                                                     float opacityRecip, bool persistent, int textureSize)
: CActorMP1(info, xf, CModelDataMP1(), CMaterialListMP1(), CActorParametersMP1(), kInvalidUniqueId)
, mScale(scale)
, mOffset(offset)
, mZOffsetAdjust(zOffsetAdjust)
, mOpacity(opacity)
, mOpacityRecip(__builtin_fabsf(opacity) < 0.00001f ? 1.f : opacityRecip / opacity)
, mTarget(kInvalidUniqueId)
, mTextureSize(textureSize)
, mPersistent(persistent)
, mShadowInvalidated(false) {}

CScriptShadowProjectorMP1::~CScriptShadowProjectorMP1() {}

void CScriptShadowProjectorMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  CActorMP1::AcceptScriptMsg(msg, sender, mgr);
  switch (msg) {
  case kSM_InitializedInArea: {
    CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    for (auto it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
      if (it->mEvent == TranslateScriptStateToEvent(kSS_Play, true)) {
        const CActorMP1* const actor = TCastToPtr< CActorMP1 >(logic.ObjectById(logic.GetIdForScript(it->GetTarget())));
        if (actor != nullptr && actor->HasModelData()) {
          mTarget = actor->GetUniqueId();
          break;
        }
      }
    }
    if (mTarget == kInvalidUniqueId) {
      logic.DeleteObjectRequest(GetUniqueId());
      break;
    }
  }
    [[fallthrough]];
  case kSM_Activate:
  case kSM_Deactivate:
    if (GetActive() && mTarget != kInvalidUniqueId && mOpacity > 0.f) {
      const NCustomRender::SShadowMapLodParams lod = {0, 0, 255};
      mProjectedShadow.reset(NEW CShadowProjectorMP1(kSPS_Decal, mTextureSize, lod));
    } else {
      mProjectedShadow.reset();
    }
    break;
  case kSM_Deleted:
    mProjectedShadow.reset();
    break;
  case kSM_Decrement:
    if (GetActive() && mOpacity > 0.f) {
      mShadowInvalidated = true;
    }
    break;
  default:
    break;
  }
}

void CScriptShadowProjectorMP1::AddToRenderer(const CFrustumPlanes&, const CStateManager& mgr) const {
  if (mProjectedShadow.get() != nullptr) {
    mProjectedShadow->AddToRenderer(mgr);
  }
}

void CScriptShadowProjectorMP1::PreRender(CStateManager& mgr, const CFrustumPlanes&) {
  SetPreRenderClipped(true);
  if (mProjectedShadow.get() == nullptr) {
    return;
  }
  CActorMP1* const actor = TCastToPtr< CActorMP1 >(GameLogicMP1(mgr).ObjectById(mTarget));
  if (actor == nullptr || !actor->HasModelData()) {
    mTarget = kInvalidUniqueId;
    return;
  }
  if (!actor->GetActive() || actor->GetModelData()->GetSceneNodeProxy(CModelDataMP1::EWhichModel(0)) == nullptr) {
    return;
  }
  if (actor->HasAnimation()) {
    actor->AnimationData()->PreRender(mgr);
  }
  mProjectedShadow->CalculateProjectionInfo(mgr, *GetOwnerGOC(), *actor->GetModelData(), actor->GetTransform(),
                                            kSPM_Zero, mScale, mOpacity);
}

void CScriptShadowProjectorMP1::Think(float dt, CStateManager& mgr) {
  if (GetActive() && mShadowInvalidated) {
    mOpacity -= mOpacityRecip * dt;
    if (mOpacity <= 0.f) {
      mOpacity = 0.f;
      mProjectedShadow.reset();
      mShadowInvalidated = false;
      SendScriptMsgs(kSS_Zero, mgr, kSM_None);
    }
  }
}
