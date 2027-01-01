#include "Collision/NCollision.hpp"

#include "Collision/CCollisionModConAdapter.hpp"
#include "Kyoto/CResourceLoaderManager.hpp"
#include "Kyoto/Graphics/NModConFormat.hpp"
#include "Kyoto/SFactoryDefinition.hpp"

extern const SFactoryDefinition FAABoxCollisionTreeFactoryDef;
extern const SFactoryDefinition FOBBoxCollisionTreeFactoryDef;

void NCollision::register_loaders(CResourceLoaderManager* manager) {
  NModConFormat::set_mod_con_collision_tree_builder(&CCollisionModConAdapter::BuildCollisionTreeData);
  manager->AddFactory(FAABoxCollisionTreeFactoryDef);
  manager->AddFactory(FOBBoxCollisionTreeFactoryDef);
  manager->AddResourceLoaderProvider(
      'MCON', CResourceLoaderManager::FLoaderProvider(&NModConFormat::build_mod_con_resource_loader));
}
