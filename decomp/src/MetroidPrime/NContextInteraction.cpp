#include "MetroidPrime/NContextInteraction.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CCreatureContextInteractionGOC.hpp"
#include "MetroidPrime/GameObjectSmallLists.hpp"
#include "MetroidPrime/NActorTargeting.hpp"

void NContextInteraction::FindAllValidContextInteractions(CStateManager& mgr, const CEntityGOC& entity,
                                                          rstl::vector< SInteractionInfo >& found) {
  found.clear();
  const TAreaId area = NActorTargeting::GetCurrentAreaIdForEntity(mgr, entity);
  int priority = -1;
  for (const rstl::ncrc_ptr< IGameObjectSmallList >& list :
       mgr.ObjectManager().GameObjectSmallList(NGameObjectList::kSL_CreatureContextInteractions)) {
    if (list.get() == nullptr) {
      continue;
    }
    const CCreatureContextInteractionGOC* next;
    for (const CCreatureContextInteractionGOC* it =
             static_cast< const TCreatureContextInteractionList* >(list.get())->GetObjects().first();
         it != nullptr; it = next) {
      next = it->mLinkCreatureContextInteraction.mNext;
      const TAreaId other = it->EntityGOC()->GetAreaId();
      if (it->IsReallyActive() && it->EntityGOC()->GetUniqueId() != entity.GetUniqueId() && !it->IsUsedUp() &&
          mgr.AreaManager()->IsAreaConnectionOpen(mgr, area, other)) {
        priority = it->FindAllValidContextInteractions(mgr, entity, priority, found);
      }
    }
  }
}
