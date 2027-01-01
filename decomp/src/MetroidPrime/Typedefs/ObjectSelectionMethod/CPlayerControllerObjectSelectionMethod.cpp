#include "MetroidPrime/Typedefs/ObjectSelectionMethod/CPlayerControllerObjectSelectionMethod.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/CCreatureBaseGOC.hpp"
#include "MetroidPrime/Components/CObjectSelectorGOC.hpp"
#include "MetroidPrime/Components/COrbitTargetGOC.hpp"
#include "MetroidPrime/GameObjectSmallLists.hpp"
#include "MetroidPrime/IGameObjectSmallList.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/NGOCUtils.hpp"

CPlayerControllerObjectSelectionMethod::SSelectionParams::SSelectionParams()
: mPosition(CVector3f::skZeroVector)
, mForward(CVector3f::skForwardVector)
, mWanted(CVector3f::skForwardVector)
, mBestScore(3.4028235e+38f)
, mBest(kInvalidUniqueId) {}

inline void CPlayerControllerObjectSelectionMethod::SSelectionParams::SetFrom(const CEntityGOC& entity) {
  const CEntityGOC::SPlacement& placement = entity.Placement();
  mPosition = placement.mTranslation;
  mForward = CVector3f(placement.mTransform.Get(0, 2), 0.f, placement.mTransform.Get(2, 2)).AsNormalizedOrZero();
}

CPlayerControllerObjectSelectionMethod::CPlayerControllerObjectSelectionMethod(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IObjectSelectionMethod(properties) {}

CPlayerControllerObjectSelectionMethod::~CPlayerControllerObjectSelectionMethod() {}

TYPEDEF_CLASS_SOURCE(PlayerControllerObjectSelectionMethod, 0x0ad276e7)
TYPEDEF_CLASS_BUILDS(PlayerControllerObjectSelectionMethod, ObjectSelectionMethod)

IObjectSelectionMethod::SSelectionResult
CPlayerControllerObjectSelectionMethod::SelectObject(const CStateManager& mgr, const CObjectSelectorGOC& selector) {
  SSelectionResult result;
  if (const CEntityGOC* player = mgr.GameData()->GetPlayer()) {
    SSelectionParams params;
    params.SetFrom(*player);
    if (const CEntityGOC* from = NGOCUtils::GetRepresentativeEntity(selector.GetRepresentativeObjectId(mgr), mgr)) {
      params.SetFrom(*from);
    }
    result = SelectBestObject(mgr, selector, params);
  }
  return result;
}

bool CPlayerControllerObjectSelectionMethod::RebuildObjectListOnSelect() {
  const SLdrObjectSelectionMethodFlags& flags = GetData().mObjectSelectionMethodFlags;
  return flags.mConnectedObjects && flags.mRebuildConnectedObjects;
}

IObjectSelectionMethod::SSelectionResult
CPlayerControllerObjectSelectionMethod::SelectBestObject(const CStateManager& mgr, const CObjectSelectorGOC& selector,
                                                         SSelectionParams& params) const {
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
        RankTestSelection(mgr, *creature, params);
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
        RankTestSelection(mgr, *target, params);
      }
    }
  }
  if (flags.mConnectedObjects) {
    for (const TUniqueId& id : selector.GetConnectedObjects()) {
      if (const CGameObjectComponent* component = mgr.GetObjectManager().GetComponentById(id)) {
        RankTestSelection(mgr, *component, params);
      }
    }
  }
  result.mObject = params.mBest;
  if (params.mBest == kInvalidUniqueId) {
    // Nothing: a place in that direction, but not further to the side than allowed.
    const CVector3f& forward = params.mForward;
    const CVector3f& wanted = params.mWanted;
    if (!(CVector3f::Dot(forward, wanted) >= GetData().mMinAngleCosine)) {
      const float side = wanted.GetX() * forward.GetZ() - forward.GetX() * wanted.GetZ() >= 0.f ? 0.5f : -0.5f;
      const CTransform4f turn =
          CTransform4f::RotateY(CRelAngle::FromRadians(side * GetData().mDefaultYaw * 0.017453292f));
      result.mTransform = CTransform4f::Translate(params.mPosition + turn.Rotate(forward) * GetData().mDefaultDistance);
    } else {
      result.mTransform = CTransform4f::Translate(params.mPosition + wanted * GetData().mDefaultDistance);
    }
  }
  return result;
}

void CPlayerControllerObjectSelectionMethod::RankTestSelection(const CStateManager& mgr,
                                                               const CGameObjectComponent& component,
                                                               SSelectionParams& params) const {
  const CGameObjectComponent* found = mgr.GetObjectManager().GetComponentById(component.GetUniqueId());
  const CEntityGOC* entity = found ? found->EntityGOC() : nullptr;
  if (!entity || !entity->IsReallyActive()) {
    return;
  }
  const CVector3f target = NEntityUtils::CalculateAimTargetPosition(mgr, *entity, -1, 0.f);
  const CVector3f offset(target.GetX() - params.mPosition.GetX(), 0.f, target.GetZ() - params.mPosition.GetZ());
  if (!(offset.MagSquared() <= GetData().mMaxDistanceSquared) || !offset.IsNormalizable()) {
    return;
  }
  const CUnitVector3f direction(offset);
  if (!(CVector3f::Dot(direction, params.mForward) >= GetData().mMinAngleCosine)) {
    return;
  }
  const float turned = 1.f - CVector3f::Dot(direction, params.mWanted);
  const float score = GetData().mAngleWeight * turned + GetData().mDistanceWeight * offset.Magnitude();
  if (score < params.mBestScore) {
    params.mBestScore = score;
    params.mBest = component.GetUniqueId();
  }
}
