#include "Kyoto/Graphics/CSceneProxy.hpp"
#include "MetroidPrime/CSceneManager.hpp"

CUISceneManager::CUISceneManager()
: mOrthographicScene(rstl::make_ncrc_ptr< CSceneProxy >(rstl::ncrc_ptr< CSceneProxy >(), true)) {}

CUISceneManager::~CUISceneManager() {
  if (mOrthographicScene.get() != nullptr) {
    mOrthographicScene->ValidateReadyForDelete();
    mOrthographicScene.reset();
  }
}

const rstl::ncrc_ptr< CSceneProxy >& CUISceneManager::GetOrthographicScene() const { return mOrthographicScene; }

rstl::ncrc_ptr< CSceneProxy >& CUISceneManager::OrthographicScene() { return mOrthographicScene; }

const rstl::ncrc_ptr< CSceneProxy >& CUISceneManager::GetPerspectiveScene() const { return GetMasterScene(); }

rstl::ncrc_ptr< CSceneProxy >& CUISceneManager::PerspectiveScene() { return MasterScene(); }
