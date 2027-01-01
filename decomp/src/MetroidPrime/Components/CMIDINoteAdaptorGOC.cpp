#include "MetroidPrime/Components/CMIDINoteAdaptorGOC.hpp"

#include "Kyoto/Audio/CAudioMIDI.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAudioSamplerProxyGOC.hpp"
#include "MetroidPrime/Components/CToneDataGOC.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMIDINoteActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMIDINoteAdaptor.hpp"
#include "rstl/vector.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skSL_ToneData = {0x07c37bcf};
static const NScriptMsg::EScriptEvent skSE_NoteOn = {0xdacde4bc};
static const NScriptMsg::EScriptEvent skSE_NoteOff = {0xf6d695ac};
static const EGOComponentType skToneDataType = EGOComponentType(0x067598be);
static const EGOComponentType skAudioSamplerProxyType = EGOComponentType(0xfc397b56);
// One for each of five octaves' notes.
static const NScriptMsg::EScriptEvent skNoteEvents[60] = {
    {0x83abafdc}, {0x48d3d4ce}, {0x452cdcf7}, {0x07944f00}, {0xfc3a7afc}, {0xf1567517}, {0x7bf3e87b}, {0x2f632440},
    {0x34445f98}, {0xe1a98f8a}, {0xf20687de}, {0x85bcaf24}, {0x36b18ad2}, {0x68207ed1}, {0xa9a665b9}, {0x08a9e17d},
    {0xcb347610}, {0xb77812a7}, {0x1eb0b8b5}, {0xacdaa419}, {0xa9286ccf}, {0xa6535332}, {0x464c7274}, {0x392454a3},
    {0x510668b1}, {0xf5ec64b8}, {0x655c6567}, {0x09a1b439}, {0x53c143c4}, {0x11aa05b6}, {0xd52120c2}, {0x7c084610},
    {0x928f23e4}, {0x2a003c65}, {0x19858c1e}, {0x57592f8c}, {0xe85b1d05}, {0xd358c8fe}, {0x5edb0023}, {0x2fe8697b},
    {0x12c406ca}, {0xb3e4a6f1}, {0x43db7992}, {0xb9a08774}, {0xc4b21cf3}, {0xdcc0053e}, {0xb2ccc3cf}, {0xcd13d88e},
    {0x9479577c}, {0x0c390edf}, {0x6e135683}, {0xb338266d}, {0xc01d03cb}, {0x809e3913}, {0xa37b4b78}, {0x73ba03a4},
    {0x570707da}, {0x7dd772f4}, {0x75a91127}, {0xe2442ddd}};

static inline TUniqueId FindToneData(const CGameObjectComponent& component, const CStateManager& mgr) {
  const EComponentInterfaceType interfaces[2] = {EComponentInterfaceType(0x067598be),
                                                 EComponentInterfaceType(0xfc397b56)};
  const rstl::vector< EComponentInterfaceType > types(interfaces, interfaces + 2, rstl::rmemory_allocator());
  return component.FindLinkedComponentPrioritized_if(mgr.GetObjectManager(), skSL_ToneData, types,
                                                     NGOCUtils::CIsActiveGOCPredicate());
}

COMPONENT_CASTS_SOURCE(CMIDINoteAdaptorGOC, 0x84bb17fa)

CMIDINoteAdaptorGOC::~CMIDINoteAdaptorGOC() {}

COMPONENT_TYPE_SOURCE(CMIDINoteAdaptorGOC, 0x84bb17fa)

COMPONENT_INTERFACE_SOURCE(CMIDINoteAdaptorGOC, 0x84bb17fa)

void CMIDINoteAdaptorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x39a702d0:
    OnAction_NoteOff(mgr, msg, PayloadOf< SLdrMIDINoteActionPayload >(msg));
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 0x8c581850:
    OnAction_NoteOn(mgr, msg, PayloadOf< SLdrMIDINoteActionPayload >(msg));
    break;
  }
}

void CMIDINoteAdaptorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CMIDINoteAdaptorGOC::OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg) {}

void CMIDINoteAdaptorGOC::OnAction_Beat(CStateManager& mgr, const CScriptMsg& msg,
                                        const SLdrIntActionPayload& payload) {}

void CMIDINoteAdaptorGOC::OnAction_Measure(CStateManager& mgr, const CScriptMsg& msg,
                                           const SLdrIntActionPayload& payload) {}

void CMIDINoteAdaptorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CMIDINoteAdaptorGOC::OnAction_Pause(CStateManager& mgr, const CScriptMsg& msg) {}

void CMIDINoteAdaptorGOC::OnAction_Start(CStateManager& mgr, const CScriptMsg& msg) {}

CMIDINoteAdaptorGOC::CMIDINoteAdaptorGOC(SGOComponentInfo& info)
: CGameObjectComponent(info) {}

void CMIDINoteAdaptorGOC::OnAction_NoteOn(CStateManager& mgr, const CScriptMsg& msg,
                                          const SLdrMIDINoteActionPayload& payload) {
  const int index = int(payload.x10_) - Properties< SLdrMIDINoteAdaptor >().x8_;
  const TUniqueId id = FindToneData(*this, mgr);
  if (id != kInvalidUniqueId) {
    if (CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(id)) {
      if (component->GetComponentType() == skToneDataType) {
        CToneDataGOC* const tones = static_cast< CToneDataGOC* >(component);
        const ulong count = tones->GetToneCount();
        if (count != 0) {
          int tone = index;
          while (tone < 0) {
            tone += 12;
          }
          while (ulong(long(tone)) >= count) {
            tone -= 12;
          }
          if (mHandle.IsValid()) {
            mHandle.Stop();
            mHandle.SetNull();
          }
          mHandle = tones->PlayHoldAtIndex(ulong(rstl::max_val(tone, 0)), EntityGOC()->Placement().mTranslation);
        }
      } else if (component->GetComponentType() == skAudioSamplerProxyType) {
        CAudioMIDI::SNote note;
        note.mKey = uchar(payload.x10_ - Properties< SLdrMIDINoteAdaptor >().x8_);
        note.mVelocity = uchar(payload.x14_);
        note.mChannel = uchar(payload.x8_);
        note.mTrack = uchar(payload.xc_);
        static_cast< CAudioSamplerProxyGOC* >(component)->PlayNote(note);
      }
    }
  }
  QueueScriptMsgs(skSE_NoteOn, mgr);
  if (uint(index) < 60) {
    QueueScriptMsgs(skNoteEvents[index], mgr);
  }
}

void CMIDINoteAdaptorGOC::OnAction_NoteOff(CStateManager& mgr, const CScriptMsg& msg,
                                           const SLdrMIDINoteActionPayload& payload) {
  QueueScriptMsgs(skSE_NoteOff, mgr);
  if (mHandle.IsValid()) {
    mHandle.Stop();
    mHandle.SetNull();
  }
}

TUniqueId CMIDINoteAdaptorGOC::GetToneDataObject(const CStateManager& mgr) {
  return FindToneData(*this, mgr);
}

COMPONENT_CONSTRUCT(CMIDINoteAdaptorGOC)
COMPONENT_SIZE(CMIDINoteAdaptorGOC)
