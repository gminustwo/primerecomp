#include "MetroidPrime/COptionsConsoleMP1.hpp"

#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Graphics/CModelSceneNodeCreateData.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/NRenderUtilMPT.hpp"

COptionsConsoleMP1::COptionsConsoleMP1()
: mModel(gpResourceStore->GetObj("CMDL_SwitchModel"))
, mFader(0.f)
, mLoaded(false)
, mTouched(false) {
  mModel.Lock();
}

COptionsConsoleMP1::~COptionsConsoleMP1() { mNode.reset(); }

void COptionsConsoleMP1::Touch(const rstl::ncrc_ptr< CSceneProxy >& scene) {
  if (mTouched || !TryFinishLoad()) {
    return;
  }
  IObjectStore* const store = gpResourceStore;
  const CObjectId& model = mModel.GetObjectTag().GetId();
  CModelSceneNodeProxyMP1* node = nullptr;
  if (model != CObjectId::Invalid()) {
    const CModelSceneNodeCreateData data(
        CRenderSceneNodeCreateData("OptionsScreenConsole"), store, model, CObjectId::Invalid(),
        CModelLightingData::Default(), NBakedLighting::SAtlasLookup(),
        SRenderMaterialOverrideData(), SRenderDepthBiasOverrideData(), NModelSceneNode::TFlags(),
        0.f, uint(-1));
    node = CModelSceneNodeProxyMP1::Build(scene, data, CTransform4f::skIdentity, true);
    node->Set92(1000);
  }
  mNode.reset(node);
  mTouched = true;
}

bool COptionsConsoleMP1::TryFinishLoad() {
  if (!mLoaded) {
    if (!mModel.HasLoaded()) {
      return false;
    }
    mLoaded = true;
  }
  return true;
}

void COptionsConsoleMP1::Update(float dt) {
  if (TryFinishLoad()) {
    mFader = CMath::NeonMin(dt * 2.f + mFader, 1.f);
  }
}

void COptionsConsoleMP1::UpdateLights() {}

void COptionsConsoleMP1::PreRender() {}

void COptionsConsoleMP1::Draw(CGameRenderCommandState& state, float alpha) const {
  if (!mTouched) {
    return;
  }
  const float fade = mFader * alpha;
  const CTransform4f xf = CTransform4f::RotateY(
      CRelAngle::FromDegrees(NRenderUtilMPT::GetSecondsMod900() * 360.f * -0.25f));
  const CModelFlagsMPT flags = __builtin_fabsf(fade - 1.f) < 1e-05f
                                   ? CModelFlagsMPT::Normal()
                                   : CModelFlagsMPT::AlphaBlended(fade)
                                         .DepthCompareUpdate(true, true)
                                         .SetWriteZBufferBeforeRender(true, false);
  const CModelFlagsMPT additive = CModelFlagsMPT::Additive(0.f);
  mNode->SetTransform(xf);
  mNode->QueueRenderPauseScreenModel(state, flags, additive);
}
