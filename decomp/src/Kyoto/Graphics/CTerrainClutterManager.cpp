#include "Kyoto/Graphics/CTerrainClutterManager.hpp"

#include "Kyoto/Graphics/CTerrainSceneNode.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/reserve_by_doubling.hpp"

namespace NTerrainClutter {

CTerrainClutterManager::CTerrainClutterManager() {}

CTerrainClutterManager::~CTerrainClutterManager() {}

void CTerrainClutterManager::RegisterTerrainClutterNode(CTerrainSceneNode* node) {
  if (node != nullptr && rstl::find(mNodes.begin(), mNodes.end(), node) == mNodes.end()) {
    rstl::reserve_by_doubling_for_push_back(mNodes);
    mNodes.push_back(node);
  }
}

void CTerrainClutterManager::UnregisterTerrainClutterNode(CTerrainSceneNode* node) {
  if (node != nullptr) {
    const TNodes::iterator at = rstl::find(mNodes.begin(), mNodes.end(), node);
    if (at != mNodes.end()) {
      mNodes.erase(at);
    }
  }
}

void CTerrainClutterManager::PrepareRenderData(CGraphicsDeviceContext& context, CSceneRenderContext& renderContext) {
  for (CTerrainSceneNode* node : mNodes) {
    node->PrepareClutterRenderData(context, renderContext);
  }
}

} // namespace NTerrainClutter
