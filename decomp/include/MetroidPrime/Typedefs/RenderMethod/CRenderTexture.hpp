#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Graphics/CSimpleGeomSceneNodeProxy.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRenderTexture.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/CRenderMethodBase.hpp"

class CRenderTexture : public CRenderMethodBase {
public:
  CRenderTexture(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CRenderTexture() override;

  TYPEDEF_CLASS(RenderTexture);

  void EntityLoaded(CStateManager& mgr, CGameObjectComponent& component,
                    const SLdrModelLightingData& lighting) override;
  void UpdateRenderState(const CStateManager& mgr) override;
  void SetColorEffect(EColorEffect effect, const CColor4f& color) override;
  bool SetAnimUvPhase(float phase) override;
  bool SetAnimUvRate(float rate) override;
  float GetCachedAnimUvPhase() const override;
  float GetCachedAnimUvRate() const override;
  const TSLdrVector< SLdrMaterialDataOverride >& GetMaterialDataOverride() const override;
  CRenderTexture* AsRenderTexture() override;
  const CRenderTexture* GetAsRenderTexture() const override;

  void SetOverrideTexture(const CObjectId& texture, CStateManager& mgr, CGameObjectComponent& component);
  // For a picture that the game draws first.
  const rstl::ncrc_ptr< CSimpleGeomSceneNodeCreateData >&
  BuildCreateDataForInGameTexture(CStateManager& mgr, CGameObjectComponent& component,
                                  const rstl::optional_object< CVector2i >& size);
  void BuildSceneNodeFromInGameTexture(CGameObjectComponent& component);
  void DestroySceneNode();
  bool GetBounds(CAABox& bounds);

private:
  const SLdrRenderTexture& GetData() const { return static_cast< const SLdrRenderTexture& >(*mProperties); }

  inline NSimpleGeom::TOptions Options() const;
  void BuildSceneNode(CObjectId texture, CStateManager& mgr, CGameObjectComponent& component);
  void SetSceneNode(const rstl::ncrc_ptr< CSimpleGeomSceneNodeProxy >& node);

  rstl::ncrc_ptr< CSimpleGeomSceneNodeProxy > mNode;
  CObjectId mOverrideTexture; // instead of the one in the data
  rstl::ncrc_ptr< CSimpleGeomSceneNodeCreateData > mCreateData;
  CColor4f mColor;
  CAABox mBounds; // in the world
};
CHECK_SIZEOF(CRenderTexture, 0x140);
