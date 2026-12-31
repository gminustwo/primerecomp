#include "MetroidPrime/Components/CChainLightningGOC.hpp"

#include "Kyoto/Math/CAABox.hpp"
#include "MetroidPrime/CComponentSpatialLookupManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/CTakeDamageGOC.hpp"
#include "MetroidPrime/Components/ITouchableGOC.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/NDamageType.hpp"
#include "MetroidPrime/NDamageUtil.hpp"
#include "MetroidPrime/ScriptLoader/SLdrChainLightning.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/CSphereShapeData.hpp"

static const CGuid skChainLightningLookup(0x01a1f4ba, 0x00e3, 0x4db2, 0xa7, 0x9a, 0xbc, 0xc7, 0x0e, 0xc0, 0xc9, 0x90);
static const EComponentInterfaceType skTouchableInterface = EComponentInterfaceType(0x3f069be4);

COMPONENT_CASTS_SOURCE(CChainLightningGOC, 0x6027b2ce)

COMPONENT_TYPE_SOURCE(CChainLightningGOC, 0x6027b2ce)

COMPONENT_INTERFACE_SOURCE(CChainLightningGOC, 0x6027b2ce)

void CChainLightningGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CChainLightningGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

CChainLightningGOC::CChainLightningGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CChainLightningGOC::Think)
, mTransformChangedCallbackSlot(*this, &CChainLightningGOC::TransformChangedCallback)
, mDamage(Properties< SLdrChainLightning >().mDamageInfo)
, mTakeDamageId(kInvalidUniqueId)
, mTouchableId(kInvalidUniqueId)
, mAmount(0.f)
, mBoltDelay(0.f)
, mCooldown(0.f)
, mDepth(-1)
, mTransformChanged(false) {
  mShapes.reserve(1);
  const float radius = Properties< SLdrChainLightning >().xf0_;
  mShapes.push_back(
      rstl::make_ncrc_ptr< CSphereShapeData >(CSphere(CVector3f(0.f, 0.f, 0.f), radius > 0.1f ? radius : 0.1f)));
}

CChainLightningGOC::~CChainLightningGOC() {}

void CChainLightningGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (!CacheRequiredComponents(mgr)) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
    return;
  }
  ConnectFunctors(mgr);
  if (IsReallyActive()) {
    AddToSpatialLookup(mgr);
  }
}

void CChainLightningGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(IsReallyActive());
  if (IsReallyActive()) {
    AddToSpatialLookup(mgr);
  } else {
    RemoveFromSpatialLookup();
  }
}

NGeneration::EResetResult CChainLightningGOC::ResetForGeneration(CStateManager& mgr,
                                                                 const NGeneration::SGenerateOptions& options) {
  if (!CacheRequiredComponents(mgr)) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
  }
  mAmount = 0.f;
  mBoltDelay = 0.f;
  mCooldown = 0.f;
  mDepth = -1;
  return NGeneration::EResetResult(0);
}

void CChainLightningGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
  RemoveFromSpatialLookup();
  mShapes.clear();
  mTransformChangedCallbackSlot.Disconnect();
}

bool CChainLightningGOC::CacheRequiredComponents(const CStateManager& mgr) {
  mTakeDamageId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(0xbde4ab05));
  const bool canBeHurt = mTakeDamageId != kInvalidUniqueId;
  mTouchableId = EntityGOC()->GetFirstComponentByInterfaceType(mgr.GetObjectManager(), skTouchableInterface);
  return canBeHurt && mTouchableId != kInvalidUniqueId;
}

void CChainLightningGOC::ConnectFunctors(CStateManager& mgr) {
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, *EntityGOC(), 0x7db10f4c)) {
    reset->ConnectReset({this, &CChainLightningGOC::Reset});
  }
  EntityGOC()->TransformSignal().Connect(mTransformChangedCallbackSlot);
  mTransformChangedCallbackSlot.SetActive(false);
}

void CChainLightningGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  mAmount = 0.f;
  mBoltDelay = 0.f;
  mCooldown = 0.f;
  mDepth = -1;
}

const CTakeDamageGOC* CChainLightningGOC::GetTakeDamageGOC(const CStateManager& mgr) const {
  return CTakeDamageGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mTakeDamageId));
}

ITouchableGOC* CChainLightningGOC::GetTouchableGOC(const CStateManager& mgr) const {
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(mTouchableId);
  return component != nullptr && component->GetInterfaceType() == skTouchableInterface
             ? static_cast< ITouchableGOC* >(const_cast< CGameObjectComponent* >(component))
             : nullptr;
}

void CChainLightningGOC::AddToSpatialLookup(CStateManager& mgr) {
  if (!mLookupHandle.valid()) {
    const CEntityGOC::SPlacement& placement = EntityGOC()->Placement();
    mLookupHandle = mgr.GameData()->GetComponentSpatialLookupManager()->AddComponent(
        skChainLightningLookup, GetUniqueId(), EntityGOC()->GetAreaId(), &GetTouchableGOC(mgr)->GetPrimitiveShapeList(),
        placement.mTransform, placement.mScale);
  }
  mTransformChangedCallbackSlot.SetActive(true);
}

void CChainLightningGOC::RemoveFromSpatialLookup() {
  mLookupHandle.clear();
  mTransformChangedCallbackSlot.SetActive(false);
}

void CChainLightningGOC::TransformChangedCallback(const CEntityGOC& entity) {
  mTransformChanged = true;
}

void CChainLightningGOC::Think(CStateManager& mgr, float dt) {
  if (mTransformChanged && mLookupHandle.valid()) {
    const ITouchableGOC* const touchable = GetTouchableGOC(mgr);
    const TPrimitiveShapeList& shapes = touchable->GetPrimitiveShapeList();
    mLookupHandle->Update(shapes.empty() ? nullptr : &shapes, touchable->GetTouchableObjectTransform(),
                          touchable->GetTouchableObjectScale());
    mTransformChanged = false;
  }
  if (mBoltDelay > 0.f) {
    mBoltDelay -= dt;
    if (mBoltDelay <= 0.f) {
      PropagateChainLightning(mgr);
    }
  }
  if (mCooldown > 0.f) {
    mCooldown -= dt;
  }
}

bool CChainLightningGOC::ShouldStartChainLightning(const CDamageInfo& info) {
  if (info.GetWeaponType() == NDamageType::AttackType_Creature_ChainLightning() ||
      info.GetWeaponType() == NDamageType::AttackType_Creature_ShockLoop()) {
    return false;
  }
  return !(__builtin_fabsf(info.GetDamageAmount()[3]) < 0.00001f);
}

bool CChainLightningGOC::CanAcceptLightning(int depth) const {
  return mDepth == -1 && depth <= Properties< SLdrChainLightning >().xf4_ && mCooldown <= 0.f;
}

void CChainLightningGOC::StartChainLightning(CStateManager& mgr, const CDamageInfo& info, int depth) {
  if (ShouldStartChainLightning(info) && CanAcceptLightning(depth)) {
    StartChainLightning(mgr, info.GetDamageAmount()[3], depth);
  }
}

float CChainLightningGOC::GetRandomBoltDelay(CStateManager& mgr) {
  const SLdrMinMaxDouble& delay = Properties< SLdrChainLightning >().mMinMaxDouble;
  return EntityGOC()->GetArea()->Random().RangeF(delay.mMin, delay.mMax);
}

void CChainLightningGOC::StartChainLightning(CStateManager& mgr, float amount, int depth) {
  mAmount = amount;
  mDepth = depth;
  mBoltDelay = GetRandomBoltDelay(mgr);
  mDamage.SetDamageAmount(NDamageType::create_damage_type_amount_from_one_type(NDamageType::kDT_Unknown3, amount));
  if (depth != 0) {
    NDamageUtil::ApplyDamage(mgr, GetUniqueId(), EntityGOC()->GetUniqueId(), mDamage, NDamageUtil::TDamageCallback(),
                             NDamageUtil::TIgnoreList());
  }
}

void CChainLightningGOC::DrawLightning(CStateManager& mgr, const CVector3f& to) const {}

void CChainLightningGOC::StopChainingLightning() {
  mAmount = 0.f;
  mBoltDelay = 0.f;
  mDepth = -1;
  mCooldown = Properties< SLdrChainLightning >().xf8_;
}

void CChainLightningGOC::PropagateChainLightning(CStateManager& mgr) {
  const int depth = mDepth + 1;
  rstl::growable_reserved_vector< TUniqueId, 128 > others;
  mgr.GameData()->GetComponentSpatialLookupManager()->GetComponentsInBounds(
      mgr, skChainLightningLookup, mShapes, EntityGOC()->Placement().mTransform, CVector3f::skOneVector, others);
  for (TUniqueId id : others) {
    if (id == GetUniqueId()) {
      continue;
    }
    CChainLightningGOC* const other = CastToPtr(mgr.ObjectManager().ComponentById(id));
    if (other != nullptr && other->CanAcceptLightning(depth)) {
      mBoltDelay = GetRandomBoltDelay(mgr);
      DrawLightning(mgr, other->GetTouchableGOC(mgr)->GetTouchBounds(mgr).GetCenterPoint());
      other->StartChainLightning(mgr, mAmount, depth);
      return; // one at a time: the next one after the delay
    }
  }
  StopChainingLightning();
}

COMPONENT_CONSTRUCT(CChainLightningGOC)
COMPONENT_SIZE(CChainLightningGOC)
