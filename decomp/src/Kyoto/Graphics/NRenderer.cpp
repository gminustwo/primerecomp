#include "Kyoto/Graphics/NRenderer.hpp"

#include "Kyoto/Alloc/TPooledThreadAllocator.hpp"
#include "Kyoto/CResourceLoaderManager.hpp"
#include "Kyoto/Graphics/CGraphicsModelResourceLoader.hpp"
#include "Kyoto/Graphics/CLavaSurfaceSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CMaterialResourceLoader.hpp"
#include "Kyoto/Graphics/CModConSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CTextureResourceLoader.hpp"
#include "Kyoto/Graphics/CWorldModelSceneNodeProxy.hpp"
#include "Kyoto/Graphics/NBakedLighting.hpp"
#include "Kyoto/Graphics/NModelFormat.hpp"
#include "Kyoto/Graphics/NShaderHint.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/Materials/NMaterialFormat.hpp"
#include "Kyoto/Materials/NMaterialInstance.hpp"
#include "Kyoto/SFactoryDefinition.hpp"

extern const SFactoryDefinition FOcclusionFactoryDef;

namespace NRenderer {

typedef rstl_pool::TPooledThreadAllocator< IAllocator::ECategory(35) > TLoaderAllocator;

// The game keeps no names of these.
static rstl::ncrc_ptr< IResourceLoader > BuildModelLoader() {
  return rstl::allocate_ncrc_ptr< CGraphicsModelResourceLoader >(
      TLoaderAllocator(), CGraphicsModelResourceLoader::BuildModelLoadContext());
}

static rstl::ncrc_ptr< IResourceLoader > BuildSkinnedModelLoader() {
  return rstl::allocate_ncrc_ptr< CGraphicsModelResourceLoader >(
      TLoaderAllocator(), CGraphicsModelResourceLoader::BuildSkinnedModelLoadContext());
}

static rstl::ncrc_ptr< IResourceLoader > BuildWorldModelLoader() {
  return rstl::allocate_ncrc_ptr< CGraphicsModelResourceLoader >(
      TLoaderAllocator(), CGraphicsModelResourceLoader::BuildWorldModelLoadContext());
}

static rstl::ncrc_ptr< IResourceLoader > BuildTextureLoader() {
  return rstl::allocate_ncrc_ptr< CTextureResourceLoader >(TLoaderAllocator());
}

static rstl::ncrc_ptr< IResourceLoader > BuildMaterialLoader() {
  return rstl::allocate_ncrc_ptr< CMaterialResourceLoader >(TLoaderAllocator());
}

void register_loaders(CResourceLoaderManager* manager) {
  typedef CResourceLoaderManager::FLoaderProvider FLoaderProvider;
  manager->AddFactory(FOcclusionFactoryDef);
  manager->AddFactory(NMaterialInstance::material_instance_factory_def());
  manager->AddFactory(NShaderHint::shader_hint_factory_def());
  manager->AddResourceLoaderProvider(__builtin_bswap32(NModelFormat::k4CC_ModelAsset.GetValue()),
                                     FLoaderProvider(&BuildModelLoader));
  manager->AddResourceLoaderProvider(__builtin_bswap32(NModelFormat::k4CC_SkinnedModelAsset.GetValue()),
                                     FLoaderProvider(&BuildSkinnedModelLoader));
  manager->AddResourceLoaderProvider(__builtin_bswap32(NModelFormat::k4CC_WorldModelAsset.GetValue()),
                                     FLoaderProvider(&BuildWorldModelLoader));
  manager->AddResourceLoaderProvider(__builtin_bswap32(NTextureFormat::k4CC_TextureAsset.GetValue()),
                                     FLoaderProvider(&BuildTextureLoader));
  manager->AddResourceLoaderProvider(__builtin_bswap32(NMaterialFormat::k4CC_MaterialAsset.GetValue()),
                                     FLoaderProvider(&BuildMaterialLoader));
  NBakedLighting::register_resource_loaders(manager);
}

void register_default_proxy_builders() {
  CModConSceneNodeProxy::sModConSceneNodeProxyBuilder = &CModConSceneNodeProxy::Build;
  CWorldModelSceneNodeProxy::sWorldModelSceneNodeProxyBuilder = &CWorldModelSceneNodeProxy::Build;
  CLavaSurfaceSceneNodeProxy::spBuilder = &CLavaSurfaceSceneNodeProxy::Build;
}

} // namespace NRenderer
