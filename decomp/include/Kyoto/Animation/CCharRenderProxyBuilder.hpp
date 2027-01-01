#pragma once

#include "Kyoto/Graphics/CModelSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/CSkinnedModelSceneNodeProxy.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CObjectId;
class CSceneProxy;
class CTransform4f;
class IObjectStore;

// Makes the nodes for a character's models.
class ICharRenderProxyBuilder {
public:
  typedef rstl::single_ptr< CSkinnedModelSceneNodeProxy > TNodePtr; // which kind of owner is a guess

  virtual ~ICharRenderProxyBuilder();
  virtual TNodePtr Build(const rstl::ncrc_ptr< CSceneProxy >& scene, IObjectStore& store, const CObjectId& model,
                         const CObjectId& area, const CTransform4f& xf, bool active) const = 0;
};

class CCharRenderProxyBuilder : public ICharRenderProxyBuilder {
public:
  CCharRenderProxyBuilder(const CModelLightingData& lighting, const NBakedLighting::SAtlasLookup& atlas,
                          NModelSceneNode::TFlags flags, const char* name);
  ~CCharRenderProxyBuilder() override = default;
  TNodePtr Build(const rstl::ncrc_ptr< CSceneProxy >& scene, IObjectStore& store, const CObjectId& model,
                 const CObjectId& area, const CTransform4f& xf, bool active) const override;
  virtual TNodePtr BuildNode(const rstl::ncrc_ptr< CSceneProxy >& scene, const CModelSceneNodeCreateData& data,
                             const CTransform4f& xf, bool active) const;

private:
  // The names are guesses.
  CModelLightingData mLighting;
  NBakedLighting::SAtlasLookup mAtlas;
  NModelSceneNode::TFlags mFlags;
  const char* mName;
};
CHECK_SIZEOF(CCharRenderProxyBuilder, 0x28);
