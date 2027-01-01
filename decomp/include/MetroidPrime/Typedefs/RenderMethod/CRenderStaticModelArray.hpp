#pragma once

#include "Kyoto/Graphics/CModelSceneNodeProxy.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRenderStaticModelArray.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/CRenderMethodBase.hpp"
#include "rstl/shared_ptr.hpp"
#include "rstl/vector.hpp"

class CRenderStaticModelArray : public CRenderMethodBase {
public:
  CRenderStaticModelArray(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CRenderStaticModelArray() override;

  TYPEDEF_CLASS(RenderStaticModelArray);

  void Create(CStateManager& mgr, CGameObjectComponent& component, const SLdrModelLightingData& lighting,
              const rstl::ncrc_ptr< CSceneProxy >& scene) override;
  void SetColorEffect(EColorEffect effect, const CColor4f& color) override;
  bool SetAnimUvPhase(float phase) override;
  bool SetAnimUvRate(float rate) override;
  float GetCachedAnimUvPhase() const override;
  float GetCachedAnimUvRate() const override;
  const TSLdrVector< SLdrMaterialDataOverride >& GetMaterialDataOverride() const override;

  // One of the models. All are in the scene, and one of them is shown.
  struct SRenderModelEntry {
    SRenderModelEntry();
    void BuildAnimUvCommands();
    void ClearAnimUvCommands();
    bool SetAnimUvPhase(float phase);
    bool SetAnimUvRate(float rate);
    float GetCachedAnimUvPhase() const;
    float GetCachedAnimUvRate() const;

    rstl::ncrc_ptr< CModelSceneNodeProxy > mNode;
    rstl::weak_ptr< NModelAnimUvDataSourceInstanceCommands::CSetAnimUvRateCommand > mAnimUvRate;
    rstl::weak_ptr< NModelAnimUvDataSourceInstanceCommands::CSetAnimUvPhaseCommand > mAnimUvPhase;
    CModelSceneNodeProxy::TDataSourceDirtyFlags mAnimUvRateFlag;
    CModelSceneNodeProxy::TDataSourceDirtyFlags mAnimUvPhaseFlag;
  };

  void ReinitializeRenderNodes(CStateManager& mgr, CGameObjectComponent& component,
                               const SLdrModelLightingData& lighting);
  void SetCurrentModel(uint model);
  void SetNewCurrentModel(uint model);
  void AdjustCurrentModel(int by); // goes around

private:
  const SLdrRenderStaticModelArray& GetData() const {
    return static_cast< const SLdrRenderStaticModelArray& >(*mProperties);
  }

  inline void ApplyColorEffects();

  rstl::vector< SRenderModelEntry > mEntries;
  uint mCurrentModel;
};
CHECK_SIZEOF(CRenderStaticModelArray, 0x100);
