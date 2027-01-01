#include "Kyoto/CGuid.hpp"
#include "Kyoto/Graphics/CModelSceneNodeCreateData.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/NLightLoaders.hpp"
#include "MetroidPrime/SGOComponentInstanceData.hpp"

namespace NBakedLighting {
SAtlasLookup GetBakedLightingAtlasInfo(const CGameObjectComponent& component) {
  if (const SAtlasLookup* const lookup =
          component.EntityGOC()->GetArea()->BakedLightingManager().GetAtlasLookupForId(component.GetInstanceData().mEditorId)) {
    return *lookup;
  }
  return SAtlasLookup();
}
} // namespace NBakedLighting
