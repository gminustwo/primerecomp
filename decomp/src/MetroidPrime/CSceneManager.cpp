#include "MetroidPrime/CSceneManager.hpp"

#include "Kyoto/Graphics/CDecalContextSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/CDecalContextSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CSceneProxy.hpp"
#include "MetroidPrime/CGameRenderResourceManager.hpp"
#include "MetroidPrime/CPostFXManager.hpp"
#include "rstl/new.hpp"

CSceneManager::CSceneManager()
: mMasterScene(rstl::make_ncrc_ptr< CSceneProxy >(rstl::ncrc_ptr< CSceneProxy >(), true))
, mCoverColor(0.f, 0.f, 0.f, 0.f)
, mCoverActive(false) {
  mPostFXManager.reset(NEW CPostFXManager(mMasterScene));
  mRenderResourceManager.reset(NEW CGameRenderResourceManager(mMasterScene));
}

CSceneManager::~CSceneManager() {
  mDecalManager.reset();
  mPostFXManager.reset();
  mRenderResourceManager.reset();
  if (mMasterScene.get() != nullptr) {
    mMasterScene->ValidateReadyForDelete();
    mMasterScene.reset();
  }
}

void CSceneManager::BeginFrame(float dt) {}

void CSceneManager::Update(CStateManager& mgr, float dt) {
  mPostFXManager->Update(mgr, dt);
  mRenderResourceManager->Update();
}

void CSceneManager::UpdateForShutdown() {
  if (mMasterScene.get() != nullptr) {
    mMasterScene->UpdateForShutdown();
  }
  if (mPostFXManager.get() != nullptr) {
    mPostFXManager->UpdateForShutdown();
  }
  if (mRenderResourceManager.get() != nullptr) {
    mRenderResourceManager->UpdateForShutdown();
  }
}

rstl::ncrc_ptr< CSceneProxy >& CSceneManager::MasterScene() { return mMasterScene; }

void CSceneManager::PushRenderState(rstl::ncrc_ptr< CSceneProxy >& scene, float elapsed) {
  scene->SyncNodesToTransferBin();
  scene->RequestRemoteNodeSync();
  scene->RequestRemoteNodeSimulate(elapsed);
}

const rstl::ncrc_ptr< CSceneProxy >& CSceneManager::GetMasterScene() const { return mMasterScene; }

void CSceneManager::InitDecalManager() {
  if (mDecalManager.get() == nullptr) {
    mDecalManager.reset(CDecalContextSceneNodeProxy::Build(
        mMasterScene, true, 0, CDecalContextSceneNodeCreateData("DecalManager", false)));
  }
}

bool CSceneManager::HasDecalManager() const { return mDecalManager.get() != nullptr; }

CDecalContextSceneNodeProxy* CSceneManager::DecalManager() { return mDecalManager.get(); }

const CDecalContextSceneNodeProxy* CSceneManager::GetDecalManager() const { return mDecalManager.get(); }

CPostFXManager* CSceneManager::PostFXManager() { return mPostFXManager.get(); }

CPostFXManager* CSceneManager::GetPostFXManager() const { return mPostFXManager.get(); }

// Nothing else of it is in the game: what the fields are isn't known.
namespace NSceneManager {
struct SRenderOptions {
  SRenderOptions();

  void* x0_;
  void* x8_;
  bool x10_;
};

SRenderOptions::SRenderOptions() : x0_(nullptr), x8_(nullptr), x10_(false) {}
} // namespace NSceneManager
