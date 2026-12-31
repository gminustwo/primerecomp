#include "MetroidPrime/Typedefs/ObjectSelectionMethod/CFlatDirectionalObjectSelectionMethod.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/CCreatureBaseGOC.hpp"
#include "MetroidPrime/Components/CObjectSelectorGOC.hpp"
#include "MetroidPrime/Components/COrbitTargetGOC.hpp"
#include "MetroidPrime/GameObjectSmallLists.hpp"
#include "MetroidPrime/IGameObjectSmallList.hpp"
#include "libm.h"

static inline float NearlyStraight() {
  static const float sCosine = CMath::FastCosR(0.08726646f); // 5 degrees
  return sCosine;
}

CFlatDirectionalObjectSelectionMethod::STargetSelectionParams::STargetSelectionParams(
    TUniqueId best, float bestScore, float minCosine, float halfWidth, const CVector3f& forward, float param6,
    const CVector3f& wanted, const CVector3f& position)
: mBest(best)
, mBestScore(bestScore)
, mMinCosine(minCosine)
, mHalfWidth(halfWidth)
, x10_(param6)
, mDirection(wanted.GetX() != 0.f || wanted.GetY() != 0.f || wanted.GetZ() != 0.f ? wanted : forward)
, mPosition(position) {}

CFlatDirectionalObjectSelectionMethod::CFlatDirectionalObjectSelectionMethod(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IObjectSelectionMethod(properties) {}

CFlatDirectionalObjectSelectionMethod::~CFlatDirectionalObjectSelectionMethod() {}

TYPEDEF_CLASS_SOURCE(FlatDirectionalObjectSelectionMethod, 0xb9846c71)
TYPEDEF_CLASS_BUILDS(FlatDirectionalObjectSelectionMethod, ObjectSelectionMethod)

IObjectSelectionMethod::SSelectionResult
CFlatDirectionalObjectSelectionMethod::SelectObject(const CStateManager& mgr, const CObjectSelectorGOC& selector) {
  SSelectionResult result;
  if (const CEntityGOC* player = mgr.GameData()->GetPlayer()) {
    const CTransform4f& xf = player->Placement().mTransform;
    const CVector3f forward = CVector3f(xf.Get(0, 2), 0.f, xf.Get(2, 2)).AsNormalizedOrZero();
    STargetSelectionParams params(kInvalidUniqueId, 3.4028235e+38f, 0.f, 0.f, forward, 0.f, CVector3f::skZeroVector,
                                  player->Placement().mTranslation);
    result = SelectBestObject(mgr, selector, params);
  }
  return result;
}

bool CFlatDirectionalObjectSelectionMethod::RebuildObjectListOnSelect() {
  const SLdrObjectSelectionMethodFlags& flags = GetData().mObjectSelectionMethodFlags;
  return flags.mConnectedObjects && flags.mRebuildConnectedObjects;
}

IObjectSelectionMethod::SSelectionResult
CFlatDirectionalObjectSelectionMethod::SelectBestObject(const CStateManager& mgr, const CObjectSelectorGOC& selector,
                                                        STargetSelectionParams& params) const {
  SSelectionResult result;
  const SLdrObjectSelectionMethodFlags& flags = GetData().mObjectSelectionMethodFlags;
  if (flags.mCreatures) {
    for (const rstl::ncrc_ptr< IGameObjectSmallList >& list :
         mgr.GetObjectManager().GetGameObjectSmallList(NGameObjectList::kSL_Creatures)) {
      if (!list) {
        continue;
      }
      for (const CCreatureBaseGOC* creature = static_cast< const TCreatureBaseList& >(*list).GetObjects().first();
           creature != nullptr; creature = creature->GetNextCreature()) {
        ScoreTarget(params, *creature);
      }
    }
  }
  if (flags.mOrbitTargets) {
    for (const rstl::ncrc_ptr< IGameObjectSmallList >& list :
         mgr.GetObjectManager().GetGameObjectSmallList(NGameObjectList::kSL_OrbitTargets)) {
      if (!list) {
        continue;
      }
      for (const COrbitTargetGOC* target = static_cast< const TOrbitTargetList& >(*list).GetObjects().first();
           target != nullptr; target = target->GetNextTarget()) {
        ScoreTarget(params, *target);
      }
    }
  }
  if (flags.mConnectedObjects) {
    for (const TUniqueId& id : selector.GetConnectedObjects()) {
      if (const CGameObjectComponent* component = mgr.GetObjectManager().GetComponentById(id)) {
        ScoreTarget(params, *component);
      }
    }
  }
  result.mObject = params.mBest;
  return result;
}

void CFlatDirectionalObjectSelectionMethod::ScoreTarget(STargetSelectionParams& params,
                                                        const CGameObjectComponent& component) const {
  const CVector3f offset = component.EntityGOC()->Placement().mTranslation - params.mPosition;
  const CVector3f flat(offset.GetX(), 0.f, offset.GetZ());
  const float cosine = CVector3f::Dot(params.mDirection, flat.AsNormalizedOrZero());
  if (!(cosine >= 0.f)) {
    return; // behind
  }
  const CVector3f side = CVector3f::Cross(params.mDirection, CVector3f::skUpVector).AsNormalizedOrZero();
  const float across = CVector3f::Dot(flat, side);
  const float most = params.mHalfWidth;
  if (!(__builtin_fabsf(across) <= most)) {
    const CVector3f nearest = flat - side * (across >= 0.f ? most : -most);
    if (!(CVector3f::Dot(params.mDirection, nearest.AsNormalizedOrZero()) >= params.mMinCosine)) {
      return;
    }
  }
  const float score = ScoreFromAngleAndDistance(cosine, offset.Magnitude());
  if (score < params.mBestScore) {
    params.mBestScore = score;
    params.mBest = component.GetUniqueId();
  }
}

float CFlatDirectionalObjectSelectionMethod::ScoreFromAngleAndDistance(float cosine, float distance) const {
  const float angle = powf(CMath::FastMax(NearlyStraight() - cosine, 0.f) * 100.f, 1.5f);
  return angle + powf(CMath::FastMax(distance - 0.5f, 0.f) * 3.f, 1.2f);
}
