#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Graphics/CModelRenderState.hpp"
#include "Kyoto/Graphics/CRenderSceneNodeProxy.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CGuiFrameSceneNodeData;
class CGuiRenderCommandState;
class CGuiWidgetCameraParams;
class CMatrix4f;
class CToken;
class IObjectStore;

namespace NCustomRender {

// One widget of those that are drawn together.
struct SGuiRenderGroup {
  inline SGuiRenderGroup(const CColor4f& color, const CTransform4f& xf,
                         const rstl::reserved_vector< uint, 32 >& meshIndexes)
  : mColor(color), mTransform(xf), mMeshIndexes(meshIndexes) {}

  CColor4f mColor;
  CTransform4f mTransform;
  rstl::reserved_vector< uint, 32 > mMeshIndexes;
};
CHECK_SIZEOF(SGuiRenderGroup, 0xc4);

} // namespace NCustomRender

class CGuiFrameSceneNodeCreateData {
public:
  enum EFlag { kF_Count = 3 }; // the name is a guess
  typedef rstl::enum_bit_field< EFlag, ushort, kF_Count > TFlags;

  CGuiFrameSceneNodeCreateData(const CRenderSceneNodeCreateData& data, IObjectStore& store,
                               const CObjectId& model, const CObjectId& id,
                               const SRenderMaterialOverrideData& materials,
                               const SRenderDepthBiasOverrideData& depthBias, TFlags flags,
                               float x6c);

  // The names are guesses.
  CRenderSceneNodeCreateData mBase;
  IObjectStore* mStore;
  CObjectId mModel;
  CObjectId mId;
  SRenderMaterialOverrideData mMaterials;
  SRenderDepthBiasOverrideData mDepthBias;
  TFlags mFlags;
  float x6c_;
};
CHECK_SIZEOF(CGuiFrameSceneNodeCreateData, 0x70);

// A frame's model in its scene.
class CGuiFrameSceneNodeProxy : public CRenderSceneNodeProxy {
public:
  static CGuiFrameSceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                        const CGuiFrameSceneNodeCreateData& data,
                                        const CTransform4f& xf, bool active);

  CGuiFrameSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                          const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                          const rstl::ncrc_ptr< CGuiFrameSceneNodeData >& data, const CTransform4f& xf,
                          bool active);
  ~CGuiFrameSceneNodeProxy() override;
  void PushTransferData() override;

  void QueueSetup(CGuiRenderCommandState& state, float nearDepth, float farDepth) const;
  void QueueCamera(CGuiRenderCommandState& state, const CMatrix4f& projection,
                   const CVector3f& position, const CVector3f& target) const;
  void QueueRenderMeshNormal_Unsorted(CGuiRenderCommandState& state, int mesh,
                                      const CTransform4f& xf, bool cullFaces,
                                      const CColor4f& color, SDepthModeState depth,
                                      SBlendModeState blend) const;
  void QueueRenderMeshGroup_Normal(
      CGuiRenderCommandState& state,
      rstl::reserved_vector< NCustomRender::SGuiRenderGroup, 32 >&& groups, bool cullFaces,
      SDepthModeState depth, SBlendModeState blend) const;
  void QueueRenderMeshGroup_Batched(
      CGuiRenderCommandState& state,
      rstl::reserved_vector< NCustomRender::SGuiRenderGroup, 32 >&& groups, bool cullFaces,
      SDepthModeState depth, SBlendModeState blend) const;
  void QueueRenderMesh_SamusHelmet(
      CGuiRenderCommandState& state, const CGuiWidgetCameraParams& camera,
      rstl::reserved_vector< NCustomRender::SGuiRenderGroup, 32 >&& groups) const;
  void QueueRenderEnergyBar_Unsorted(CGuiRenderCommandState& state, int mesh,
                                     const CTransform4f& xf, float filled, float shadow,
                                     const CColor4f& fillColor, const CColor4f& shadowColor,
                                     const CColor4f& emptyColor, bool cullFaces,
                                     SDepthModeState depth, SBlendModeState blend) const;
  void QueueRenderMesh_FaceReflection(CGuiRenderCommandState& state, int mesh,
                                      const CTransform4f& xf) const;
  void QueueRenderMesh_VisorOverlay(CGuiRenderCommandState& state, int mesh,
                                    const CTransform4f& xf, const CToken& texture,
                                    const CColor4f& color) const;

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }

private:
  uchar x95_;
  CModelRenderState mState; // the name is a guess
};
CHECK_SIZEOF(CGuiFrameSceneNodeProxy, 0xe0);
