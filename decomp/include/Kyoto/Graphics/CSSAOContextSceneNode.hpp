#pragma once

#include "Kyoto/Graphics/CContextSceneNode.hpp"
#include "Kyoto/Graphics/CContextSceneNodeCreateData.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

// How to darken corners. The names of the fields aren't known.
struct SSSAOData {
  SSSAOData();

  float x0_;
  float x4_;
  float x8_;
  float xc_;
  float x10_;
};
CHECK_SIZEOF(SSSAOData, 0x14);

class CSSAOContextSceneNodeData : public CContextSceneNodeData {
public:
  CSSAOContextSceneNodeData();

  SSSAOData mSSAO; // the name is a guess, like the others
};
CHECK_SIZEOF(CSSAOContextSceneNodeData, 0x20);

class CSSAOContextSceneNode : public CContextSceneNode {
public:
  CSSAOContextSceneNode(CScene& scene, TNodeId id, const CContextSceneNodeCreateData& createData,
                        const rstl::ncrc_ptr< CSSAOContextSceneNodeData >& data);
  ~CSSAOContextSceneNode() override;
  void PullTransferData(CScene& scene) override;

  inline const SSSAOData& GetSSAOData() const { return mSSAO; } // the name is a guess

private:
  SSSAOData mSSAO;
};
CHECK_SIZEOF(CSSAOContextSceneNode, 0x48);
