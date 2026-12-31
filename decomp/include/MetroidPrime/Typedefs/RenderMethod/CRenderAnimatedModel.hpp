#pragma once

#include "MetroidPrime/ScriptLoader/SLdrRenderAnimatedModel.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/CRenderAnimatedModelSelectOptions.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/CRenderMethodAnim.hpp"
#include "rstl/reserved_vector.hpp"

struct SRenderMaterialOverrideData;

class CRenderAnimatedModel : public CRenderMethodAnim {
public:
  CRenderAnimatedModel(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CRenderAnimatedModel() override;

  TYPEDEF_CLASS(RenderAnimatedModel);

  void Create(CStateManager& mgr, CGameObjectComponent& component, const SLdrModelLightingData& lighting,
              const rstl::ncrc_ptr< CSceneProxy >& scene) override;
  void UpdateRenderState(const CStateManager& mgr) override;
  float GetScriptDataDepthBias() const override;
  const TSLdrVector< SLdrMaterialDataOverride >& GetMaterialDataOverride() const override;
  CRenderAnimatedModel* AsRenderAnimatedModel() override;
  const CRenderAnimatedModel* GetAsRenderAnimatedModel() const override;
  void AnimationThink(CStateManager& mgr, float dt) override;
  void InitializeAnimationStates() override;
  float GetScriptedPlaybackRate() const override;
  const rstl::string& GetScriptedParamDatabaseName(int database) const override;

  bool SelectModel(const CRenderAnimatedModelSelectOptions& options);
  void MakeRenderMaterialOverrideData(SRenderMaterialOverrideData& data) const;
  void AnimMovement(CStateManager& mgr);

private:
  const SLdrRenderAnimatedModel& GetData() const { return static_cast< const SLdrRenderAnimatedModel& >(*mProperties); }

  rstl::reserved_vector< int, 10 > mStates; // -1: the character doesn't have it
  int x224_;
  int x228_;
  float x22c_;
  int x230_;
};
CHECK_SIZEOF(CRenderAnimatedModel, 0x240);
