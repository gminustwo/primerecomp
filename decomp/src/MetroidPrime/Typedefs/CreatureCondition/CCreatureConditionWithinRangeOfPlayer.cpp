#include "MetroidPrime/Typedefs/CreatureCondition/CCreatureConditionWithinRangeOfPlayer.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/CUseConditionTarget.hpp"
#include "MetroidPrime/IConditionEvaluator.hpp"
#include "MetroidPrime/NActorTargeting.hpp"
#include "MetroidPrime/NPlayerUtils.hpp"

CCreatureConditionWithinRangeOfPlayer::CCreatureConditionWithinRangeOfPlayer(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreatureCondition(properties) {}

CCreatureConditionWithinRangeOfPlayer::~CCreatureConditionWithinRangeOfPlayer() {}

TYPEDEF_CLASS_SOURCE(CreatureConditionWithinRangeOfPlayer, 0x9f17d292)
TYPEDEF_CLASS_BUILDS(CreatureConditionWithinRangeOfPlayer, CreatureCondition)

void CCreatureConditionWithinRangeOfPlayer::Initialize(CStateManager& mgr, CEntityGOC& entity) {}

bool CCreatureConditionWithinRangeOfPlayer::Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                                   const CUseConditionTarget* target) const {
  if (!target) {
    return false;
  }
  const CEntityGOC* player = mgr.GameData()->GetPlayer();
  if (!player) {
    return false;
  }
  const CVector3f position = GetData().mPredictPlayer
                                 ? NPlayerUtils::PredictPlayerPosition(mgr, *player, GetData().mPredictionTime)
                                 : player->Placement().mTranslation;
  const CVector3f offset = target->GetTransform().GetTranslation() - position;
  const float distanceSquared =
      GetData().mIgnoreHeight ? offset.GetX() * offset.GetX() + offset.GetZ() * offset.GetZ() : offset.MagSquared();
  const float targetRadius = NActorTargeting::GetEntityRadius(mgr, *target->GetEntityGOC());
  const float maxRange = targetRadius + GetData().mMaxRange;
  if (distanceSquared > maxRange * maxRange) {
    return false;
  }
  if (GetData().mMinRange > 0.f) {
    const float minRange = targetRadius + GetData().mMinRange;
    if (distanceSquared < minRange * minRange) {
      return false;
    }
  }
  return true;
}
