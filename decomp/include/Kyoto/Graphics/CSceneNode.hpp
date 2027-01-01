#pragma once

#include "Kyoto/Graphics/ISceneNode.hpp"
#include "types.h"

class CScene;
class CSceneNodeMsg;

// What every node of a scene does on the graphics thread's side.
class CSceneNode : public ISceneNode {
public:
  // Takes over what the game's side has left in the node's data since the last picture.
  virtual void PullTransferData(CScene& scene) = 0;
  virtual void HandleMsg(CScene& scene, const CSceneNodeMsg& msg);
  virtual void RemovedFromScene(CScene& scene);
};
CHECK_SIZEOF(CSceneNode, 0x8);
