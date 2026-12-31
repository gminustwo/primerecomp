#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CColorGradeContextSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CContextSceneNode.hpp"
#include "Kyoto/Graphics/CContextSceneNodeCreateData.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CColorGradeContextSceneNodeData : public CContextSceneNodeData {
public:
  CColorGradeContextSceneNodeData(float influenceWeight);
  ~CColorGradeContextSceneNodeData() override;

  float mInfluenceWeight;
};
CHECK_SIZEOF(CColorGradeContextSceneNodeData, 0x10);

class CColorGradeContextSceneNode : public CContextSceneNode {
public:
  CColorGradeContextSceneNode(CScene& scene, TNodeId id, const CColorGradeContextSceneNodeCreateData& createData,
                              const rstl::ncrc_ptr< CColorGradeContextSceneNodeData >& data);
  ~CColorGradeContextSceneNode() override;
  void PullTransferData(CScene& scene) override;

  float GetInfluenceWeight() const;
  const CToken& GetTextureLutToken() const;

private:
  float mInfluenceWeight;
  CToken mTextureLut;
};
CHECK_SIZEOF(CColorGradeContextSceneNode, 0x48);
