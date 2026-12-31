#include "MetroidPrime/Components/CProjectedShadowBlobGOC.hpp"

#include "Collision/CCollidableAABox.hpp"
#include "Collision/CIncludeCollisionFilter.hpp"
#include "Collision/CIndexedTriangle.hpp"
#include "Collision/COBBox.hpp"
#include "Kyoto/CResourceStore.hpp"
#include "Kyoto/Graphics/CShadowDecalSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Math/NCollisionRayCast.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "MetroidPrime/CGameTerrainManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrProjectedShadowBlob.hpp"
#include "rstl/vector.hpp"

#include <float.h>

COMPONENT_CASTS_SOURCE(CProjectedShadowBlobGOC, 0x414d77ff)

CProjectedShadowBlobGOC::CProjectedShadowBlobGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mUpdateRenderStateSlot(*this, &CProjectedShadowBlobGOC::UpdateRenderState)
, mThinkSlot(*this, &CProjectedShadowBlobGOC::Think) {}

COMPONENT_TYPE_SOURCE(CProjectedShadowBlobGOC, 0x414d77ff)

COMPONENT_INTERFACE_SOURCE(CProjectedShadowBlobGOC, 0x414d77ff)

void CProjectedShadowBlobGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CProjectedShadowBlobGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->RenderState().Connect(mUpdateRenderStateSlot);
  mUpdateRenderStateSlot.SetActive(IsReallyActive());
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

void CProjectedShadowBlobGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mSceneNode.reset();
  mUpdateRenderStateSlot.Disconnect();
  mThinkSlot.Disconnect();
}

CProjectedShadowBlobGOC::~CProjectedShadowBlobGOC() {}

void CProjectedShadowBlobGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) { RebuildSceneNode(mgr); }

void CProjectedShadowBlobGOC::RebuildSceneNode(CStateManager& mgr) {
  mSceneNode.reset();
  const CObjectId& texture = Properties< SLdrProjectedShadowBlob >().x8_;
  if (texture != CObjectId::Invalid()) {
    const CEntityGOC* const entity = EntityGOC();
    const rstl::ncrc_ptr< CSceneProxy >& scene =
        NGOCUtils::get_render_scene(mgr, *this, NRenderGOC::ERenderTargetScene(0));
    const rstl::optional_object< CObjectTag > tag(NTextureFormat::build_texture_tag(texture, entity->GetAreaAssetId()));
    const CShadowDecalSceneNodeCreateData data(CContextSceneNodeCreateData(""), tag, gpResourceStore->GetStoreId(), 0);
    mSceneNode.reset(CShadowDecalSceneNodeProxy::Build(scene, IsReallyActive(), 0, data));
  }
}

void CProjectedShadowBlobGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (mSceneNode.get() != nullptr) {
    mSceneNode->SetActive(IsReallyActive());
  }
  UpdateHandleActivation();
}

void CProjectedShadowBlobGOC::UpdateHandleActivation() {
  const bool active = IsReallyActive();
  mUpdateRenderStateSlot.SetActive(active);
  mThinkSlot.SetActive(active);
}

void CProjectedShadowBlobGOC::UpdateRenderState(const CStateManager& mgr) {}

void CProjectedShadowBlobGOC::Think(CStateManager& mgr, float dt) { UpdateShadowCollision(mgr); }

void CProjectedShadowBlobGOC::UpdateShadowCollision(const CStateManager& mgr) {
  CShadowDecalSceneNodeProxy* const node = mSceneNode.get();
  if (node == nullptr) {
    return;
  }
  const CEntityGOC* const entity = EntityGOC();
  const CVector3f position = entity->Placement().mTranslation;
  const SLdrProjectedShadowBlob& properties = Properties< SLdrProjectedShadowBlob >();
  const float halfWidth = properties.x18_ * 0.5f;
  const float halfLength = properties.x1c_ * 0.5f;
  const float below = properties.x20_;
  const float above = properties.x24_;
  const CVector3f start = position + CVector3f::skUpVector * above;
  const CVector3f end = position + CVector3f::skDownVector * below;
  const CFixedLengthRay ray(start, end);
  const CVector3f extent(halfWidth, 0.f, halfLength);
  const CAABox bounds(end - extent, start + extent);
  const TUniqueId id = GetUniqueId();
  const CIncludeCollisionFilter filter(CCollisionFilterList(0x8000));

  // The closest ground: an object's, or the terrain's.
  NPhysicsCollision::SRayResult result;
  float distance = FLT_MAX;
  if (NPhysicsCollision::RayIntersection(*mgr.PhysicsWorld(), ray, filter, result) != NCollisionRayCast::kRR_Miss) {
    distance = result.mDistance;
  }
  {
    rstl::vector< CVector3f > vertices;
    rstl::vector< CIndexedTriangle > triangles;
    rstl::vector< CCollisionMaterial > materials;
    if (mgr.TerrainManager()->GetCollisionTriangles(bounds, vertices, triangles, materials)) {
      const CCollidableAABox box(id, CCollisionMaterial::DefaultCollisionMaterial(), bounds);
      CVector3f normal = CVector3f::skZeroVector;
      float triangleDistance = 0.f;
      for (const CIndexedTriangle& triangle : triangles) {
        if (filter.Passes(box, materials[triangle.GetMaterialIndex()]) &&
            NCollisionRayCast::Triangle(ray, vertices[triangle.GetVertexA()], vertices[triangle.GetVertexB()],
                                        vertices[triangle.GetVertexC()], triangleDistance,
                                        normal) == NCollisionRayCast::kRR_Hit) {
          distance = triangleDistance > distance ? distance : triangleDistance;
        }
      }
    }
  }
  if (distance == FLT_MAX) {
    node->SetActive(false);
    return;
  }
  const CVector3f hit = ray.GetStart() + ray.GetDirection() * distance;
  const COBBox shadowBox(CTransform4f::LookAt(hit + CVector3f::skUpVector, position,
                                              entity->Placement().mTransform.GetColumn(2), 1.9073486e-06f),
                         CVector3f(halfWidth, halfLength, 10.f));
  const float opacity = 1.f - CMath::Clamp(0.f, (distance - above) * FastReciprocalF(below), 1.f);
  const NCustomRender::SShadowMapLodParams lodParams = {0, 0, 255};
  const SShadowDecalInfo info(kSDM_Unknown0, shadowBox, opacity, 0.f, -0.015f, lodParams, SShadowDecalInfo::TCasters(),
                              shadowBox.CalculateAABox(), shadowBox, 1.f, false, false, false);
  node->SetShadowInfo(info);
  node->SetShadowAlpha(1.f);
  node->SetActive(true);
}

COMPONENT_CONSTRUCT(CProjectedShadowBlobGOC)
COMPONENT_SIZE(CProjectedShadowBlobGOC)
