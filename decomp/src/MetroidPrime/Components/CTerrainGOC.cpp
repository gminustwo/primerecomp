// Written by tools/goc.py. To work on this class by hand, take this line out of its files first.
#include "MetroidPrime/Components/CTerrainGOC.hpp"

#include "Collision/CAABoxCollisionTree.hpp"
#include "Collision/CCollidableObject.hpp"
#include "Collision/CCollisionMaterial.hpp"
#include "Collision/CExcludeCollisionFilter.hpp"
#include "Collision/CIndexedTriangle.hpp"
#include "Kyoto/Graphics/CTerrainSceneNodeProxy.hpp"
#include "Kyoto/Graphics/NDrawFlags.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Physics/CPhysicsMotionState.hpp"
#include "Kyoto/Physics/CPhysicsNearList.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "Kyoto/Physics/IPhysicsMovementIntegrator.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "Kyoto/Terrain/NTerrainClutter.hpp"
#include "MetroidPrime/CGameTerrainManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/CCollisionProbeGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/GameObjectSmallLists.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTerrain.hpp"
#include "rstl/algorithm.hpp"

// The names are guesses.
static const float skPlayerPadding = 10.f;
static const float skHeightPadding = 20.f;

// Calls it with each probe that is active.
template < typename TFunction >
[[gnu::always_inline]] static inline void ForEachActiveProbe(CStateManager& mgr, TFunction function) {
  TGameObjectSmallLists& lists = mgr.ObjectManager().GameObjectSmallList(NGameObjectList::kSL_CollisionProbes);
  for (const rstl::ncrc_ptr< IGameObjectSmallList >& list : lists) {
    if (list.get() == nullptr) {
      continue;
    }
    for (const CCollisionProbeGOC* probe = static_cast< const TCollisionProbeList& >(*list).GetObjects().first();
         probe != nullptr; probe = probe->mLinkCollisionProbe.mNext) {
      if (probe->IsReallyActive()) {
        function(*probe);
      }
    }
  }
}

COMPONENT_CASTS_SOURCE(CTerrainGOC, 0x2ba4912d)

COMPONENT_TYPE_SOURCE(CTerrainGOC, 0x2ba4912d)

COMPONENT_INTERFACE_SOURCE(CTerrainGOC, 0x2ba4912d)

void CTerrainGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CTerrainGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mUpdateRenderStateSlot.SetActive(IsReallyActive());
  mPrePhysicsSlot.SetActive(IsReallyActive());
}

void CTerrainGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->RenderState().Connect(mUpdateRenderStateSlot);
  mUpdateRenderStateSlot.SetActive(IsReallyActive());
  EntityGOC()->GetArea()->PrePhysicsUpdate().Connect(mPrePhysicsSlot);
  mPrePhysicsSlot.SetActive(IsReallyActive());
}

CTerrainGOC::CTerrainGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mUpdateRenderStateSlot(*this, &CTerrainGOC::UpdateRenderState)
, mPrePhysicsSlot(*this, &CTerrainGOC::PrePhysics)
, mCollision() {}

CTerrainGOC::~CTerrainGOC() {}

void CTerrainGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mgr.TerrainManager()->RegisterTerrainNode(*gpResourceStore, rstl::ncrc_ptr< CTerrainSceneNodeProxy >(),
                                            rstl::ncrc_ptr< NTerrainClutter::CTerrainClutterData >());
  mSceneNode = rstl::ncrc_ptr< CTerrainSceneNodeProxy >();
  mUpdateRenderStateSlot.Disconnect();
  mPrePhysicsSlot.Disconnect();
  DeleteTerrainPhysics(mgr, mCollision);
}

void CTerrainGOC::UpdateRenderState(const CStateManager& mgr) {}

void CTerrainGOC::PrePhysics(CStateManager& mgr, float dt) { UpdateTerrainPhysics(mgr, mCollision, dt); }

void CTerrainGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  OnLoad(mgr);
}

void CTerrainGOC::OnLoad(CStateManager& mgr) { RebuildRenderNode(mgr, IsReallyActive()); }

CPhysicsObject* CTerrainGOC::PhysicsObject(CStateManager& mgr, const STerrainCollisionObject& object) {
  return mgr.PhysicsWorld()->PhysicsObjectById(object.mId);
}

void CTerrainGOC::SetFunctorsActive(CStateManager& mgr, bool active) {
  mUpdateRenderStateSlot.SetActive(active);
  mPrePhysicsSlot.SetActive(active);
}

void CTerrainGOC::DeleteTerrainPhysics(CStateManager& mgr, STerrainCollisionObject& object) {
  if (object.mId != kInvalidPhysicsObjectId) {
    mgr.PhysicsWorld()->DeletePhysicsObject(object.mId);
    object.mId = kInvalidPhysicsObjectId;
    object.mTree = rstl::rc_ptr< CAABoxCollisionTree >();
  }
}

void CTerrainGOC::RebuildRenderNode(CStateManager& mgr, bool active) {
  if (!active) {
    mgr.TerrainManager()->RegisterTerrainNode(*gpResourceStore, rstl::ncrc_ptr< CTerrainSceneNodeProxy >(),
                                              rstl::ncrc_ptr< NTerrainClutter::CTerrainClutterData >());
    return;
  }
  const CEntityGOC& entity = *EntityGOC();
  const CObjectId& area = entity.GetAreaAssetId();
  const SLdrTerrain& properties = Properties< SLdrTerrain >();
  const STerrainMaterialCreateData material(
      properties.xb8_, properties.xbc_, NTerrainFormat::ETerrainLODMeshExtent(properties.xc0_),
      NTerrainFormat::ETerrainLODMeshExtent(properties.xc4_), entity.Placement().mTransform, properties.x18_,
      properties.x28_, properties.x38_, properties.x48_, properties.x58_, properties.x68_, area, properties.x8_,
      *gpResourceStore);

  rstl::ncrc_ptr< NTerrainClutter::CTerrainClutterData > clutter;
  const int setCount = properties.x90_.size();
  if (setCount != 0) {
    const int maxModels = NTerrainClutter::get_max_clutter_models_per_clutter_set();
    rstl::vector< NTerrainClutter::CTerrainClutterSet > sets;
    rstl::vector< CObjectId > allModels;
    rstl::vector< CObjectId > models;
    rstl::vector< float > probabilities;
    rstl::vector< float > conformToTerrain;
    models.reserve(maxModels);
    probabilities.reserve(maxModels);
    conformToTerrain.reserve(maxModels);
    sets.reserve(setCount);
    allModels.reserve(NTerrainClutter::get_max_clutter_models_per_clutter_set() * setCount);
    for (const SLdrTerrainClutterSet& set : Properties< SLdrTerrain >().x90_) {
      if (set.x0_.empty()) {
        continue;
      }
      const int modelCount = rstl::min_val(int(set.x0_.size()), maxModels);
      models.clear();
      probabilities.clear();
      conformToTerrain.clear();
      float sum = 0.f;
      for (int i = 0; i < modelCount; ++i) {
        const SLdrTerrainClutterDescription& description = set.x0_[i];
        models.push_back(description.x0_);
        probabilities.push_back(description.x10_);
        sum += description.x10_;
        conformToTerrain.push_back(description.x14_);
      }
      if (sum > 0.f) {
        for (int i = 0; i < modelCount; ++i) {
          probabilities[i] /= sum;
        }
      }
      rstl::vector< int > indices(models.size(), -1);
      for (int i = 0; i < int(models.size()); ++i) {
        const int known = allModels.size();
        int index = 0;
        while (index < known && !(allModels[index] == models[i])) {
          ++index;
        }
        if (index == known) {
          allModels.push_back(models[i]);
        }
        indices[i] = index;
      }
      sets.emplace_back(indices, probabilities, conformToTerrain);
    }
    const SLdrTerrain& data = Properties< SLdrTerrain >();
    clutter = rstl::make_ncrc_ptr< NTerrainClutter::CTerrainClutterData >(
        rstl::move(allModels), rstl::move(sets), AsReal(data.xc8_), AsReal(data.xcc_), AsReal(data.xd0_),
        AsReal(data.xd4_));
  }

  const CTerrainSceneNodeCreateData createData(CRenderSceneNodeCreateData("Terrain"), material, clutter);
  mSceneNode = NSceneNodeProxy::make_scene_node_proxy_ptr(CTerrainSceneNodeProxy::Build(
      NGOCUtils::get_render_scene(mgr, *this, NRenderGOC::kRTS_World), createData, entity.Placement().mTransform,
      true));
  const SLdrModelLightingData& lighting = Properties< SLdrTerrain >().mModelLightingData;
  mSceneNode->Set90(1, lighting.x15_);
  mSceneNode->Set90(2, lighting.x14_);
  mSceneNode->AddFlags90(NDrawFlags::all_decal_receiver_flags().GetBits());
  mgr.TerrainManager()->RegisterTerrainNode(*gpResourceStore, mSceneNode, clutter);
}

void CTerrainGOC::UpdateTerrainPhysics(CStateManager& mgr, STerrainCollisionObject& object, float dt) {
  if (!IsReallyActive() || !mgr.TerrainManager()->IsReady()) {
    return;
  }
  const CGameTerrainManager& terrain = *mgr.TerrainManager();
  CPhysicsWorld& world = *mgr.PhysicsWorld();
  NPhysicsTypes::CPhysicsNearList nearList;
  const CExcludeCollisionFilter filter(CCollisionFilterList(0x12));
  NPhysicsCollision::FindOverlap(world, terrain.GetWorldBounds(), kInvalidPhysicsObjectId, filter, nearList);
  ulong probeCount = 0;
  ForEachActiveProbe(mgr, [&](const CCollisionProbeGOC&) { ++probeCount; });
  if (probeCount == 0 && nearList.empty()) {
    DeleteTerrainPhysics(mgr, object);
    return;
  }

  typedef CAABoxCollisionTree::CTreeNode TNode;
  rstl::vector< CVector3f > vertices;
  rstl::vector< CIndexedTriangle > triangles;
  rstl::vector< CCollisionMaterial > materials;
  rstl::vector< TNode > nodes;
  CAABox bounds = CAABox::skInvertedBox;
  nodes.resize(1, TNode(CAABoxCollisionTree::kTNT_Branch, 1, 1, bounds)); // filled in at the end
  nodes.reserve(nearList.size() + 1);
  for (const TPhysicsObjectId near : nearList) {
    const CPhysicsObject* const other = world.GetPhysicsObjectById(near);
    if (other == nullptr) {
      continue;
    }
    CAABox box = other->GetState().GetCollisionObject()->GetTransformedAABox(other->GetTransform());
    const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(other->GetScriptObjectId());
    if (component != nullptr && component->EntityGOC() != nullptr &&
        mgr.GameData()->GetPlayer() == component->EntityGOC()) {
      box = box.MakePaddedAABox(CVector3f(skPlayerPadding, 0.f, skPlayerPadding));
    }
    const CPhysicsMotionState motion = other->GetState().GetMovementIntegrator()->PredictMotion(
        world, other->GetState(), dt + dt, IPhysicsMovementIntegrator::EApplyExtraMotion(2));
    const CAABox next = other->GetState().GetCollisionObject()->GetTransformedAABox(motion.GetTargetTransform());
    box.AccumulateBounds(next.GetMinPoint());
    box.AccumulateBounds(next.GetMaxPoint());
    const int first = triangles.size();
    const int count = terrain.GetCollisionTriangles(box, vertices, triangles, materials);
    if (count != 0) {
      const CAABox leaf(box.GetMinPoint() + CVector3f::skDownVector * skHeightPadding,
                        box.GetMaxPoint() + CVector3f::skUpVector * skHeightPadding);
      nodes.emplace_back(CAABoxCollisionTree::kTNT_Leaf, first, first + count, leaf);
      bounds.AccumulateBounds(leaf.GetMinPoint());
      bounds.AccumulateBounds(leaf.GetMaxPoint());
    }
  }
  nodes.reserve(nodes.size() + probeCount);
  ForEachActiveProbe(mgr, [&](const CCollisionProbeGOC& probe) {
    const CAABox box = probe.CalculateCollisionBounds(mgr);
    const int first = triangles.size();
    const int count = terrain.GetCollisionTriangles(box, vertices, triangles, materials);
    if (count != 0) {
      nodes.emplace_back(CAABoxCollisionTree::kTNT_Leaf, first, first + count, box);
      bounds.AccumulateBounds(box.GetMinPoint());
      bounds.AccumulateBounds(box.GetMaxPoint());
    }
  });
  nodes[0] = TNode(CAABoxCollisionTree::kTNT_Branch, 1, nodes.size(), bounds);

  if (object.mTree.get() == nullptr) {
    const CGameObjectComponent* const self = mgr.GetObjectManager().GetComponentById(GetUniqueId());
    if (self != nullptr && self->EntityGOC() != nullptr) {
      object.mTree = rstl::make_rc_ptr< CAABoxCollisionTree >(vertices, triangles, nodes, materials);
      object.mId = world.CreateStaticPhysicsObject(object.mTree, terrain.GetDefaultCollisionMaterial(),
                                                   CTransform4f::skIdentity, GetUniqueId(),
                                                   EntityGOC()->GetAreaId());
      PhysicsObject(mgr, object)->State().SetActive(IsReallyActive());
    }
  } else {
    object.mTree->UpdateStaticPhysics(vertices, triangles, nodes, materials);
  }
  world.ForceStaticObjectUpdate(object.mId);
}

COMPONENT_CONSTRUCT(CTerrainGOC)
COMPONENT_SIZE(CTerrainGOC)
