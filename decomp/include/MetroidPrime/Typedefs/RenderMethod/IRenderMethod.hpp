#pragma once

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIRenderMethod.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"
#include "rstl/ncrc_ptr.hpp"

class CAABox;
class CChar;
class CColor4f;
class CGameObjectComponent;
class CRenderAnimatedModel;
class CRenderCharacterModel;
class CRenderMethodAnim;
class CRenderTexture;
class CRenderVertexAnimatedModel;
class CSceneProxy;
class CStateManager;
class IRenderMethodNodeVisitor;
class IRenderMethodNodeVisitorNc;
struct SLdrMaterialDataOverride;
struct SLdrModelLightingData;

// How a component is drawn. Which arguments the calls take is in the symbols; the structures and pointers they return
// are named by their functions.
class IRenderMethod : public ITypedefInterface {
public:
  IRenderMethod(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~IRenderMethod() override;

  TYPEDEF_INTERFACE(RenderMethod);

  // Added to the color, multiplied with it and so on; which is which is in CRenderMethodBase. No names are known.
  enum EColorEffect { kCE_Effect0, kCE_Effect1, kCE_Effect2, kCE_Effect3, kCE_Effect4 };
  struct SExternallyDrivenAnimationData;

  virtual void Create(CStateManager& mgr, CGameObjectComponent& component, const SLdrModelLightingData& lighting,
                      const rstl::ncrc_ptr< CSceneProxy >& scene) = 0;
  virtual void EntityLoaded(CStateManager& mgr, CGameObjectComponent& component,
                            const SLdrModelLightingData& lighting) = 0;
  virtual void Shutdown(CStateManager& mgr, CGameObjectComponent& component) = 0;
  virtual bool ResetForGeneration(CStateManager& mgr);
  virtual void SetActive(bool active) = 0;
  virtual void SetShouldRender(bool render) = 0;
  virtual void UpdateRenderState(const CStateManager& mgr) = 0;
  virtual void SetColorEffect(EColorEffect effect, const CColor4f& color) = 0;
  virtual const CColor4f& GetColorEffect(EColorEffect effect) const = 0;
  virtual const CAABox& GetBindPoseRenderModelBounds() const = 0;
  virtual CChar* Character();
  virtual const CChar* GetCharacter() const;
  virtual void SetDepthBias(float bias);
  virtual float GetScriptDataDepthBias() const;
  virtual void VisitRenderNodes(const CStateManager& mgr, const IRenderMethodNodeVisitor& visitor) const = 0;
  virtual void VisitRenderNodesNc(CStateManager& mgr, IRenderMethodNodeVisitorNc& visitor) = 0;
  virtual void SetDistanceCulled(bool culled);
  virtual bool SetAnimUvPhase(float phase) = 0; // whether there is a model for it
  virtual bool SetAnimUvRate(float rate) = 0;
  virtual void SetAffectedByTimeDilation(bool affected) = 0;
  virtual float GetCachedAnimUvPhase() const = 0;
  virtual float GetCachedAnimUvRate() const = 0;
  virtual const TSLdrVector< SLdrMaterialDataOverride >& GetMaterialDataOverride() const = 0;
  virtual CRenderMethodAnim* AsRenderAnimated();
  virtual const CRenderMethodAnim* GetAsRenderAnimated() const;
  virtual CRenderTexture* AsRenderTexture() = 0;
  virtual const CRenderTexture* GetAsRenderTexture() const = 0;
  virtual CRenderAnimatedModel* AsRenderAnimatedModel() = 0;
  virtual const CRenderAnimatedModel* GetAsRenderAnimatedModel() const = 0;
  virtual CRenderCharacterModel* AsRenderCharacterModel() = 0;
  virtual const CRenderCharacterModel* GetAsRenderCharacterModel() const = 0;
  virtual CRenderVertexAnimatedModel* AsRenderVertexAnimatedModel() = 0;
  virtual const CRenderVertexAnimatedModel* GetAsRenderVertexAnimatedModel() const = 0;
  virtual IRenderMethod::SExternallyDrivenAnimationData* ExternallyDrivenAnimationData() = 0;
  virtual const IRenderMethod::SExternallyDrivenAnimationData* GetExternallyDrivenAnimationData() const = 0;
};
CHECK_SIZEOF(IRenderMethod, 0x18);
