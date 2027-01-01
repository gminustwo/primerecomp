#include "MetroidPrime/Components/CAmbientParticleEffectGOC.hpp"

#include "Kyoto/CRandom16.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CParticleDescription.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CGameGlobalObjects.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/IEffectGOC.hpp"
#include "MetroidPrime/NGOCIter.hpp"
#include "MetroidPrime/NTouchableUtils.hpp"
#include "MetroidPrime/SGOComponentInfo.hpp"
#include "MetroidPrime/SGPUFrameTimingData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAmbientParticleEffect.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIntLinkData.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skSL_Effect = {0x2c283df0};
static const EComponentInterfaceType skEffectInterface = EComponentInterfaceType(0x56adbab3);

// Null unless it is a system of plain particles.
static inline CElementGen* ElementGenOf(CStateManager& mgr, TUniqueId id) {
  CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(id);
  if (component != nullptr && component->GetInterfaceType() == skEffectInterface) {
    CParticleGen* const effect = static_cast< IEffectGOC* >(component)->GetParticleGenPtr(mgr);
    if (effect != nullptr && effect->GetDescription()->mType == NParticle::kPT_Element) {
      return static_cast< CElementGen* >(effect);
    }
  }
  return nullptr;
}

static inline rstl::ncrc_ptr< IPrimitiveShapeData > OwnerOf(rstl::auto_ptr< IPrimitiveShapeData >&& made) {
  return rstl::ncrc_ptr< IPrimitiveShapeData >(made.owns() ? made.release() : nullptr);
}

COMPONENT_CASTS_SOURCE(CAmbientParticleEffectGOC, 0xcbe2042d)

COMPONENT_TYPE_SOURCE(CAmbientParticleEffectGOC, 0xcbe2042d)

COMPONENT_INTERFACE_SOURCE(CAmbientParticleEffectGOC, 0xcbe2042d)

void CAmbientParticleEffectGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CAmbientParticleEffectGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mBeforeThinkSlot.SetActive(IsReallyActive());
}

void CAmbientParticleEffectGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mBeforeThinkSlot.Disconnect();
}

void CAmbientParticleEffectGOC::OnAction_SetDebugDrawEnabled(CStateManager& mgr, const CScriptMsg& msg, const SLdrBoolActionPayload& payload) {}

CAmbientParticleEffectGOC::CAmbientParticleEffectGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mBeforeThinkSlot(*this, &CAmbientParticleEffectGOC::BeforeThink)
, mSpawnVolume(0.f)
, mSpawnRate(0.f)
, mPartOfParticle(0.f) {}

CAmbientParticleEffectGOC::~CAmbientParticleEffectGOC() {}

void CAmbientParticleEffectGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  BuildShapesFromScriptData();
  EntityGOC()->GetArea()->BeforeThink().Connect(mBeforeThinkSlot);
  mBeforeThinkSlot.SetActive(IsReallyActive());
}

void CAmbientParticleEffectGOC::BuildShapesFromScriptData() {
  mShapes.clear();
  mShapes.reserve(ulong(long(Properties< SLdrAmbientParticleEffect >().x8_.size())));
  for (rstl::rc_ptr< SLdrIPrimitiveShapeData > data : Properties< SLdrAmbientParticleEffect >().x8_) {
    mShapes.push_back(OwnerOf(IPrimitiveShapeData::BuildFromScriptData(data)));
  }
  mSpawnShape = OwnerOf(IPrimitiveShapeData::BuildFromScriptData(
      InterfaceOf< SLdrIPrimitiveShapeData >(Properties< SLdrAmbientParticleEffect >().x30_)));
  mSpawnVolume = NTouchableUtils::CalculateShapeVolume(
      mSpawnShape, NTouchableUtils::SShapeTransformData(CTransform4f::skIdentity));
  const SLdrAmbientParticleEffect& properties = Properties< SLdrAmbientParticleEffect >();
  mSpawnRate = __builtin_fabsf(properties.xdc_) < 0.00001f ? 0.f : mSpawnVolume * properties.xd8_ / properties.xdc_;
  mPartOfParticle = 0.f;
}

void CAmbientParticleEffectGOC::BeforeThink(CStateManager& mgr, float dt) {
  const CDisplayManager& display = *mgr.GetDisplayManager();
  const NTouchableUtils::SShapeTransformData camera(
      Properties< SLdrAmbientParticleEffect >().xe4_
          ? display.GetCameraManager()->GetCurrentCameraEvenDebug(mgr)->GetTransform()
          : display.GetCurrentCameraTransform(mgr));
  const CEntityGOC::SPlacement& placement = EntityGOC()->Placement();
  const NTouchableUtils::SShapeTransformData here(placement.mTransform, placement.mScale, CVector3f::skZeroVector);
  const float available = CGameGlobalObjects::GetGPUFrameTimingData().CalculateGPUAvailabilityScale();
  const float life = Properties< SLdrAmbientParticleEffect >().xa0_.EvaluateAt(available, nullptr);
  if (life < 1.f) {
    RemoveParticlesOlderThanTime(mgr, life * Properties< SLdrAmbientParticleEffect >().xdc_);
  }
  const float rate = Properties< SLdrAmbientParticleEffect >().x68_.EvaluateAt(available, nullptr) * mSpawnRate;
  const float wanted = mPartOfParticle + rate * dt;
  const int count = int(wanted);
  mPartOfParticle = wanted - float(count);
  if (count < 1) {
    return;
  }
  CRandom16 random(EntityGOC()->GetArea()->Random().Next());
  rstl::growable_reserved_vector< CVector3f, 64 > positions;
  rstl::growable_reserved_vector< CVector3f, 64 > candidates;
  positions.reserve(ulong(uint(count)));
  candidates.reserve(ulong(uint(count)));
  NTouchableUtils::GetRandomPointsInShapeWithNormalizedDistribution(random, mSpawnShape, camera, mSpawnVolume, count,
                                                                    candidates);
  NTouchableUtils::ErasePointsInsideShapeList(candidates, positions, mShapes, here);
  const int found = positions.size();
  if (found == 0) {
    return;
  }
  const CVector3f* const places = positions.data();
  // First by the weights of the effects, then the rest at random.
  const int effectCount = Properties< SLdrAmbientParticleEffect >().x40_.size();
  int least = 0x7fffffff;
  int total = 0;
  for (const int weight : Properties< SLdrAmbientParticleEffect >().x40_) {
    if (weight < least && weight > 0) {
      least = weight;
    }
    total += weight > 0 ? weight : 0;
  }
  int done = 0;
  if (total != 0 && least * found / total >= 1) {
    for (int i = 0; i < effectCount; ++i) {
      const int weight = Properties< SLdrAmbientParticleEffect >().x40_[i];
      if (weight > 0) {
        const int part = weight * found / total;
        SpawnParticlesAtPositions(mgr, part, places + done, i);
        done += part;
      }
    }
  }
  for (; done < found; ++done) {
    SpawnParticlesAtPositions(mgr, 1, places + done, random.RangeI(0, effectCount - 1));
  }
}

void CAmbientParticleEffectGOC::RemoveParticlesOlderThanTime(CStateManager& mgr, float seconds) {
  for (const TUniqueId& id :
       LinkedComponentRange(mgr.GetObjectManager(), skSL_Effect, skEffectInterface, nullptr)) {
    if (CElementGen* const effect = ElementGenOf(mgr, id)) {
      effect->RemoveParticlesOlderThanTimeIncludingChildren(int(seconds * 60.f));
    }
  }
}

void CAmbientParticleEffectGOC::SpawnParticlesAtPositions(CStateManager& mgr, int count, const CVector3f* positions,
                                                          int index) {
  for (const auto& linked :
       LinkedComponentRangeWithData(mgr.GetObjectManager(), skSL_Effect, skEffectInterface, nullptr)) {
    if (static_cast< const SLdrIntLinkData* >(linked.mItem->mData.get())->x8_ != index) {
      continue;
    }
    if (CElementGen* const effect = ElementGenOf(mgr, *linked.mId)) {
      effect->_CreateNewParticleAtPositionsIncludingChildren(count, positions);
    }
  }
}

COMPONENT_CONSTRUCT(CAmbientParticleEffectGOC)
COMPONENT_SIZE(CAmbientParticleEffectGOC)
