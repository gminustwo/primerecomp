#pragma once

#include "Kyoto/Graphics/CContextSceneNode.hpp"
#include "Kyoto/Graphics/CContextSceneNodeCreateData.hpp"
#include "Kyoto/Occlusion/COcclusionNodeDataCollection.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

// The names of the fields are guesses.
class COcclusionContextSceneNodeData : public CContextSceneNodeData {
public:
  COcclusionContextSceneNodeData();
  ~COcclusionContextSceneNodeData() override;

  COcclusionNodeDataCollection mCollection;
};
CHECK_SIZEOF(COcclusionContextSceneNodeData, 0x70);

// What can be seen, on the render thread's side.
class COcclusionContextSceneNode : public CContextSceneNode {
public:
  COcclusionContextSceneNode(CScene& scene, TNodeId id, const CContextSceneNodeCreateData& createData,
                             const rstl::ncrc_ptr< COcclusionContextSceneNodeData >& data);
  ~COcclusionContextSceneNode() override;
  void PullTransferData(CScene& scene) override;

  const COcclusionNodeDataCollection& GetNodeDataCollection() const;
  COcclusionNodeDataCollection& NodeDataCollection();

private:
  COcclusionNodeDataCollection mCollection;
};
CHECK_SIZEOF(COcclusionContextSceneNode, 0x98);
