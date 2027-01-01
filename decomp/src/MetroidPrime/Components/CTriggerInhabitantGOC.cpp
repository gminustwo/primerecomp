#include "MetroidPrime/Components/CTriggerInhabitantGOC.hpp"

#include "Kyoto/CDataEnumBitField.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/NTouchableUtils.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTriggerInhabitant.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/CAABoxShapeData.hpp"
#include "rstl/ncrc_ptr.hpp"

// The first two for its own filter, the others for the one in a connection's criterion; of each two the first tells about the
// trigger, the second about itself. The names are guesses.
static const NScriptMsg::EScriptEvent skSE_EnteredTrigger = {0x890100bb};
static const NScriptMsg::EScriptEvent skSE_Entered = {0x9362196c};
static const NScriptMsg::EScriptEvent skSE_ExitedTrigger = {0xdace7450};
static const NScriptMsg::EScriptEvent skSE_Exited = {0x7c41fccc};
static const NScriptMsg::EScriptEvent skSE_EnteredTriggerWithFilter = {0x83ea2a59};
static const NScriptMsg::EScriptEvent skSE_EnteredWithFilter = {0xec238e42};
static const NScriptMsg::EScriptEvent skSE_ExitedTriggerWithFilter = {0x984261da};
static const NScriptMsg::EScriptEvent skSE_ExitedWithFilter = {0xc5ce08d2};

static inline const CDataEnumValue& FilterOf(const SConnection& connection) {
  return static_cast< const SLdrDataEnumValueEventCriteria& >(*connection.mCriteria).x8_;
}

template < typename Filter >
static inline bool AnyConnection(const CGameObjectComponent& component, NScriptMsg::EScriptEvent event, const Filter& matches) {
  const SConnectionRange connections = component.GetConnectionRange(event, ETypedefInterfaceType(0xa62a133d));
  SConnectionRange::const_iterator it = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  for (; it != end; ++it) {
    if (matches(FilterOf(*it))) {
      return true;
    }
  }
  return false;
}

template < typename Filter >
static inline bool AnyConnection(const CGameObjectComponent& component, const Filter& matches) {
  return AnyConnection(component, skSE_EnteredTriggerWithFilter, matches) ||
         AnyConnection(component, skSE_EnteredWithFilter, matches) ||
         AnyConnection(component, skSE_ExitedTriggerWithFilter, matches) ||
         AnyConnection(component, skSE_ExitedWithFilter, matches);
}

static inline void QueueForFilter(CGameObjectComponent& component, CStateManager& mgr, NScriptMsg::EScriptEvent event,
                                  const CDataEnumValue& filter, const NScriptMsg::SOriginator& originator) {
  const SConnectionRange connections = component.GetConnectionRange(event, ETypedefInterfaceType(0xa62a133d));
  SConnectionRange::const_iterator it = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  for (; it != end; ++it) {
    if (filter == FilterOf(*it)) {
      component.QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(), originator);
    }
  }
}

COMPONENT_CASTS_SOURCE(CTriggerInhabitantGOC, 0x91f73d69)

COMPONENT_TYPE_SOURCE(CTriggerInhabitantGOC, 0x91f73d69)

void CTriggerInhabitantGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CTriggerInhabitantGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  CTouchableBaseGOC::OnActivationStateChange(mgr, msg);
}

void CTriggerInhabitantGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->TransformSignal().Connect(mTransformChangedSlot);
}

void CTriggerInhabitantGOC::OnAction_DisableDebugDrawInhabitant(CStateManager& mgr, const CScriptMsg& msg) {}

void CTriggerInhabitantGOC::OnAction_EnableDebugDrawInhabitant(CStateManager& mgr, const CScriptMsg& msg) {}

CTriggerInhabitantGOC::CTriggerInhabitantGOC(SGOComponentInfo& info)
: CTouchableBaseGOC(info, static_cast< const SLdrTriggerInhabitant& >(*info.mProperties).mCommonTouchData)
, mTransformChangedSlot(*this, &CTriggerInhabitantGOC::TransformChanged)
, mTouchBounds(CVector3f(0.f, 0.f, 0.f), CVector3f(0.f, 0.f, 0.f))
, mHasOwnShapes(false)
, mTouchBoundsOutdated(true) {}

CTriggerInhabitantGOC::~CTriggerInhabitantGOC() {}

inline void CTriggerInhabitantGOC::UpdateTouchBounds() const {
  const CEntityGOC::SPlacement& placement = EntityGOC()->Placement();
  mTouchBounds = NTouchableUtils::CalculatePrimitiveShapesBoundingBox(
      mShapes, NTouchableUtils::SShapeTransformData(placement.mTransform, placement.mScale, CVector3f(0.f, 0.f, 0.f)));
}

void CTriggerInhabitantGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mTransformChangedSlot.Disconnect();
  CTouchableBaseGOC::OnAction_Delete(mgr, msg);
}

void CTriggerInhabitantGOC::TransformChanged(const CEntityGOC& entity) { mTouchBoundsOutdated = true; }

void CTriggerInhabitantGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CTouchableBaseGOC::EntityLoaded(mgr, info);
  InitializeShapesList(mgr);
}

void CTriggerInhabitantGOC::InitializeShapesList(const CStateManager& mgr) {
  if (!mHasOwnShapes) {
    NTouchableUtils::BuildPrimitiveShapeList(Properties< SLdrTriggerInhabitant >().xd8_, *EntityGOC(),
                                             EntityGOC()->Placement().mScale, mShapes);
  }
}

const CTransform4f& CTriggerInhabitantGOC::GetTouchableObjectTransform() const { return EntityGOC()->Placement().mTransform; }

const CVector3f& CTriggerInhabitantGOC::GetTouchableObjectScale() const { return EntityGOC()->Placement().mScale; }

void CTriggerInhabitantGOC::SetPrimitiveShapeList(const TPrimitiveShapeList& shapes) {
  mShapes = shapes;
  UpdateTouchBounds();
  mHasOwnShapes = true;
}

const TPrimitiveShapeList& CTriggerInhabitantGOC::GetPrimitiveShapeList() const { return mShapes; }

void CTriggerInhabitantGOC::SetBoundingBox(const CAABox& bounds) {
  const CVector3f& scale = EntityGOC()->Placement().mScale;
  const CVector3f size = bounds.GetMaxPoint() - bounds.GetMinPoint();
  const CVector3f half(size.GetX() / scale.GetX() * 0.5f, size.GetY() / scale.GetY() * 0.5f, size.GetZ() / scale.GetZ() * 0.5f);
  const CVector3f from = bounds.GetCenterPoint() - half;
  const CAABox box(from, half + bounds.GetCenterPoint());
  mShapes.clear();
  mShapes.reserve(1);
  mShapes.push_back(rstl::ncrc_ptr< IPrimitiveShapeData >(NEW CAABoxShapeData(box)));
  UpdateTouchBounds();
  mHasOwnShapes = true;
}

CAABox CTriggerInhabitantGOC::GetTouchBounds(const CStateManager& mgr) const {
  if (mTouchBoundsOutdated) {
    UpdateTouchBounds();
    mTouchBoundsOutdated = false;
  }
  return mTouchBounds;
}

rstl::optional_object< CAABox > CTriggerInhabitantGOC::GetOverrideTouchBounds(const CStateManager& mgr) const {
  return rstl::optional_object< CAABox >();
}

void CTriggerInhabitantGOC::Touch(CStateManager& mgr, ITouchableGOC& other) { mTouched.Send(mgr, *this, other); }

rstl::single_ptr< ISlot > CTriggerInhabitantGOC::ConnectTouchCallback(
    const TFunctorR< void, CStateManager&, ITouchableGOC&, ITouchableGOC& >& callback) {
  return mTouched.Connect(callback);
}

void CTriggerInhabitantGOC::ConnectOverrideTouchBoundsFunctor(
    const TFunctorR< const rstl::optional_object< CAABox >, const CStateManager& >& functor) {}

bool CTriggerInhabitantGOC::HasFilter(const CDataEnumValue& filter) const {
  return filter == Properties< SLdrTriggerInhabitant >().x100_ ||
         AnyConnection(*this, [&](const CDataEnumValue& value) { return filter == value; });
}

bool CTriggerInhabitantGOC::HasFilter(const CDataEnumBitField& filters) const {
  return filters.IsBitSet(Properties< SLdrTriggerInhabitant >().x100_) ||
         AnyConnection(*this, [&](const CDataEnumValue& value) { return filters.IsBitSet(value); });
}

void CTriggerInhabitantGOC::NotifyAction(CStateManager& mgr, const CGameObjectComponent& component, ENotifyAction action,
                                         const CDataEnumValue& filter) {
  if (!IsReallyActive()) {
    return;
  }
  if (action == ENotifyAction(0)) {
    const NScriptMsg::SOriginator trigger = OriginatorOf(component);
    const NScriptMsg::SOriginator self = OriginatorOf(*this);
    if (filter == Properties< SLdrTriggerInhabitant >().x100_) {
      QueueScriptMsgs(skSE_EnteredTrigger, mgr, trigger);
      QueueScriptMsgs(skSE_Entered, mgr, self);
    }
    QueueForFilter(*this, mgr, skSE_EnteredTriggerWithFilter, filter, trigger);
    QueueForFilter(*this, mgr, skSE_EnteredWithFilter, filter, self);
  } else if (action == ENotifyAction(1)) {
    const NScriptMsg::SOriginator trigger = OriginatorOf(component);
    const NScriptMsg::SOriginator self = OriginatorOf(*this);
    if (filter == Properties< SLdrTriggerInhabitant >().x100_) {
      QueueScriptMsgs(skSE_ExitedTrigger, mgr, trigger);
      QueueScriptMsgs(skSE_Exited, mgr, self);
    }
    QueueForFilter(*this, mgr, skSE_ExitedTriggerWithFilter, filter, trigger);
    QueueForFilter(*this, mgr, skSE_ExitedWithFilter, filter, self);
  }
}

COMPONENT_CONSTRUCT(CTriggerInhabitantGOC)
COMPONENT_SIZE(CTriggerInhabitantGOC)
