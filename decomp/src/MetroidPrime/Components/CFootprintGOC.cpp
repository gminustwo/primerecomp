#include "MetroidPrime/Components/CFootprintGOC.hpp"

#include "Kyoto/Graphics/SDecalDesc.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEulerAngles.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFootprint.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFootprintData.hpp"

COMPONENT_CASTS_SOURCE(CFootprintGOC, 0x74bd547a)

CFootprintGOC::~CFootprintGOC() {}

COMPONENT_TYPE_SOURCE(CFootprintGOC, 0x74bd547a)

COMPONENT_INTERFACE_SOURCE(CFootprintGOC, 0x74bd547a)

void CFootprintGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  }
}

void CFootprintGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CFootprintGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CFootprintGOC::CFootprintGOC(SGOComponentInfo& info)
: CGameObjectComponent(info), mRotation(CTransform4f::skIdentity) {}

void CFootprintGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  const CVector3f& degrees = Properties< SLdrFootprint >().x30_;
  mRotation = CEulerAngles::ToTransform4f(
      CEulerAngles::FromXYZ(CRelAngle::FromDegrees(degrees.GetX()), CRelAngle::FromDegrees(degrees.GetY()),
                            CRelAngle::FromDegrees(degrees.GetZ()), CEulerAngles::kRO_PitchYawRoll),
      CVector3f::skZeroVector);
}

const SLdrFootprintData* CFootprintGOC::GetFootprintData(NCollisionMaterial::EMaterialType material) {
  const rstl::vector< SLdrFootprintData, SScriptAllocator >& marks = Properties< SLdrFootprint >().x8_;
  for (int i = 0; i < marks.size(); ++i) {
    if (int(marks[i].mMaterialTypeEnum) == int(material)) {
      return &marks[i];
    }
  }
  return nullptr;
}

void CFootprintGOC::RequestFootprint(CStateManager& mgr, const CTransform4f& xf, NFootprint::EFoot foot,
                                     NCollisionMaterial::EMaterialType material) {
  const SLdrFootprintData* const mark = GetFootprintData(material);
  if (mark == nullptr) {
    return;
  }
  const SLdrFootprintRenderData& render = mark->mFootprintRenderData;
  const CObjectId& texture = foot == NFootprint::kF_Right ? render.x10_ : render.x0_;
  const CObjectId& secondTexture = foot == NFootprint::kF_Right ? render.x30_ : render.x20_;
  if (texture == CObjectId::Invalid() || secondTexture == CObjectId::Invalid()) {
    return;
  }
  if (mgr.SceneManager()->DecalManager() == nullptr) {
    return;
  }
  const CObjectId& areaId = EntityGOC()->GetAreaAssetId();
  const CTransform4f markXf = xf * mRotation;
  CGameArea* const area = mgr.AreaManager()->CurrentArea().get();
  if (area == nullptr) {
    return;
  }
  const SDecalDesc decal(markXf, EntityGOC()->Placement().mScale * 0.5f, gpResourceStore->GetStoreId(), areaId, texture,
                         secondTexture, AsReal(render.x50_), render.x54_, render.x55_, IsReallyActive());
  area->DecalManager().AddDecal(mgr, decal, render.x40_, mark->mFootprintFadeOutData.x0_,
                                mark->mFootprintFadeOutData.x4_);
}

COMPONENT_CONSTRUCT(CFootprintGOC)
COMPONENT_SIZE(CFootprintGOC)
