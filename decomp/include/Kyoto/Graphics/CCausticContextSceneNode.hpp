#pragma once

#include "Kyoto/Graphics/CCausticContextSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CCausticModelDataSource.hpp"
#include "Kyoto/Graphics/CContextSceneNode.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CMaterialTextureTokenData;

// Has the models of the scene find the moving light as long as it is active. The names of the fields are guesses.
class CCausticContextSceneNode : public CContextSceneNode {
public:
  CCausticContextSceneNode(CScene& scene, TNodeId id, const CCausticContextSceneNodeCreateData& createData,
                           const rstl::ncrc_ptr< CContextSceneNodeData >& data);
  ~CCausticContextSceneNode() override;
  void PullTransferData(CScene& scene) override;
  void Simulate(CScene& scene, float dt) override;

private:
  void EnableExternalData(bool enable);

  SCausticExternalData mExternalData;
  CVector2f mScroll; // a second
  rstl::single_ptr< CMaterialTextureTokenData > mTexture;
  bool mExternalDataEnabled;
};
CHECK_SIZEOF(CCausticContextSceneNode, 0xe0);
