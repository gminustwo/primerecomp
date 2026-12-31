#include "MetroidPrime/Components/CSkinSwapGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSkinSwap.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/CRenderAnimatedModel.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/CRenderAnimatedModelSelectOptions.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/CRenderCharacterModel.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skModelLink = {0x3e9b1a89};

COMPONENT_CASTS_SOURCE(CSkinSwapGOC, 0x3abcff68)

CSkinSwapGOC::CSkinSwapGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

CSkinSwapGOC::~CSkinSwapGOC() {}

COMPONENT_TYPE_SOURCE(CSkinSwapGOC, 0x3abcff68)

COMPONENT_INTERFACE_SOURCE(CSkinSwapGOC, 0x3abcff68)

void CSkinSwapGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x299cff1:
    OnAction_UseSkin6(mgr, msg);
    break;
  case 0x19182914:
    OnAction_UseSkin4(mgr, msg);
    break;
  case 0x1baabbbc:
    OnAction_UseSkin1(mgr, msg);
    break;
  case 0x1fdec1ed:
    OnAction_UseSkin8(mgr, msg);
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x4524d787:
    OnAction_UseSkin3(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 0x76e30162:
    OnAction_UseSkin9(mgr, msg);
    break;
  case 0x93f2ebbd:
    OnAction_UseSkin5(mgr, msg);
    break;
  case 0xc008beb1:
    OnAction_UseSkin0(mgr, msg);
    break;
  case 0xe6362a29:
    OnAction_UseSkin2(mgr, msg);
    break;
  case 0xf044c91c:
    OnAction_UseSkin7(mgr, msg);
    break;
  }
}

void CSkinSwapGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CSkinSwapGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CSkinSwapGOC::OnAction_UseSkin0(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetSkinType(mgr, 0);
  }
}

void CSkinSwapGOC::OnAction_UseSkin1(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetSkinType(mgr, 1);
  }
}

void CSkinSwapGOC::OnAction_UseSkin2(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetSkinType(mgr, 2);
  }
}

void CSkinSwapGOC::OnAction_UseSkin3(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetSkinType(mgr, 3);
  }
}

void CSkinSwapGOC::OnAction_UseSkin4(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetSkinType(mgr, 4);
  }
}

void CSkinSwapGOC::OnAction_UseSkin5(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetSkinType(mgr, 5);
  }
}

void CSkinSwapGOC::OnAction_UseSkin6(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetSkinType(mgr, 6);
  }
}

void CSkinSwapGOC::OnAction_UseSkin7(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetSkinType(mgr, 7);
  }
}

void CSkinSwapGOC::OnAction_UseSkin8(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetSkinType(mgr, 8);
  }
}

void CSkinSwapGOC::OnAction_UseSkin9(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetSkinType(mgr, 9);
  }
}

void CSkinSwapGOC::SetSkinType(CStateManager& mgr, int skin) {
  const TSLdrVector< rstl::string >& names = Properties< SLdrSkinSwap >().x8_;
  if (skin < 0 || skin >= int(names.size())) {
    return;
  }
  const CRenderAnimatedModelSelectOptions options(names[skin]);
  rstl::vector< TUniqueId > ids;
  FindLinkedObjects(mgr.GetObjectManager(), skModelLink, ids);
  for (const TUniqueId& id : ids) {
    CGameObjectComponent* component = mgr.ObjectManager().ComponentById(id);
    if (component == nullptr || component->EntityGOC() == nullptr) {
      continue;
    }
    IRenderMethod* renderMethod = component->EntityGOC()->FirstRenderMethod(mgr);
    if (renderMethod == nullptr) {
      continue;
    }
    if (CRenderAnimatedModel* model = renderMethod->AsRenderAnimatedModel()) {
      model->SelectModel(options);
    } else if (CRenderCharacterModel* character = renderMethod->AsRenderCharacterModel()) {
      character->SelectModel(mgr, options.GetName());
    }
  }
}

COMPONENT_CONSTRUCT(CSkinSwapGOC)
COMPONENT_SIZE(CSkinSwapGOC)
