#include "MetroidPrime/Typedefs/CombatStateCondition/CCombatStateCondition_EnemyCountAndProximity.hpp"

#include "MetroidPrime/CCombatStateManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"

CCombatStateCondition_EnemyCountAndProximity::CCombatStateCondition_EnemyCountAndProximity(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICombatStateCondition(properties) {}

CCombatStateCondition_EnemyCountAndProximity::~CCombatStateCondition_EnemyCountAndProximity() {}

TYPEDEF_CLASS_SOURCE(CombatStateCondition_EnemyCountAndProximity, 0x2eedf359)
TYPEDEF_CLASS_BUILDS(CombatStateCondition_EnemyCountAndProximity, CombatStateCondition)

bool CCombatStateCondition_EnemyCountAndProximity::Passes(const CStateManager& mgr) const {
  const CStateManagerGameData& game = *mgr.GameData();
  const CCombatStateManager& combat = *game.GetCombatStateManager();
  int count = 0;
  if (combat.IsInCombat()) {
    if (!GetData().mCheckProximity) {
      count = combat.GetEnemies().size();
    } else if (const CEntityGOC* player = game.GetPlayer()) {
      const float most = GetData().mProximity * GetData().mProximity;
      const CVector3f position = player->Placement().mTranslation;
      for (const TUniqueId& id : combat.GetEnemies()) {
        const CGameObjectComponent* component = mgr.GetObjectManager().GetComponentById(id);
        const CEntityGOC* enemy = component ? component->EntityGOC() : nullptr;
        if (!enemy) {
          continue;
        }
        const float x = position.GetX() - enemy->Placement().mTranslation.GetX();
        const float z = position.GetZ() - enemy->Placement().mTranslation.GetZ();
        if (x * x + z * z <= most) {
          ++count;
        }
        if (count > GetData().mMinMaxInteger.mMax) {
          return false;
        }
      }
    }
  }
  return count >= GetData().mMinMaxInteger.mMin && count <= GetData().mMinMaxInteger.mMax;
}

const SLdrCombatStateConditionCommonData& CCombatStateCondition_EnemyCountAndProximity::GetCommonData() const {
  return GetData().mCombatStateConditionCommonData;
}
