#include "MetroidPrime/Components/CControlCommandDisablerGOC.hpp"

#include "Kyoto/CDataEnumObject.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrControlCommandDisabler.hpp"

COMPONENT_CASTS_SOURCE(CControlCommandDisablerGOC, 0x29b7e32a)

CControlCommandDisablerGOC::CControlCommandDisablerGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mDisabling(false) {}

COMPONENT_TYPE_SOURCE(CControlCommandDisablerGOC, 0x29b7e32a)

COMPONENT_INTERFACE_SOURCE(CControlCommandDisablerGOC, 0x29b7e32a)

void CControlCommandDisablerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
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
  case 0x4d46179c:
    OnAction_StartDisabling(mgr, msg);
    break;
  case 'XDEL': // or StopDisabling: they do the same
  case 0xf98cbff0: // or StopDisabling: they do the same
    OnAction_Delete(mgr, msg);
    break;
  }
}

inline CControlCommandDisablerGOC::EDisableType CControlCommandDisablerGOC::GetDisableType() const {
  return Properties< SLdrControlCommandDisabler >().x71_ ? kDT_AllButCommands : kDT_Commands;
}

CControlCommandDisablerGOC::~CControlCommandDisablerGOC() {}

void CControlCommandDisablerGOC::OnAction_StartDisabling(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && !mDisabling) {
    mDisabling = true;
    DisableCommands(mgr, GetDisableType());
  }
}

void CControlCommandDisablerGOC::OnAction_StopDisabling(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && mDisabling) {
    mDisabling = false;
    ReenableCommands(mgr, GetDisableType());
  }
}

void CControlCommandDisablerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  OnAction_StopDisabling(mgr, msg);
}

void CControlCommandDisablerGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  Initialize();
}

// The commands that the set names, or all that it doesn't.
void CControlCommandDisablerGOC::Initialize() {
  const CObjectId type = Properties< SLdrControlCommandDisabler >().x8_.GetType();
  const rstl::optional_object< TLockedToken< CDataEnumObject > > object =
      CDataEnumObject::GetFromStore(type, EntityGOC()->GetAreaAssetId());
  if (object.valid()) {
    (*object)->GetAllValues(mCommands);
    for (rstl::vector< CDataEnumValue >::iterator it = mCommands.begin(); it != mCommands.end();) {
      bool set = false;
      if (Properties< SLdrControlCommandDisabler >().x8_.TryLookupBitValue(*it, set) &&
          Properties< SLdrControlCommandDisabler >().x71_ == (set != Properties< SLdrControlCommandDisabler >().x70_)) {
        it = mCommands.erase(it);
      } else {
        ++it;
      }
    }
  }
}

void CControlCommandDisablerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    if (mDisabling) {
      DisableCommands(mgr, GetDisableType());
    }
  } else if (mDisabling) {
    ReenableCommands(mgr, GetDisableType());
  }
}

void CControlCommandDisablerGOC::DisableCommands(CStateManager& mgr, EDisableType type) {
  CCommandFrame& frame = mgr.CommandFrame();
  if (type == kDT_AllButCommands) {
    frame.DisableAllCommandsStartNextFrame();
    for (const CDataEnumValue& command : mCommands) {
      frame.DisableAllCommandsExcludesCommandStartNextFrame(command);
    }
  } else {
    for (const CDataEnumValue& command : mCommands) {
      frame.DisableCommandStartNextFrame(command);
    }
  }
}

void CControlCommandDisablerGOC::ReenableCommands(CStateManager& mgr, EDisableType type) {
  CCommandFrame& frame = mgr.CommandFrame();
  if (type == kDT_AllButCommands) {
    frame.DisableAllCommandsStopNextFrame();
    for (const CDataEnumValue& command : mCommands) {
      frame.DisableAllCommandsExcludesCommandStopNextFrame(command);
    }
  } else {
    for (const CDataEnumValue& command : mCommands) {
      frame.DisableCommandStopNextFrame(command);
    }
  }
}

COMPONENT_CONSTRUCT(CControlCommandDisablerGOC)
COMPONENT_SIZE(CControlCommandDisablerGOC)
