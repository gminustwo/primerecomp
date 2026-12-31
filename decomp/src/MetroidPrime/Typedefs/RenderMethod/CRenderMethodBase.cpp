#include "MetroidPrime/Typedefs/RenderMethod/CRenderMethodBase.hpp"

#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Graphics/CModelRenderState.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/IRenderMethodNodeVisitor.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/NRenderMethodUtils.hpp"

static const CAABox skDefaultBounds(CVector3f(-0.5f, -0.5f, -0.5f), CVector3f(0.5f, 0.5f, 0.5f));
static const CColor4f skWhite(1.f, 1.f, 1.f, 1.f);

static inline bool IsColor(const CColor4f& color, float r, float g, float b, float a) {
  return color.GetRed() == r && color.GetGreen() == g && color.GetBlue() == b && color.GetAlpha() == a;
}

CRenderMethodBase::CRenderMethodBase(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IRenderMethod(properties)
, mComponent(nullptr)
, mBindPoseBounds(skDefaultBounds)
, mHasEffect0(false)
, mHasEffect1(false)
, mHasEffect2(false)
, mHasEffect3(false)
, mHasEffect4(false)
, mEffect0(skWhite)
, mEffect4(skWhite)
, mEffect1(skWhite)
, mEffect2(skWhite)
, mEffect3(skWhite)
, mActive(true)
, mShouldRender(true)
, mDeactivating(false)
, mRestartAnimUv(false)
, mAffectedByTimeDilation(true)
, mDistanceCulled(false) {}

CRenderMethodBase::~CRenderMethodBase() {}

void CRenderMethodBase::Create(CStateManager& mgr, CGameObjectComponent& component,
                               const SLdrModelLightingData& lighting, const rstl::ncrc_ptr< CSceneProxy >& scene) {
  mComponent = &component;
  mScene = scene;
  mBindPoseBounds = mBindPoseBounds.MakeScaledAABox(component.EntityGOC()->Placement().mScale);
  component.EntityGOC()->AddComponentRenderMethod(mgr, component, *this);
}

void CRenderMethodBase::EntityLoaded(CStateManager& mgr, CGameObjectComponent& component,
                                     const SLdrModelLightingData& lighting) {}

void CRenderMethodBase::Shutdown(CStateManager& mgr, CGameObjectComponent& component) {
  if (mPrimaryNode) {
    mPrimaryNode->SetActive(false);
    mPrimaryNode->OnDelete();
    mPrimaryNode = rstl::ncrc_ptr< CRenderSceneNodeProxy >();
  }
  component.EntityGOC()->RemoveComponentRenderMethod(mgr, component, *this);
}

const rstl::ncrc_ptr< CRenderSceneNodeProxy >& CRenderMethodBase::GetPrimaryNode() const { return mPrimaryNode; }

void CRenderMethodBase::SetActive(bool active) {
  if (mRestartAnimUv && !mActive && active) {
    SetAnimUvPhase(0.f);
  }
  mActive = active;
  if (CChar* character = Character()) {
    if (!character->SetActive(active, CChar::kCE_Yes)) {
      mDeactivating = !active;
    }
  } else if (mPrimaryNode) {
    mPrimaryNode->SetActive(ShouldRender());
  }
}

void CRenderMethodBase::SetShouldRender(bool render) { mShouldRender = render; }

void CRenderMethodBase::UpdateRenderState(const CStateManager& mgr) {
  mPrimaryNode->SetActive(ShouldRender());
  CTransform4f xf = NRenderMethodUtils::get_scaled_transform(*mComponent->EntityGOC());
  const SExternallyDrivenAnimationData* external = GetExternallyDrivenAnimationData();
  if (external && external->mTransform.valid()) {
    xf = xf * *external->mTransform;
  }
  mPrimaryNode->SetTransform(xf);
}

void CRenderMethodBase::SetColorEffect(EColorEffect effect, const CColor4f& color) {
  switch (effect) {
  case kCE_Effect0:
    mEffect0 = color;
    mHasEffect0 = !IsColor(mEffect0, 0.f, 0.f, 0.f, 1.f);
    break;
  case kCE_Effect1:
    mEffect1 = color;
    mHasEffect1 = !IsColor(mEffect1, 0.f, 0.f, 0.f, 1.f);
    break;
  case kCE_Effect2:
    mEffect2 = color;
    mHasEffect2 = !IsColor(mEffect2, 0.f, 0.f, 0.f, 1.f);
    break;
  case kCE_Effect3: {
    float alpha = color.GetAlpha();
    if (__builtin_fabsf(alpha) < 0.00001f) {
      alpha = 0.f;
    } else if (__builtin_fabsf(alpha - 1.f) < 0.00001f) {
      alpha = 1.f;
    }
    mEffect3 = CColor4f(color.GetRed(), color.GetGreen(), color.GetBlue(), alpha);
    mHasEffect3 = !IsColor(mEffect3, 1.f, 1.f, 1.f, 1.f);
    break;
  }
  case kCE_Effect4:
    mEffect4 = color;
    mHasEffect4 = !IsColor(mEffect4, 1.f, 1.f, 1.f, 1.f);
    break;
  }
}

const CColor4f& CRenderMethodBase::GetColorEffect(EColorEffect effect) const {
  switch (effect) {
  case kCE_Effect0:
    return mEffect0;
  case kCE_Effect1:
    return mEffect1;
  case kCE_Effect2:
    return mEffect2;
  case kCE_Effect3:
    return mEffect3;
  case kCE_Effect4:
    return mEffect4;
  }
  return skWhite;
}

const CAABox& CRenderMethodBase::GetBindPoseRenderModelBounds() const { return mBindPoseBounds; }

void CRenderMethodBase::VisitRenderNodes(const CStateManager& mgr, const IRenderMethodNodeVisitor& visitor) const {
  visitor.Visit(mgr, *mPrimaryNode);
}

void CRenderMethodBase::VisitRenderNodesNc(CStateManager& mgr, IRenderMethodNodeVisitorNc& visitor) {
  visitor.Visit(mgr, *mPrimaryNode);
}

void CRenderMethodBase::ApplyColorEffectForModelState(CModelRenderState& state) {
  uint overrides = state.mOverrides & ~CModelRenderState::skOverrideMask;
  if (mHasEffect0) {
    state.x18_ = mEffect0;
    overrides |= CModelRenderState::kOM_Black18;
  }
  if (mHasEffect4) {
    state.x28_ = mEffect4;
    overrides |= CModelRenderState::kOM_White28;
  }
  if (mHasEffect1 || mHasEffect2) {
    CColor4f sum(0.f, 0.f, 0.f, 1.f);
    if (mHasEffect1) {
      sum = CColor4f::Add(sum, mEffect1);
    }
    if (mHasEffect2) {
      sum = CColor4f::Add(sum, mEffect2);
    }
    state.mAdded = sum;
    overrides |= CModelRenderState::kOM_Added;
  }
  if (mHasEffect3) {
    state.mColor = mEffect3;
    overrides |= CModelRenderState::kOM_Color;
  }
  state.mOverrides = overrides;
}

bool CRenderMethodBase::ShouldRender() const {
  return mActive && mShouldRender && mComponent->IsReallyActive() && !mDistanceCulled;
}

void CRenderMethodBase::SetPrimaryNode(const rstl::ncrc_ptr< CRenderSceneNodeProxy >& node) { mPrimaryNode = node; }

void CRenderMethodBase::SetDistanceCulled(bool culled) { mDistanceCulled = culled; }

void CRenderMethodBase::SetAffectedByTimeDilation(bool affected) { mAffectedByTimeDilation = affected; }

CRenderMethodAnim* CRenderMethodBase::AsRenderAnimated() { return nullptr; }

const CRenderMethodAnim* CRenderMethodBase::GetAsRenderAnimated() const { return nullptr; }

CRenderTexture* CRenderMethodBase::AsRenderTexture() { return nullptr; }

const CRenderTexture* CRenderMethodBase::GetAsRenderTexture() const { return nullptr; }

CRenderAnimatedModel* CRenderMethodBase::AsRenderAnimatedModel() { return nullptr; }

const CRenderAnimatedModel* CRenderMethodBase::GetAsRenderAnimatedModel() const { return nullptr; }

CRenderCharacterModel* CRenderMethodBase::AsRenderCharacterModel() { return nullptr; }

const CRenderCharacterModel* CRenderMethodBase::GetAsRenderCharacterModel() const { return nullptr; }

CRenderVertexAnimatedModel* CRenderMethodBase::AsRenderVertexAnimatedModel() { return nullptr; }

const CRenderVertexAnimatedModel* CRenderMethodBase::GetAsRenderVertexAnimatedModel() const { return nullptr; }

IRenderMethod::SExternallyDrivenAnimationData* CRenderMethodBase::ExternallyDrivenAnimationData() {
  return &mExternalAnimation;
}

const IRenderMethod::SExternallyDrivenAnimationData* CRenderMethodBase::GetExternallyDrivenAnimationData() const {
  return &mExternalAnimation;
}
