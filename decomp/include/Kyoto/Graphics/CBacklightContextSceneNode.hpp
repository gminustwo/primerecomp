#pragma once

#include "Kyoto/Graphics/CContextSceneNode.hpp"
#include "Kyoto/Graphics/CContextSceneNodeCreateData.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

// How strongly things are lit from behind and from above.
class CBacklightContextSceneNodeCreateData : public CContextSceneNodeCreateData {
public:
  CBacklightContextSceneNodeCreateData(const char* name, float backCoeff, float topCoeff);

  float mBackCoeff;
  float mTopCoeff;
};
CHECK_SIZEOF(CBacklightContextSceneNodeCreateData, 0x10);

class CBacklightContextSceneNodeData : public CContextSceneNodeData {
public:
  CBacklightContextSceneNodeData(float backCoeff, float topCoeff);
  ~CBacklightContextSceneNodeData() override;

  float mBackCoeff;
  float mTopCoeff;
};
CHECK_SIZEOF(CBacklightContextSceneNodeData, 0x18);

class CBacklightContextSceneNode : public CContextSceneNode {
public:
  CBacklightContextSceneNode(CScene& scene, TNodeId id, const CBacklightContextSceneNodeCreateData& createData,
                             const rstl::ncrc_ptr< CBacklightContextSceneNodeData >& data);
  ~CBacklightContextSceneNode() override;
  void PullTransferData(CScene& scene) override;

  float GetBackCoeff() const;
  float GetTopCoeff() const;

private:
  float mBackCoeff;
  float mTopCoeff;
};
CHECK_SIZEOF(CBacklightContextSceneNode, 0x40);
