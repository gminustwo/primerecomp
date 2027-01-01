#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NStateManager.hpp"

namespace NStateManager {

CStateManager* FindStateManagerByGOC(const rstl::array< rstl::weak_ptr< CStateManager >, 7 >& managers,
                                     const CGameObjectComponent& component) {
  for (int i = 0; i < 7; ++i) {
    const rstl::strong_ptr< CStateManager > mgr(managers[i]);
    if (mgr.get() != nullptr) {
      const CGameObjectComponent* const found =
          mgr->GetObjectManager().GetComponentByIdEvenIfInLimbo(component.GetUniqueId());
      if (found != nullptr && found == &component) {
        return mgr.get();
      }
    }
  }
  return nullptr;
}

CFourCC GetFourCCForType(EStateManagerType type) {
  static const CFourCC skTypes[] = {CFourCC('H', 'U', 'D', 'D'), CFourCC('G', 'A', 'M', 'E'), CFourCC('P', 'A', 'U', 'Z'),
                                    CFourCC('F', 'E', 'N', 'D'), CFourCC('F', 'L', 'O', 'W'), CFourCC('T', 'R', 'N', '0'),
                                    CFourCC('T', 'R', 'N', '1')};
  return skTypes[type];
}

bool ShouldCreateTouchManagerForType(EStateManagerType type) { return type == kSMT_Game; }

bool ShouldExpectPhysicsObjectsForType(EStateManagerType type) { return type == kSMT_Game; }

bool ShouldCreateUIDisplayManagerForType(EStateManagerType type) {
  return type != kSMT_Game && type != kSMT_Unknown4;
}

} // namespace NStateManager
