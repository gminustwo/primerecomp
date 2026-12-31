#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Graphics/CLight.hpp"
#include "Kyoto/Graphics/CSceneNode.hpp"
#include "Kyoto/Graphics/ISceneNodeBuilder.hpp"
#include "Kyoto/Graphics/LightSceneNodeCreateData.hpp"
#include "Kyoto/Materials/CShadowMaterialData.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "rstl/intrusive_list_hook.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CAABox;
class CGraphicsTextureToken;
class CSceneRenderQuery;
class CSphere;

// What the game's side leaves for a light's node. The names of the fields are guesses.
class CLightSceneNodeData {
public:
  CLightSceneNodeData();
  CLightSceneNodeData(const CLight& light, bool active);

  bool mChanged;
  bool mActive;
  ushort mListId;
  CLight mLight;
  CTransform4f mTransform;
  bool xd8_;
  uchar mGroupId;
};
CHECK_SIZEOF(CLightSceneNodeData, 0xdc);

// A light. The names of the fields are guesses, except the hook's, which is like that of the nodes that are drawn.
class CLightSceneNode final : public CSceneNode {
public:
  typedef CValueVersionId< uint, ushort, ushort, 16, 16 > TNodeId;

  CLightSceneNode(const TNodeId& id, const CLightSceneNodeCreateData& createData,
                  const rstl::ncrc_ptr< CLightSceneNodeData >& data);
  ~CLightSceneNode() override;
  void PullTransferData(CScene& scene) override;

  void Simulate(CScene& scene, float dt);

  const CGraphicsTextureToken* GetGoboTexture() const;
  CTransform4f GetGoboTransform() const;
  rstl::optional_object< SShadowGoboRadialTransformData > GetGoboRadialTransform() const;
  const SSpotShadowMapData* GetSpotShadowMapData() const;
  const SPointShadowMapData* GetPointShadowMapData() const;
  const SDirectionalShadowMapData* GetDirectionalShadowMapData() const;

  bool CheckNodePassesQuery(const CSceneRenderQuery& query, const CAABox& box) const;
  bool CheckNodePassesQuery(const CSceneRenderQuery& query, const CSphere& sphere) const;

  // The names are guesses.
  inline TNodeId GetId() const { return mId; }
  inline const CLight& GetLight() const { return mLight; }
  inline bool IsBaked() const { return mFlags.Has(kLSNF_Baked); }
  inline bool IsStatic() const { return mFlags.Has(kLSNF_Static); }
  inline bool IsFill() const { return mFlags.Has(kLSNF_Fill); }
  inline bool HasFlag3() const { return mFlags.Has(ELightSceneNodeFlag(3)); } // shines on the face in the visor
  inline bool IsActive() const { return mActive; }
  inline bool HasMoved() const { return mMoved; }
  inline bool HasShadowMap() const { return x32_2_; } // the name is a guess
  inline bool HasLuma2Attenuation() const { return mLuma2Attenuation; }
  inline const CTransform4f& GetTransform() const { return mTransform; }

  rstl::intrusive_list_hook< CLightSceneNode, 0, true > mSceneListHook;

private:
  friend class CScene;

  // The names of the fields are guesses.
  struct SGoboData {
    SGoboData(const TCachedToken< CGraphicsTextureToken >& texture,
              const rstl::optional_object< SLightGoboAnimData >& anim,
              const rstl::optional_object< SLightGoboRadialAnimData >& radialAnim);

    TCachedToken< CGraphicsTextureToken > mTexture;
    rstl::optional_object< SLightGoboAnimData > mAnim;
    rstl::optional_object< SLightGoboRadialAnimData > mRadialAnim;
    float mTime;
    bool mLoaded : 1;
  };
  CHECK_SIZEOF(SGoboData, 0x80);

  rstl::ncrc_ptr< CLightSceneNodeData > mData;
  TNodeId mId;
  ushort mListId;
  ushort mListIndex; // the scene's
  TLightSceneNodeFlags mFlags;
  bool mActive : 1;
  bool mMoved : 1;
  bool x32_2_ : 1;
  bool mLuma2Attenuation : 1; // the deferred passes draw these apart
  CLight mLight;
  CTransform4f mTransform;
  rstl::single_ptr< SGoboData > mGobo;
  rstl::single_ptr< SPointShadowMapData > mPointShadow;
  rstl::single_ptr< SSpotShadowMapData > mSpotShadow;
  rstl::single_ptr< SDirectionalShadowMapData > mDirectionalShadow;
  uchar mGroupId;
};
CHECK_SIZEOF(CLightSceneNode, 0x130);

class CLightSceneNodeBuilder : public ISceneNodeBuilder {
public:
  CLightSceneNodeBuilder(const CLightSceneNodeCreateData& createData,
                         const rstl::ncrc_ptr< CLightSceneNodeData >& data);
  ~CLightSceneNodeBuilder() override;
  ISceneNode::EType GetBuilderType() const override;
  virtual CLightSceneNode* Build(const CLightSceneNode::TNodeId& id) const;

private:
  CLightSceneNodeCreateData mCreateData;
  rstl::ncrc_ptr< CLightSceneNodeData > mData;
};
CHECK_SIZEOF(CLightSceneNodeBuilder, 0x120);
