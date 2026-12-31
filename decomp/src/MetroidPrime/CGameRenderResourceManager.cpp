#include "MetroidPrime/CGameRenderResourceManager.hpp"

#include "Kyoto/CResourceFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "MetroidPrime/NRenderLooseData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRenderLooseData.hpp"

CGameRenderResourceManager::CGameRenderResourceManager(const rstl::ncrc_ptr< CSceneProxy >& scene)
: mScene(scene), x18_(false) {}

CGameRenderResourceManager::~CGameRenderResourceManager() {}

void CGameRenderResourceManager::Update() { RebuildContextNodeIfNecessary(mScene); }

bool CGameRenderResourceManager::RebuildContextNodeIfNecessary(const rstl::ncrc_ptr< CSceneProxy >& scene) {
  if (mNode.get() != nullptr) {
    return true;
  }
  if (gpResourceStore == nullptr) {
    return false;
  }
  SLdrRenderLooseData data;
  if (NRenderLooseData::load_render_data(data, *gpResourceFactoryImpl, *gpResourceStore) &&
      data.xc0_ != CObjectId::Invalid()) {
    const CRenderResourcesContextSceneNodeCreateData createData(CContextSceneNodeCreateData("RenderResources"));
    mNode.reset(CRenderResourcesContextSceneNodeProxy::Build(scene, true, 18, createData));
    SRenderResourcesNodeData& resources = mNode->RenderResourcesNodeData();
    resources.mStoreId = gpResourceStore->GetStoreId();
    resources.mShellMaterial = data.xc0_;
  }
  return mNode.get() != nullptr;
}

void CGameRenderResourceManager::UpdateForShutdown() { mNode.reset(); }
