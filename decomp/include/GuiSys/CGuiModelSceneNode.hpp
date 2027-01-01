#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CGuiModelCreateData;
class CRenderModel;
class IObjectStore;

// What the game's side leaves for the node. The names of the fields of both classes are guesses.
class CGuiModelNodeData : public CRenderSceneNodeData {
public:
  CGuiModelNodeData();

  bool mFlagsChanged : 1;
  CModelFlagsMPT mFlags;
};
CHECK_SIZEOF(CGuiModelNodeData, 0x60);

// A model that the HUD draws, in the scene.
class CGuiModelSceneNode final : public CRenderSceneNode {
public:
  CGuiModelSceneNode(TNodeId id, const CGuiModelCreateData& createData,
                     const rstl::ncrc_ptr< CGuiModelNodeData >& data);
  ~CGuiModelSceneNode() override;
  void PullTransferData(CScene& scene) override;
  void RenderUnsortedCustomConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                      const CSceneRenderContext& renderContext,
                                      const IRenderSceneNodeCustomData* data) const override;
  const CAABox& GetBounds() const override;
  const CTransform4f& GetTransform() const override;

  void Initialize(); // once the model is there
  const CRenderModel* GetRenderModel() const;
  void RenderUnsortedNormal(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                            const CModelFlagsMPT& flags) const;

  inline const CModelFlagsMPT& GetFlags() const { return mFlags; } // the name is a guess

private:
  bool mInitialized;
  IObjectStore* mStore;
  CObjectId mAreaId;
  rstl::optional_object< TCachedToken< CRenderModel > > mModel;
  CAABox mModelBounds;
  CAABox mBounds;
  CTransform4f mTransform;
  CModelFlagsMPT mFlags;
};
CHECK_SIZEOF(CGuiModelSceneNode, 0xf0);
