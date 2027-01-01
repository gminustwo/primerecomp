#include "MetroidPrime/Typedefs/RenderMethod/CRenderMethodGameMode.hpp"

#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CColor4f.hpp"

static const CColor4f skWhite(1.f, 1.f, 1.f, 1.f);

CRenderMethodGameMode::CRenderMethodGameMode(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IRenderMethod(properties)
, mMethod(
      IRenderMethod::BuildFromScriptData(reinterpret_cast< const rstl::rc_ptr< SLdrIRenderMethod >& >(GetData().x8_))) {
}

CRenderMethodGameMode::~CRenderMethodGameMode() {}

TYPEDEF_CLASS_SOURCE(RenderMethodGameMode, 0x91f17031)
TYPEDEF_CLASS_BUILDS(RenderMethodGameMode, RenderMethod)

void CRenderMethodGameMode::Create(CStateManager& mgr, CGameObjectComponent& component,
                                   const SLdrModelLightingData& lighting, const rstl::ncrc_ptr< CSceneProxy >& scene) {
  if (mMethod.get()) {
    mMethod->Create(mgr, component, lighting, scene);
  }
}

void CRenderMethodGameMode::EntityLoaded(CStateManager& mgr, CGameObjectComponent& component,
                                         const SLdrModelLightingData& lighting) {
  if (mMethod.get()) {
    mMethod->EntityLoaded(mgr, component, lighting);
  }
}

void CRenderMethodGameMode::Shutdown(CStateManager& mgr, CGameObjectComponent& component) {
  if (mMethod.get()) {
    mMethod->Shutdown(mgr, component);
  }
}

void CRenderMethodGameMode::SetActive(bool active) {
  if (mMethod.get()) {
    mMethod->SetActive(active);
  }
}

void CRenderMethodGameMode::SetShouldRender(bool render) {
  if (mMethod.get()) {
    mMethod->SetShouldRender(render);
  }
}

void CRenderMethodGameMode::UpdateRenderState(const CStateManager& mgr) {
  if (mMethod.get()) {
    mMethod->UpdateRenderState(mgr);
  }
}

void CRenderMethodGameMode::SetColorEffect(EColorEffect effect, const CColor4f& color) {
  if (mMethod.get()) {
    mMethod->SetColorEffect(effect, color);
  }
}

const CColor4f& CRenderMethodGameMode::GetColorEffect(EColorEffect effect) const {
  return mMethod.get() ? mMethod->GetColorEffect(effect) : skWhite;
}

const CAABox& CRenderMethodGameMode::GetBindPoseRenderModelBounds() const {
  return mMethod.get() ? mMethod->GetBindPoseRenderModelBounds() : CAABox::skZeroBox;
}

CChar* CRenderMethodGameMode::Character() { return mMethod.get() ? mMethod->Character() : nullptr; }

const CChar* CRenderMethodGameMode::GetCharacter() const { return mMethod.get() ? mMethod->GetCharacter() : nullptr; }

void CRenderMethodGameMode::SetDepthBias(float bias) {
  if (mMethod.get()) {
    mMethod->SetDepthBias(bias);
  }
}

float CRenderMethodGameMode::GetScriptDataDepthBias() const {
  return mMethod.get() ? mMethod->GetScriptDataDepthBias() : 0.f;
}

void CRenderMethodGameMode::VisitRenderNodes(const CStateManager& mgr, const IRenderMethodNodeVisitor& visitor) const {
  if (mMethod.get()) {
    mMethod->VisitRenderNodes(mgr, visitor);
  }
}

void CRenderMethodGameMode::VisitRenderNodesNc(CStateManager& mgr, IRenderMethodNodeVisitorNc& visitor) {
  if (mMethod.get()) {
    mMethod->VisitRenderNodesNc(mgr, visitor);
  }
}

bool CRenderMethodGameMode::SetAnimUvPhase(float phase) {
  return mMethod.get() ? mMethod->SetAnimUvPhase(phase) : false;
}

bool CRenderMethodGameMode::SetAnimUvRate(float rate) { return mMethod.get() ? mMethod->SetAnimUvRate(rate) : false; }

void CRenderMethodGameMode::SetAffectedByTimeDilation(bool affected) {
  if (mMethod.get()) {
    mMethod->SetAffectedByTimeDilation(affected);
  }
}

float CRenderMethodGameMode::GetCachedAnimUvPhase() const {
  return mMethod.get() ? mMethod->GetCachedAnimUvPhase() : 0.f;
}

float CRenderMethodGameMode::GetCachedAnimUvRate() const {
  return mMethod.get() ? mMethod->GetCachedAnimUvRate() : 0.f;
}

const TSLdrVector< SLdrMaterialDataOverride >& CRenderMethodGameMode::GetMaterialDataOverride() const {
  // Not checked, unlike the others.
  return mMethod->GetMaterialDataOverride();
}

CRenderTexture* CRenderMethodGameMode::AsRenderTexture() {
  return mMethod.get() ? mMethod->AsRenderTexture() : nullptr;
}

const CRenderTexture* CRenderMethodGameMode::GetAsRenderTexture() const {
  return mMethod.get() ? mMethod->GetAsRenderTexture() : nullptr;
}

CRenderAnimatedModel* CRenderMethodGameMode::AsRenderAnimatedModel() {
  return mMethod.get() ? mMethod->AsRenderAnimatedModel() : nullptr;
}

const CRenderAnimatedModel* CRenderMethodGameMode::GetAsRenderAnimatedModel() const {
  return mMethod.get() ? mMethod->GetAsRenderAnimatedModel() : nullptr;
}

CRenderCharacterModel* CRenderMethodGameMode::AsRenderCharacterModel() {
  return mMethod.get() ? mMethod->AsRenderCharacterModel() : nullptr;
}

const CRenderCharacterModel* CRenderMethodGameMode::GetAsRenderCharacterModel() const {
  return mMethod.get() ? mMethod->GetAsRenderCharacterModel() : nullptr;
}

CRenderVertexAnimatedModel* CRenderMethodGameMode::AsRenderVertexAnimatedModel() {
  return mMethod.get() ? mMethod->AsRenderVertexAnimatedModel() : nullptr;
}

const CRenderVertexAnimatedModel* CRenderMethodGameMode::GetAsRenderVertexAnimatedModel() const {
  return mMethod.get() ? mMethod->GetAsRenderVertexAnimatedModel() : nullptr;
}

IRenderMethod::SExternallyDrivenAnimationData* CRenderMethodGameMode::ExternallyDrivenAnimationData() {
  return mMethod.get() ? mMethod->ExternallyDrivenAnimationData() : nullptr;
}

const IRenderMethod::SExternallyDrivenAnimationData* CRenderMethodGameMode::GetExternallyDrivenAnimationData() const {
  return mMethod.get() ? mMethod->GetExternallyDrivenAnimationData() : nullptr;
}
