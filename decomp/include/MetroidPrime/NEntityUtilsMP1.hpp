#pragma once

#include "MetroidPrime/ScriptTypes.hpp"

class CChar;
class CEntityGOC;
class CStateManager;

namespace NEntityUtilsMP1 {

const CChar* TranslateEntityToCharacter(const CStateManager& mgr, const CEntityGOC& entity);

// What the connection's target makes of the message or action.
NScriptMsg::EScriptAction TranslateScriptMessageToAction(const CStateManager& mgr,
                                                         const SConnection& connection,
                                                         EScriptObjectMessage msg, bool b);
EScriptObjectMessage TranslateScriptActionToMessage(const CStateManager& mgr,
                                                    const SConnection& connection,
                                                    const NScriptMsg::EScriptAction& action,
                                                    bool b);

} // namespace NEntityUtilsMP1
