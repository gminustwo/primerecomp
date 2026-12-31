#include "MetroidPrime/Components/CProjectedSimpleShadowReceiverGOC.hpp"

#include "Collision/CCollisionMaterial.hpp"
#include "Kyoto/CResourceStore.hpp"
#include "Kyoto/Graphics/CProjectedSimpleShadowReceiverSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CSimpleShadowSceneNodeProxy.hpp"
#include "Kyoto/Graphics/NRenderSceneNodeProxyUtil.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/Components/CSimpleShadowGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/IPhysicsGOC.hpp"
#include "MetroidPrime/Components/SceneNodeHelpers.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/NGameMaterialDataOverride.hpp"
#include "MetroidPrime/ScriptLoader/SLdrProjectedSimpleShadowReceiver.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/reserve_more.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skSL_ShadowCasters = {0x6fe4ce3};
static const EComponentInterfaceType skPhysicsInterface = EComponentInterfaceType(0xfbbdacd);

static inline bool Contains(const rstl::vector< TUniqueId >& ids, TUniqueId id) {
  return rstl::find(ids.begin(), ids.end(), id) != ids.end();
}

COMPONENT_CASTS_SOURCE(CProjectedSimpleShadowReceiverGOC, 0x1243c3e3)

COMPONENT_TYPE_SOURCE(CProjectedSimpleShadowReceiverGOC, 0x1243c3e3)

COMPONENT_INTERFACE_SOURCE(CProjectedSimpleShadowReceiverGOC, 0x1243c3e3)

void CProjectedSimpleShadowReceiverGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0xd2e8c22b:
    OnAction_AddSimpleShadowCaster(mgr, msg);
    break;
  case 0xfdd15a0e:
    OnAction_RemoveSimpleShadowCaster(mgr, msg);
    break;
  }
}

void CProjectedSimpleShadowReceiverGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->RenderState().Connect(mUpdateRenderStateSlot);
  mUpdateRenderStateSlot.SetActive(IsReallyActive());
}

CProjectedSimpleShadowReceiverGOC::CProjectedSimpleShadowReceiverGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mUpdateRenderStateSlot(*this, &CProjectedSimpleShadowReceiverGOC::UpdateRenderState)
, mBounds(CAABox::skInvertedBox) {}

CProjectedSimpleShadowReceiverGOC::~CProjectedSimpleShadowReceiverGOC() {}

void CProjectedSimpleShadowReceiverGOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  OnCreate(mgr);
}

void CProjectedSimpleShadowReceiverGOC::OnCreate(CStateManager& mgr) {
  IObjectStore& store = *gpResourceStore;
  if (Properties< SLdrProjectedSimpleShadowReceiver >().x8_ != CObjectId::Invalid()) {
    const CEntityGOC* const entity = EntityGOC();
    const CAABox bounds = NRenderSceneNodeProxyUtil::get_local_model_render_bounds(
        store, Properties< SLdrProjectedSimpleShadowReceiver >().x8_, entity->GetAreaAssetId());
    mBounds = bounds.MakeScaledAABoxAroundOrigin(entity->Placement().mScale);
  }
}

void CProjectedSimpleShadowReceiverGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  OnLoad(mgr);
}

void CProjectedSimpleShadowReceiverGOC::OnLoad(CStateManager& mgr) {
  FindLinkedObjects(mgr.GetObjectManager(), skSL_ShadowCasters, mLinkedCasters);
  const CEntityGOC* const entity = EntityGOC();
  if (Properties< SLdrProjectedSimpleShadowReceiver >().x8_ != CObjectId::Invalid()) {
    const bool active = IsReallyActive();
    const CTransform4f xf = ScaledTransformOf(*entity);
    SRenderDepthBiasOverrideData depthBias;
    NGameDepthBiasOverrideData::make_depth_bias_override_data(
        *this, &depthBias, Properties< SLdrProjectedSimpleShadowReceiver >().mDepthBiasOverride);
    const CProjectedSimpleShadowReceiverSceneNodeCreateData data(CRenderSceneNodeCreateData(""), *gpResourceStore,
                                                                 Properties< SLdrProjectedSimpleShadowReceiver >().x8_,
                                                                 entity->GetAreaAssetId(), depthBias);
    mSceneNode.reset(CProjectedSimpleShadowReceiverSceneNodeProxy::Build(NGOCUtils::get_render_scene(mgr, *this, NRenderGOC::ERenderTargetScene(0)),
                                                                         data, xf, active));
  }
  if (Properties< SLdrProjectedSimpleShadowReceiver >().x1c_) {
    CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(
        entity->GetFirstComponentByInterfaceType(mgr.GetObjectManager(), skPhysicsInterface));
    if (component != nullptr && component->GetInterfaceType() == skPhysicsInterface) {
      if (CPhysicsObject* const object = static_cast< IPhysicsGOC* >(component)->PhysicsObject(mgr)) {
        // Nothing is changed in between.
        const CCollisionMaterial material = object->State().GetCollisionMaterial();
        object->State().SetCollisionMaterial(material);
      }
    }
  }
}

void CProjectedSimpleShadowReceiverGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  EntityGOC()->GetArea()->RenderState().Connect(mUpdateRenderStateSlot);
  mUpdateRenderStateSlot.SetActive(IsReallyActive());
  if (mSceneNode.get() != nullptr) {
    mSceneNode->SetActive(active);
  }
}

void CProjectedSimpleShadowReceiverGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mUpdateRenderStateSlot.Disconnect();
  if (mSceneNode.get() != nullptr) {
    mSceneNode->SetActive(false);
    mSceneNode.reset();
  }
}

void CProjectedSimpleShadowReceiverGOC::OnAction_AddSimpleShadowCaster(CStateManager& mgr, const CScriptMsg& msg) {
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(msg.GetOriginator().mId);
  if (component == nullptr) {
    return;
  }
  const CEntityGOC* const entity = component->GetEntityGOC();
  if (!Contains(mAddedCasters, entity->GetUniqueId()) && !Contains(mLinkedCasters, entity->GetUniqueId())) {
    rstl::reserve_more(mAddedCasters, 1);
    mAddedCasters.push_back(entity->GetUniqueId());
  }
}

void CProjectedSimpleShadowReceiverGOC::OnAction_RemoveSimpleShadowCaster(CStateManager& mgr, const CScriptMsg& msg) {
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(msg.GetOriginator().mId);
  if (component == nullptr) {
    return;
  }
  const rstl::vector< TUniqueId >::iterator at =
      rstl::find(mAddedCasters.begin(), mAddedCasters.end(), component->GetEntityGOC()->GetUniqueId());
  if (at != mAddedCasters.end()) {
    rstl::erase_unordered(mAddedCasters, at);
  }
}

void CProjectedSimpleShadowReceiverGOC::UpdateRenderState(const CStateManager& mgr) {
  if (mSceneNode.get() == nullptr) {
    return;
  }
  mSceneNode->ClearShadowCasters();
  const CTransform4f xf = EntityGOC()->Placement().mTransform;
  const CAABox bounds = mBounds.GetTransformedAABox(xf);
  bool any = false;
  for (const TUniqueId& id : mLinkedCasters) {
    any |= SubmitShadowCaster(mgr, id, bounds);
  }
  for (const TUniqueId& id : mAddedCasters) {
    any |= SubmitShadowCaster(mgr, id, bounds);
  }
  mSceneNode->SetActive(any);
  if (any) {
    mSceneNode->SetTransform(ScaledTransformOf(*EntityGOC()));
  }
}

bool CProjectedSimpleShadowReceiverGOC::SubmitShadowCaster(const CStateManager& mgr, const TUniqueId& id,
                                                           const CAABox& bounds) {
  const CEntityGOC* const entity = CEntityGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(id));
  if (entity == nullptr) {
    return false;
  }
  bool submitted = false;
  for (const TUniqueId componentId : entity->GetComponentIds()) {
    const CSimpleShadowGOC* const shadow =
        CSimpleShadowGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(componentId));
    if (shadow == nullptr || !shadow->ShouldRender() || shadow->GetSimpleShadowNodeProxy().get() == nullptr) {
      continue;
    }
    const CAABox& visible = shadow->GetShadowDrawBounds();
    if (!bounds.DoBoundsOverlap(visible)) {
      continue;
    }
    // From the caster's lowest point down to where its shadow ends.
    const CVector3f min(visible.GetMinPoint().GetX(), shadow->GetShadowBaseBounds().GetMinPoint().GetY(),
                        visible.GetMinPoint().GetZ());
    const CAABox shadowBounds(min, visible.GetMaxPoint());
    SProjectedSimpleShadowCasterData data;
    data.mShadow = shadow->GetSimpleShadowNodeProxy()->GetHandle();
    data.mVisibleBounds = visible;
    data.mShadowBounds = shadowBounds;
    data.mOpacityMax = shadow->GetOpacityMax();
    data.mOpacityAttenuation = shadow->GetOpacityAttenuation();
    data.mSizeScaleMin = shadow->GetSizeScaleMin();
    data.mSizeScaleAttenuation = shadow->GetSizeScaleAttenuation();
    mSceneNode->AddShadowCaster(data);
    submitted = true;
  }
  return submitted;
}

COMPONENT_CONSTRUCT(CProjectedSimpleShadowReceiverGOC)
COMPONENT_SIZE(CProjectedSimpleShadowReceiverGOC)
