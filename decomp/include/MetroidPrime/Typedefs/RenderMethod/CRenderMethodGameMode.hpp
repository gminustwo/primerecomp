#pragma once

#include "MetroidPrime/ScriptLoader/SLdrRenderMethodGameMode.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/IRenderMethod.hpp"

class CRenderMethodGameMode : public IRenderMethod {
public:
  CRenderMethodGameMode(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CRenderMethodGameMode() override;

  TYPEDEF_CLASS(RenderMethodGameMode);

  void Create(CStateManager& mgr, CGameObjectComponent& component, const SLdrModelLightingData& lighting,
              const rstl::ncrc_ptr< CSceneProxy >& scene) override;
  void EntityLoaded(CStateManager& mgr, CGameObjectComponent& component,
                    const SLdrModelLightingData& lighting) override;
  void Shutdown(CStateManager& mgr, CGameObjectComponent& component) override;
  void SetActive(bool active) override;
  void SetShouldRender(bool render) override;
  void UpdateRenderState(const CStateManager& mgr) override;
  void SetColorEffect(EColorEffect effect, const CColor4f& color) override;
  const CColor4f& GetColorEffect(EColorEffect effect) const override;
  const CAABox& GetBindPoseRenderModelBounds() const override;
  CChar* Character() override;
  const CChar* GetCharacter() const override;
  void SetDepthBias(float bias) override;
  float GetScriptDataDepthBias() const override;
  void VisitRenderNodes(const CStateManager& mgr, const IRenderMethodNodeVisitor& visitor) const override;
  void VisitRenderNodesNc(CStateManager& mgr, IRenderMethodNodeVisitorNc& visitor) override;
  bool SetAnimUvPhase(float phase) override;
  bool SetAnimUvRate(float rate) override;
  void SetAffectedByTimeDilation(bool affected) override;
  float GetCachedAnimUvPhase() const override;
  float GetCachedAnimUvRate() const override;
  const TSLdrVector< SLdrMaterialDataOverride >& GetMaterialDataOverride() const override;
  CRenderTexture* AsRenderTexture() override;
  const CRenderTexture* GetAsRenderTexture() const override;
  CRenderAnimatedModel* AsRenderAnimatedModel() override;
  const CRenderAnimatedModel* GetAsRenderAnimatedModel() const override;
  CRenderCharacterModel* AsRenderCharacterModel() override;
  const CRenderCharacterModel* GetAsRenderCharacterModel() const override;
  CRenderVertexAnimatedModel* AsRenderVertexAnimatedModel() override;
  const CRenderVertexAnimatedModel* GetAsRenderVertexAnimatedModel() const override;
  IRenderMethod::SExternallyDrivenAnimationData* ExternallyDrivenAnimationData() override;
  const IRenderMethod::SExternallyDrivenAnimationData* GetExternallyDrivenAnimationData() const override;

private:
  const SLdrRenderMethodGameMode& GetData() const {
    return static_cast< const SLdrRenderMethodGameMode& >(*mProperties);
  }

  rstl::auto_ptr< IRenderMethod > mMethod;
};
CHECK_SIZEOF(CRenderMethodGameMode, 0x28);
