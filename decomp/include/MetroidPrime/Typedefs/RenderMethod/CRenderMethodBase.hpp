#pragma once

#include "Kyoto/Graphics/CRenderSceneNodeProxy.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/IRenderMethod.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"

class CModelRenderState;

struct IRenderMethod::SExternallyDrivenAnimationData {
  rstl::optional_object< CTransform4f > mTransform; // on top of the entity's
};

// What most of them have in common: a node of the scene and the colors.
class CRenderMethodBase : public IRenderMethod {
public:
  CRenderMethodBase(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CRenderMethodBase() override;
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
  void VisitRenderNodes(const CStateManager& mgr, const IRenderMethodNodeVisitor& visitor) const override;
  void VisitRenderNodesNc(CStateManager& mgr, IRenderMethodNodeVisitorNc& visitor) override;
  void SetDistanceCulled(bool culled) override;
  void SetAffectedByTimeDilation(bool affected) override;
  CRenderMethodAnim* AsRenderAnimated() override;
  const CRenderMethodAnim* GetAsRenderAnimated() const override;
  CRenderTexture* AsRenderTexture() override;
  const CRenderTexture* GetAsRenderTexture() const override;
  CRenderAnimatedModel* AsRenderAnimatedModel() override;
  const CRenderAnimatedModel* GetAsRenderAnimatedModel() const override;
  CRenderCharacterModel* AsRenderCharacterModel() override;
  const CRenderCharacterModel* GetAsRenderCharacterModel() const override;
  CRenderVertexAnimatedModel* AsRenderVertexAnimatedModel() override;
  const CRenderVertexAnimatedModel* GetAsRenderVertexAnimatedModel() const override;
  SExternallyDrivenAnimationData* ExternallyDrivenAnimationData() override;
  const SExternallyDrivenAnimationData* GetExternallyDrivenAnimationData() const override;
  virtual bool ShouldRender() const;

  const rstl::ncrc_ptr< CRenderSceneNodeProxy >& GetPrimaryNode() const;
  void SetPrimaryNode(const rstl::ncrc_ptr< CRenderSceneNodeProxy >& node);
  void ApplyColorEffectForModelState(CModelRenderState& state);

protected:
  CGameObjectComponent* mComponent;
  rstl::ncrc_ptr< CRenderSceneNodeProxy > mPrimaryNode;
  rstl::ncrc_ptr< CSceneProxy > mScene;
  CAABox mBindPoseBounds;
  // Which of the colors below aren't the usual ones. They add up to those of CModelRenderState.
  bool mHasEffect0 : 1;
  bool mHasEffect1 : 1;
  bool mHasEffect2 : 1;
  bool mHasEffect3 : 1;
  bool mHasEffect4 : 1;
  CColor4f mEffect0;
  CColor4f mEffect4;
  CColor4f mEffect1;
  CColor4f mEffect2;
  CColor4f mEffect3;
  SExternallyDrivenAnimationData mExternalAnimation;
  bool mActive : 1;
  bool mShouldRender : 1;
  bool mDeactivating : 1;  // the character isn't done yet; the name is a guess
  bool mRestartAnimUv : 1; // when it becomes active; the name is a guess
  bool mAffectedByTimeDilation : 1;
  bool mDistanceCulled : 1;
};
CHECK_SIZEOF(CRenderMethodBase, 0xe8);
