#include "MetroidPrime/Components/CRenderGroupGOC.hpp"

#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Graphics/CRenderSceneNodeProxy.hpp"
#include "Kyoto/Particles/CParticleExternalData.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CEffectGOC.hpp"
#include "MetroidPrime/Components/CRenderWorldGOC.hpp"
#include "MetroidPrime/IRenderMethodNodeVisitor.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRenderGroup.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/IRenderMethod.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/IRenderMethodVisitor.hpp"
#include "rstl/vector.hpp"

static const NScriptMsg::EScriptLink skSL_Item = {0x8c569d5c}; // the name is a guess

// Which list to draw things with. The names are guesses.
enum { kRL_Default = 0, kRL_Group = 5 };

COMPONENT_CASTS_SOURCE(CRenderGroupGOC, 0xa72a9926)

CRenderGroupGOC::CRenderGroupGOC(SGOComponentInfo& info)
: CGameObjectComponent(info) {}

CRenderGroupGOC::~CRenderGroupGOC() {}

COMPONENT_TYPE_SOURCE(CRenderGroupGOC, 0xa72a9926)

COMPONENT_INTERFACE_SOURCE(CRenderGroupGOC, 0xa72a9926)

void CRenderGroupGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x1c94e2d3:
    OnAction_StopGroup(mgr, msg);
    break;
  case 0x29096a43:
    OnAction_StartGroup(mgr, msg);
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
  }
}

void CRenderGroupGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CRenderGroupGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CRenderGroupGOC::OnAction_StartGroup(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    EnableRenderGroup(mgr, true);
  }
}

void CRenderGroupGOC::OnAction_StopGroup(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    EnableRenderGroup(mgr, false);
  }
}

void CRenderGroupGOC::EnableRenderGroup(CStateManager& mgr, bool enable) {
  if (Properties< SLdrRenderGroup >().mRenderGroupType == 0) {
    mgr.SceneManager()->SetCoverActive(enable);
    MoveItemsToList(mgr, enable ? kRL_Group : kRL_Default);
  }
}

namespace {
// The names are guesses.
class CSetRenderListNodeVisitor final : public IRenderMethodNodeVisitorNc {
public:
  inline explicit CSetRenderListNodeVisitor(ushort list) : mList(list) {}
  void Visit(CStateManager& mgr, CRenderSceneNodeProxy& node) override { node.Set92(mList); }

private:
  ushort mList;
};

class CSetRenderListVisitor final : public IRenderMethodVisitorNc {
public:
  inline explicit CSetRenderListVisitor(ushort list) : mList(list) {}
  void Visit(CStateManager& mgr, IRenderMethod& method) override {
    CSetRenderListNodeVisitor visitor(mList);
    method.VisitRenderNodesNc(mgr, visitor);
    if (CChar* const character = method.Character()) {
      if (CParticleExternalData* const data = character->ParticleExternalData()) {
        data->SetRenderListId(mList);
      }
    }
  }

private:
  ushort mList;
};
} // namespace

void CRenderGroupGOC::MoveItemsToList(CStateManager& mgr, ushort list) {
  CStateManagerObject& objects = mgr.ObjectManager();
  rstl::vector< TUniqueId > linked;
  rstl::vector< TUniqueId > effects;
  rstl::vector< TUniqueId > renderWorlds;
  FindLinkedObjects(objects, skSL_Item, linked);
  FindLinkedComponents(objects, skSL_Item, EComponentInterfaceType(0x56adbab3), effects);
  FindLinkedComponents(objects, skSL_Item, EComponentInterfaceType(0x41956904), renderWorlds);
  CSetRenderListVisitor visitor(list);
  for (const TUniqueId& id : linked) {
    CGameObjectComponent* const component = objects.ComponentById(id);
    if (component != nullptr && component->EntityGOC() != nullptr) {
      component->EntityGOC()->VisitRenderMethodsNc(mgr, visitor);
    }
  }
  for (const TUniqueId& id : effects) {
    if (CEffectGOC* const effect = CEffectGOC::CastToPtr(objects.ComponentById(id))) {
      effect->SetRenderListId(list);
    }
  }
  for (const TUniqueId& id : renderWorlds) {
    if (CRenderWorldGOC* const world = CRenderWorldGOC::CastToPtr(objects.ComponentById(id))) {
      world->SetRenderListId(list);
    }
  }
}

COMPONENT_CONSTRUCT(CRenderGroupGOC)
COMPONENT_SIZE(CRenderGroupGOC)
