#include "MetroidPrime/NEntityUtilsMP1.hpp"

#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/TCastTo.hpp"

static inline const CEntityMP1* GetTarget(const CStateManager& mgr, const SConnection& connection) {
  return GameLogicMP1(mgr).GetObjectById(mgr.GetObjectManager().GetUniqueIdForConnection(connection.GetTarget()));
}

NScriptMsg::EScriptAction NEntityUtilsMP1::TranslateScriptMessageToAction(const CStateManager& mgr,
                                                                          const SConnection& connection,
                                                                          EScriptObjectMessage msg, bool b) {
  if (const CEntityMP1* const entity = GetTarget(mgr, connection)) {
    return entity->__TranslateScriptMessageToAction_SELF(msg, b);
  }
  return NScriptMsg::skNoAction;
}

EScriptObjectMessage NEntityUtilsMP1::TranslateScriptActionToMessage(const CStateManager& mgr,
                                                                     const SConnection& connection,
                                                                     const NScriptMsg::EScriptAction& action, bool b) {
  if (const CEntityMP1* const entity = GetTarget(mgr, connection)) {
    return entity->__TranslateScriptActionToMessage_SELF(action, b);
  }
  return kSM_None;
}

const CChar* NEntityUtilsMP1::TranslateEntityToCharacter(const CStateManager& mgr, const CEntityGOC& entity) {
  if (const CEntityMP1* const object = GameLogicMP1(mgr).GetObjectByEntityGOC(entity)) {
    if (const CActorMP1* const actor = TCastToConstPtr< CActorMP1 >(object)) {
      const CModelDataMP1* const model = actor->GetModelData();
      return model != nullptr ? model->GetAnimationData()->GetChar() : nullptr;
    }
  }
  return nullptr;
}
