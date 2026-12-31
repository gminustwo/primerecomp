#include "MetroidPrime/Components/CCameraTargetCreatureGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CTerrainAlignmentGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/SGenerateOptions.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCameraTargetCreature.hpp"
#include "MetroidPrime/Typedefs/ConvergenceData/LdrToConvergence.hpp"

// The names are guesses.
static const NScriptMsg::EScriptAction skSA_ActivateComponent = {'ACMP'};
static const NScriptMsg::EScriptAction skSA_DeactivateComponent = {'ICMP'};

COMPONENT_CASTS_SOURCE(CCameraTargetCreatureGOC, 0x9e806c4)

// The object's own component of a type; the game inlines this and the name is a guess.
template < typename T >
static inline const T* FindComponent(const CEntityGOC& entity, const CStateManager& mgr,
                                     EGOComponentType type) {
  const TUniqueId id = entity.GetFirstComponentByComponentType(type);
  if (id == kInvalidUniqueId) {
    return nullptr;
  }
  return static_cast< const T* >(
      const_cast< CStateManager& >(mgr).ObjectManager().ComponentById(id));
}

static const EGOComponentType kTerrainAlignmentType = EGOComponentType(0x2d0f036c);

// It is only active when the level's file says so too.
static inline SGOComponentInfo& LimitActive(SGOComponentInfo& info) {
  info.mActive = info.mActive && static_cast< const SLdrCameraTargetCreature& >(*info.mProperties).mActive;
  return info;
}

CCameraTargetCreatureGOC::CCameraTargetCreatureGOC(SGOComponentInfo& info)
: CCameraTargetBaseGOC(LimitActive(info))
, mTransform(CTransform4f::skIdentity)
, mConvergence(LdrToConvergence(Properties< SLdrCameraTargetCreature >().mConvergence))
, x2e0_(false)
, x2e1_(false)
, x2e2_(false) {
  SetBoundsPadding(Properties< SLdrCameraTargetCreature >().mBoundsPadding);
}

CCameraTargetCreatureGOC::~CCameraTargetCreatureGOC() {}

COMPONENT_TYPE_SOURCE(CCameraTargetCreatureGOC, 0x9e806c4)

void CCameraTargetCreatureGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0xbe0746d7:
    OnAction_ResetForTeleport(mgr, msg);
    break;
  }
}

inline void CCameraTargetCreatureGOC::SetLocalBounds() {
  const SLdrCameraTargetCreature& data = Properties< SLdrCameraTargetCreature >();
  if (data.mUseBoundsShape && data.mBoundsShape.get() != nullptr) {
    const rstl::optional_object< CAABox > bounds = BuildOptionalBounds(*this, *data.mBoundsShape);
    mLocalBounds = bounds;
  }
}

inline void CCameraTargetCreatureGOC::ResetTransform() {
  mConvergence->ResetToValue(0.f);
  mTransform = EntityGOC()->Placement().mTransform;
}

void CCameraTargetCreatureGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CCameraTargetBaseGOC::EntityLoaded(mgr, info);
  SetLocalBounds();
}

void CCameraTargetCreatureGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  ResetTransform();
}

void CCameraTargetCreatureGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    ResetTransform();
  }
  CCameraTargetBaseGOC::OnActivationStateChange(mgr, msg);
}

NGeneration::EResetResult
CCameraTargetCreatureGOC::ResetForGeneration(CStateManager& mgr,
                                             const NGeneration::SGenerateOptions& options) {
  const CScriptMsg msg = CScriptMsg::Create(
      Properties< SLdrCameraTargetCreature >().mActive ? skSA_ActivateComponent
                                                       : skSA_DeactivateComponent,
      options.mGeneratorId, GetUniqueId(), rstl::rc_ptr< const SLdrActionPayload >(),
      NScriptMsg::skNoEvent);
  CCameraTargetCreatureGOC::AcceptScriptMsg(mgr, msg);
  SetLocalBounds();
  CCameraTargetCreatureGOC::Reset(mgr);
  return NGeneration::kRR_Ready;
}

void CCameraTargetCreatureGOC::OnAction_ResetForTeleport(CStateManager& mgr,
                                                         const CScriptMsg& msg) {
  CCameraTargetCreatureGOC::Reset(mgr);
}

void CCameraTargetCreatureGOC::Reset(const CStateManager& mgr) {
  ResetTransform();
  CCameraTargetBaseGOC::Reset(mgr);
}

void CCameraTargetCreatureGOC::Update(const CStateManager& mgr, float dt) {
  CTransform4f xf = EntityGOC()->Placement().mTransform;
  const CVector3f position = xf.GetTranslation();
  CVector3f way = mTransform.GetTranslation() - position;
  mConvergence->SetValue(way.IsNormalizable() ? way.NormalizeWithMagnitude() : 0.f);
  const float left = mConvergence->Update(dt);
  xf.SetTranslation(way * left + position);
  mTransform = xf;
  CCameraTargetBaseGOC::Update(mgr, dt);
}

CVector3f
CCameraTargetCreatureGOC::GetLookAtPositionWithFlags(const CStateManager& mgr,
                                                     TLookAtPositionFlags flags) const {
  const CVector3f origin = CCameraTargetBaseGOC::GetLookAtPositionWithFlags(mgr, flags);
  return origin + mTransform.Rotate(Properties< SLdrCameraTargetCreature >().mLookAtOffset);
}

const CTransform4f& CCameraTargetCreatureGOC::GetTransform(const CStateManager& mgr) const {
  return mTransform;
}

rstl::optional_object< CVector3f >
CCameraTargetCreatureGOC::GetOrbitLookAtPosition(const CStateManager& mgr) const {
  return rstl::optional_object< CVector3f >();
}

ICameraTargetGOC::ETargetPriority
CCameraTargetCreatureGOC::GetTargetPriority(const CStateManager& mgr) const {
  return kTP_Secondary;
}

CVector3f CCameraTargetCreatureGOC::GetSurfaceNormal(const CStateManager& mgr) const {
  if (const ICameraTargetGOC* master = CCameraTargetBaseGOC::GetMasterCameraTargetGOC(mgr)) {
    return master->GetSurfaceNormal(mgr);
  }
  if (const CTerrainAlignmentGOC* terrain =
          FindComponent< CTerrainAlignmentGOC >(*EntityGOC(), mgr, kTerrainAlignmentType)) {
    if (const CTerrainAlignment* alignment = terrain->GetAlignment()) {
      return alignment->GetUp();
    }
  }
  return mTransform.GetColumn(1);
}

bool CCameraTargetCreatureGOC::WasMovementInputDriven(const CStateManager& mgr) const {
  for (const TFunctorR< const bool, const CStateManager& >& functor : mWasInputMovementDriven) {
    if (!functor(mgr)) {
      return false;
    }
  }
  return true;
}

bool CCameraTargetCreatureGOC::IsConsideredOnGround(const CStateManager& mgr, float& height) const {
  return CCameraTargetBaseGOC::IsConsideredOnGround(mgr, height);
}

CVector3f CCameraTargetCreatureGOC::GetDesiredCameraHeading(const CStateManager& mgr) const {
  return CCameraTargetBaseGOC::GetDesiredCameraHeading(mgr);
}

CVector3f CCameraTargetCreatureGOC::GetDesiredLookAheadDirection(
    const CStateManager& mgr, NCameraTarget::EIncludePlatformMotion platform,
    NCameraTarget::EIncludeVerticalMovement vertical) const {
  return CCameraTargetBaseGOC::GetDesiredLookAheadDirection(mgr, platform, vertical);
}

void CCameraTargetCreatureGOC::ConnectWasInputMovementDriven(
    const TFunctorR< const bool, const CStateManager& >& functor) {
  // Room for one more first, twice as much each time.
  const ulong needed = ulong(long(mWasInputMovementDriven.size()) + 1);
  const int old = mWasInputMovementDriven.capacity();
  if (needed > ulong(long(old))) {
    ulong capacity = ulong(long(old == 0 ? 1 : old * 2));
    while (capacity < needed) {
      capacity *= 2;
    }
    mWasInputMovementDriven.reserve(capacity);
  }
  mWasInputMovementDriven.push_back(functor);
}

rstl::optional_object< CAABox >
CCameraTargetCreatureGOC::GetLocalSpaceBounds_Internal(const CStateManager& mgr) const {
  if (mLocalBounds.valid()) {
    return mLocalBounds;
  }
  return CCameraTargetBaseGOC::GetLocalSpaceBounds_Internal(mgr);
}

void CCameraTargetCreatureGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  CCameraTargetBaseGOC::OnAction_Delete(mgr, msg);
}

COMPONENT_CONSTRUCT(CCameraTargetCreatureGOC)
COMPONENT_SIZE(CCameraTargetCreatureGOC)
