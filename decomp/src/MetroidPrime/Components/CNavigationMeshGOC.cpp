#include "MetroidPrime/Components/CNavigationMeshGOC.hpp"

#include "Kyoto/CResourceStore.hpp"
#include "Kyoto/TOptionalToken.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/SStateManagerSignals.hpp"
#include "MetroidPrime/ScriptLoader/SLdrNavigationMesh.hpp"

// Made here so that the checker, which skips the bodies of functions, knows what it returns.
template rstl::optional_object< TLockedToken< CPFArea > >
TOptionalToken< CPFArea >::GetObjLocked(IObjectStore& store, const CObjectId& id, const CObjectId& requester);

COMPONENT_CASTS_SOURCE(CNavigationMeshGOC, 0x49bd721e)

COMPONENT_TYPE_SOURCE(CNavigationMeshGOC, 0x49bd721e)

COMPONENT_INTERFACE_SOURCE(CNavigationMeshGOC, 0x49bd721e)

void CNavigationMeshGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  }
}

CNavigationMeshGOC::CNavigationMeshGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mTransformChangedSlot(*this, &CNavigationMeshGOC::TransformChanged) {}

CNavigationMeshGOC::~CNavigationMeshGOC() {}

inline CPFArea* CNavigationMeshGOC::GetArea() const {
  if (Properties< SLdrNavigationMesh >().x18_) {
    return mOwnArea.get();
  }
  return mArea.valid() ? TToken< CPFArea >(*mArea).GetT() : nullptr;
}

inline void CNavigationMeshGOC::ConnectBeginFrame(CStateManager& mgr) {
  mBeginFrameSlot = mgr.Signals().mBeginFrame.Connect(
      TFunctorR< void, CStateManager&, const float >(this, &CNavigationMeshGOC::UpdateNavigationMeshData));
}

void CNavigationMeshGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  if (const CPFArea* const area = GetArea()) {
    mgr.AreaManager()->RemovePathFindArea(mgr, area->GetIndex());
  }
  mOwnArea = rstl::ncrc_ptr< CPFArea >();
  mArea = rstl::optional_object< TLockedToken< CPFArea > >();
  if (!Properties< SLdrNavigationMesh >().x18_) {
    EntityGOC()->GetArea()->SetPathFindArea(mArea);
  }
  mBeginFrameSlot.reset();
  mTransformChangedSlot.Disconnect();
}

void CNavigationMeshGOC::TransformChanged(const CEntityGOC& entity) {
  if (CPFArea* const area = GetArea()) {
    area->SetTransform(entity.Placement().mTransform);
  }
}

void CNavigationMeshGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  mArea = TOptionalToken< CPFArea >::GetObjLocked(*gpResourceStore, Properties< SLdrNavigationMesh >().x8_,
                                                  EntityGOC()->GetAreaAssetId());
  if (!mArea.valid()) {
    return;
  }
  TToken< CPFArea > token(*mArea);
  CPFArea* area = token.GetT();
  if (Properties< SLdrNavigationMesh >().x18_) {
    mOwnArea = rstl::make_ncrc_ptr< CPFArea >(CPFArea(*area));
    area = mOwnArea.get();
  } else {
    EntityGOC()->GetArea()->SetPathFindArea(mArea);
  }
  mgr.AreaManager()->PathFindAreaManager().AddArea(*area);
  area->SetComponentId(GetUniqueId());
}

void CNavigationMeshGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  if (Properties< SLdrNavigationMesh >().x18_ && mOwnArea.get() != nullptr) {
    mOwnArea->SetTransform(EntityGOC()->Placement().mTransform);
  }
  ConnectBeginFrame(mgr);
  EntityGOC()->TransformSignal().Connect(mTransformChangedSlot);
}

void CNavigationMeshGOC::UpdateNavigationMeshData(CStateManager& mgr, float dt) {
  if (CPFArea* const area = GetArea()) {
    area->Update(mgr.GetFrameCount());
  }
}

void CNavigationMeshGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  CPFArea* const area = GetArea();
  if (active) {
    if (area != nullptr) {
      if (!Properties< SLdrNavigationMesh >().x18_) {
        EntityGOC()->GetArea()->SetPathFindArea(mArea);
      }
      mgr.AreaManager()->PathFindAreaManager().AddArea(*area);
      area->SetComponentId(GetUniqueId());
    }
    ConnectBeginFrame(mgr);
  } else {
    if (area != nullptr) {
      mgr.AreaManager()->RemovePathFindArea(mgr, area->GetIndex());
    }
    if (!Properties< SLdrNavigationMesh >().x18_) {
      rstl::optional_object< TLockedToken< CPFArea > > none;
      EntityGOC()->GetArea()->SetPathFindArea(none);
    }
    mBeginFrameSlot.reset();
  }
}

CPFArea* CNavigationMeshGOC::PFAreaInstance() {
  return GetArea();
}

const CPFArea* CNavigationMeshGOC::GetPFAreaInstance() const {
  return GetArea();
}

COMPONENT_CONSTRUCT(CNavigationMeshGOC)
COMPONENT_SIZE(CNavigationMeshGOC)
