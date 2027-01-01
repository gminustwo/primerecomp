#pragma once

#include "Kyoto/Graphics/CModelSceneNodeProxy.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRenderStaticModel.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/CRenderMethodBase.hpp"
#include "rstl/shared_ptr.hpp"

class CRenderStaticModel : public CRenderMethodBase {
public:
  CRenderStaticModel(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CRenderStaticModel() override;

  TYPEDEF_CLASS(RenderStaticModel);

  void Create(CStateManager& mgr, CGameObjectComponent& component, const SLdrModelLightingData& lighting,
              const rstl::ncrc_ptr< CSceneProxy >& scene) override;
  void EntityLoaded(CStateManager& mgr, CGameObjectComponent& component,
                    const SLdrModelLightingData& lighting) override;
  bool ResetForGeneration(CStateManager& mgr) override;
  void SetColorEffect(EColorEffect effect, const CColor4f& color) override;
  bool SetAnimUvPhase(float phase) override;
  bool SetAnimUvRate(float rate) override;
  float GetCachedAnimUvPhase() const override;
  float GetCachedAnimUvRate() const override;
  const TSLdrVector< SLdrMaterialDataOverride >& GetMaterialDataOverride() const override;

  void BuildAnimUvCommands();
  void ClearAnimUvCommands();
  CObjectId GetModelId() const;
  virtual bool IsOcclusionGate() const;
  virtual uint GetOcclusionId() const;
  inline uint OcclusionId() const { return mOcclusionId; }
  inline bool HasOcclusionGate() const { return GetData().mRenderStaticModelFlags.x6_; } // the names of these two are guesses

private:
  const SLdrRenderStaticModel& GetData() const { return static_cast< const SLdrRenderStaticModel& >(*mProperties); }

  rstl::ncrc_ptr< CModelSceneNodeProxy > mNode;
  rstl::weak_ptr< NModelAnimUvDataSourceInstanceCommands::CSetAnimUvRateCommand > mAnimUvRate;
  rstl::weak_ptr< NModelAnimUvDataSourceInstanceCommands::CSetAnimUvPhaseCommand > mAnimUvPhase;
  CModelSceneNodeProxy::TDataSourceDirtyFlags mAnimUvRateFlag;
  CModelSceneNodeProxy::TDataSourceDirtyFlags mAnimUvPhaseFlag;
  uint mOcclusionId;
};
CHECK_SIZEOF(CRenderStaticModel, 0x128);
