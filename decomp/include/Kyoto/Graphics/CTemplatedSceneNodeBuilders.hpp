#pragma once

#include "Kyoto/Graphics/ISceneNodeBuilder.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

// The builders for each class of nodes. They keep a copy of the create data, and the data that both sides share.

template < typename TNode, typename TCreateData, typename TData >
class CTemplatedRenderSceneNodeBuilder : public CRenderSceneNodeBuilder {
public:
  inline CTemplatedRenderSceneNodeBuilder(const TCreateData& createData, const rstl::ncrc_ptr< TData >& data)
  : mCreateData(createData), mData(data) {}
  ~CTemplatedRenderSceneNodeBuilder() override {}
  rstl::ncrc_ptr< CRenderSceneNode > Build(CScene& scene, TNodeId id) const override {
    return rstl::make_ncrc_ptr< TNode >(scene, id, mCreateData, mData);
  }

private:
  TCreateData mCreateData;
  rstl::ncrc_ptr< TData > mData;
};

// For nodes that don't need the scene to be made.
template < typename TNode, typename TCreateData, typename TData >
class CTemplatedRenderSceneNodeBuilder_NoScene : public CRenderSceneNodeBuilder {
public:
  inline CTemplatedRenderSceneNodeBuilder_NoScene(const TCreateData& createData, const rstl::ncrc_ptr< TData >& data)
  : mCreateData(createData), mData(data) {}
  ~CTemplatedRenderSceneNodeBuilder_NoScene() override {}
  rstl::ncrc_ptr< CRenderSceneNode > Build(CScene&, TNodeId id) const override {
    return rstl::make_ncrc_ptr< TNode >(id, mCreateData, mData);
  }

private:
  TCreateData mCreateData;
  rstl::ncrc_ptr< TData > mData;
};

template < typename TNode, typename TCreateData, typename TData >
class CTemplatedContextNodeBuilder : public CContextSceneNodeBuilder {
public:
  inline CTemplatedContextNodeBuilder(const TCreateData& createData, const rstl::ncrc_ptr< TData >& data)
  : mCreateData(createData), mData(data) {}
  ~CTemplatedContextNodeBuilder() override {}
  rstl::ncrc_ptr< CContextSceneNode > Build(CScene& scene, TNodeId id) const override {
    return rstl::make_ncrc_ptr< TNode >(scene, id, mCreateData, mData);
  }

private:
  TCreateData mCreateData;
  rstl::ncrc_ptr< TData > mData;
};
