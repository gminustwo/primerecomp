#include "MetroidPrime/Typedefs/CreatureCondition/CCreatureConditionOnPost.hpp"

#include "MetroidPrime/CUseConditionTarget.hpp"
#include "MetroidPrime/Components/CAIPostOwnerGOC.hpp"
#include "MetroidPrime/Components/IAIPostGOC.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/IConditionEvaluator.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAIPostCommonData.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/NCreatureCondition.hpp"

CCreatureConditionOnPost::CCreatureConditionOnPost(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreatureCondition(properties) {}

CCreatureConditionOnPost::~CCreatureConditionOnPost() {}

TYPEDEF_CLASS_SOURCE(CreatureConditionOnPost, 0x30978088)
TYPEDEF_CLASS_BUILDS(CreatureConditionOnPost, CreatureCondition)

void CCreatureConditionOnPost::Initialize(CStateManager& mgr, CEntityGOC& entity) {}

bool CCreatureConditionOnPost::Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                      const CUseConditionTarget* target) const {
  const CEntityGOC* entity =
      NCreatureCondition::GetParticipant(GetData().mCreatureCondition_Participant, evaluator, target);
  if (!entity) {
    return false;
  }
  const CAIPostOwnerGOC* owner = FindComponent< CAIPostOwnerGOC >(mgr, *entity, 0x71a1c997);
  if (!owner) {
    return false;
  }
  const IAIPostGOC* post = owner->GetOwnedAIPost(mgr);
  if (!post) {
    return false;
  }
  const CVector3f offset = post->EntityGOC()->Placement().mTranslation - entity->Placement().mTranslation;
  if (offset.MagSquared() > GetData().mMaxDistance * GetData().mMaxDistance) {
    return false;
  }
  if (GetData().mPostTypes.empty()) {
    return true;
  }
  for (const CDataEnumValue& type : GetData().mPostTypes) {
    for (const CDataEnumValue& postType : post->GetCommonData().mTypes) {
      if (type == postType) {
        return true;
      }
    }
  }
  return false;
}
