#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "Kyoto/Graphics/CTextSceneNodeProxy.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Text/NRenderText.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CColor4f;
class CMaterialInstanceData;

// Draws a text: all of a page at once, or one letter after the other. The names of the fields are guesses.
class CTextSceneNode : public CRenderSceneNode {
public:
  CTextSceneNode(TNodeId id, const CTextSceneNodeCreateData& createData,
                 const rstl::ncrc_ptr< CTextSceneNodeData >& data);
  ~CTextSceneNode() override;
  void PullTransferData(CScene& scene) override;
  void Simulate(CScene& scene, float dt) override;
  void PreRenderForScene(CScene& scene) override;
  void PreRenderForContextConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                     const CSceneRenderContext& renderContext, CSceneRenderBins& bins) override;
  void RenderDepthSortedEntry(const CScene& scene, CGraphicsDeviceContext& context,
                              CSceneRenderContext& renderContext, const SSceneRenderSortEntry& entry) const override;
  const CAABox& GetBounds() const override;
  const CTransform4f& GetTransform() const override;
  virtual void OnTextMeshesBuilt();

  // Goes on with the font, the pictures and the meshes, as far as they are loaded.
  void TrySetup();
  void BuildTextMeshes();
  const CAABox& GetLocalBounds() const;
  bool IsSafeToRender() const;

protected:
  enum EState {
    kS_Start,
    kS_WaitForImages,
    kS_BuildMeshes,
    kS_Ready,
    // The same with the meshes of the text before still there.
    kS_RebuildStart,
    kS_RebuildWaitForImages
  };

  static void BuildCameraOrientedTransform(const CScene& scene, const CTransform4f& xf, CTransform4f& out);
  void RenderTypeWriteText(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                           const CColor4f& color) const;
  void RenderFullTextMesh(const NRenderText::STextMesh& mesh, CGraphicsDeviceContext& context,
                          const CSceneRenderContext& renderContext) const;
  void RenderPartialTextMesh(const NRenderText::STextMesh& mesh, uint page, uint firstQuad, uint numQuads,
                             CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                             const CMaterialInstanceData* material) const;

  // The one in the place of a character of the page, or null. The name is a guess.
  inline const NRenderText::STaggedImage* FindImage(uint character) const;

  NRenderText::SRenderTextInfo mText;
  rstl::optional_object< TCachedToken< CFont > > mFont;
  rstl::growable_reserved_vector< TCachedToken< CGraphicsTextureToken >, 4 > mImageTextures;
  CTransform4f mTransform;
  CTransform4f mDrawnTransform;
  CAABox mWorldBounds;
  CTransform4f mPixelScale; // makes a pixel of the font one of the screen's
  float mTime;
  float mAge;
  uint mPageNo;
  // With the type write option: how many are there as a whole, and how much of each one after them.
  uint mNumShownCharacters;
  uint mNumShownQuads; // the same without the pictures
  rstl::vector< float > mFadingAlphas;
  EState mState;
  bool mBoundsChanged : 1;
  bool mTypeWriteChanged : 1;
  bool mPagesChanged : 1;
};
CHECK_SIZEOF(CTextSceneNode, 0xd88);
