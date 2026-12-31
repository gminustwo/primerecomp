#include "MetroidPrime/ScriptObjects/CScriptMidiMP1.hpp"

CScriptMidiMP1::CScriptMidiMP1(const CEntityInfoMP1& info, CObjectId song, float fadeIn,
                               float fadeOut, int volume)
: CEntityMP1(info), mFadeInTime(fadeIn), mFadeOutTime(fadeOut), mVolume(volume) {}

CScriptMidiMP1::~CScriptMidiMP1() {}

void CScriptMidiMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender,
                                     CStateManager& mgr) {
  CEntityMP1::AcceptScriptMsg(msg, sender, mgr);
}

void CScriptMidiMP1::Play(CStateManager& mgr, float fadeTime) {}

void CScriptMidiMP1::Stop(CStateManager& mgr, float fadeTime) {}

void CScriptMidiMP1::StopInternal(float fadeTime) {}
