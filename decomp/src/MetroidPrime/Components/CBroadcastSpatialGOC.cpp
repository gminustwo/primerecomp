#include "MetroidPrime/Components/CBroadcastSpatialGOC.hpp"

#include "MetroidPrime/CComponentSpatialLookupManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/CBroadcastSpatialListenerGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NTouchableUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBroadcastSpatial.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueActionPayload.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/growable_reserved_vector.hpp"

static NScriptMsg::EScriptEvent skBroadcast = {0xbdd75738};
static NScriptMsg::EScriptLink skExcluded = {0x357370eb};
static NScriptMsg::EScriptLink skStopping = {0x1b1ea15c};

static const EComponentInterfaceType kListenerType = EComponentInterfaceType(-0x301a3a21);

[[gnu::noinline]] static CScriptMsg CreateBroadcastMsg(TUniqueId sender, const NScriptMsg::SOriginator& originator,
                                     const CDataEnumValue& tag) {
  const rstl::rc_ptr< SLdrDataEnumValueActionPayload > payload = NewPayload< SLdrDataEnumValueActionPayload >();
  payload->mValue = tag;
  return CScriptMsg::CreateWithOriginator(CBroadcastSpatialListenerGOC::GetReceiveBroadcastAction(), sender,
                                          kInvalidUniqueId, originator, AsPayload(payload), skBroadcast);
}

// Sends one message to every listener that isn't left out.
class CBroadcastVisitor : public IComponentSpatialVisitorNc {
public:
  inline CBroadcastVisitor(const CGameObjectComponent& component, const CScriptMsg& msg,
                           const rstl::vector< TUniqueId >& excluded)
  : mComponent(component)
  , mMsg(msg)
  , mExcluded(excluded) {}
  ~CBroadcastVisitor() override {}

  void Visit(TUniqueId id) override {
    if (rstl::find(mExcluded.begin(), mExcluded.end(), id) == mExcluded.end()) {
      CScriptMsg msg(mMsg);
      msg.SetTarget(id);
      mComponent.EntityGOC()->GetArea()->QueueScriptMsg(msg);
    }
  }

private:
  const CGameObjectComponent& mComponent;
  CScriptMsg mMsg;
  const rstl::vector< TUniqueId >& mExcluded;
};

COMPONENT_CASTS_SOURCE(CBroadcastSpatialGOC, 0x9aafcb03)

COMPONENT_TYPE_SOURCE(CBroadcastSpatialGOC, 0x9aafcb03)

void CBroadcastSpatialGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x8f2d930b:
    OnAction_BroadcastOneShotDeprecated(mgr, msg);
    break;
  case 0xbaca59b4:
    OnAction_BeginBroadcasting(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 0xbbd1c699:
    OnAction_EndBroadcasting(mgr, msg);
    break;
  case 0xc0e16214:
    OnAction_BroadcastAllDeprecated(mgr, msg);
    break;
  case 0xd56a6e30:
    OnAction_BeginBroadcastingDeprecated(mgr, msg);
    break;
  case 0xdf7830c2:
    OnAction_BroadcastOneShot(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 0xe00be12a:
    OnAction_BroadcastOneShotWithOriginatorTransform(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 0xf4af6387:
    OnAction_BroadcastAll(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  }
}

void CBroadcastSpatialGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

CBroadcastSpatialGOC::CBroadcastSpatialGOC(SGOComponentInfo& info)
: IBroadcasterGOC(info)
, mThinkSlot(*this, &CBroadcastSpatialGOC::Think)
, mShapesGiven(false)
, mState(kBS_Idle)
, mTag(CDataEnumValue::Invalid())
, mOriginator(kInvalidUniqueId, CTransform4f::skIdentity) {}

CBroadcastSpatialGOC::~CBroadcastSpatialGOC() {}

inline NScriptMsg::SOriginator CBroadcastSpatialGOC::OriginatorFor(const CScriptMsg& msg) const {
  NScriptMsg::SOriginator originator = msg.GetOriginator();
  if (originator.mId == kInvalidUniqueId) {
    originator = OriginatorOf(*this);
  }
  return originator;
}

inline TAreaId CBroadcastSpatialGOC::AreaToBroadcastIn() const {
  return Properties< SLdrBroadcastSpatial >().x48_ ? EntityGOC()->GetAreaId() : kInvalidAreaUniqueId;
}

void CBroadcastSpatialGOC::OnAction_BroadcastOneShotDeprecated(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    const NScriptMsg::SOriginator originator = OriginatorFor(msg);
    rstl::vector< TUniqueId > excluded;
    FindLinkedComponents(mgr.ObjectManager(), skExcluded, kListenerType, excluded);
    const SLdrBroadcastSpatial& properties = Properties< SLdrBroadcastSpatial >();
    DoBroadcast(mgr, properties.x8_, properties.x18_, mShapes, EntityGOC()->Placement().mTransform,
                EntityGOC()->Placement().mScale, *this, originator, excluded, AreaToBroadcastIn());
  }
}

void CBroadcastSpatialGOC::OnAction_BroadcastOneShot(CStateManager& mgr, const CScriptMsg& msg,
                                                     const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive()) {
    const NScriptMsg::SOriginator originator = OriginatorFor(msg);
    rstl::vector< TUniqueId > excluded;
    FindLinkedComponents(mgr.ObjectManager(), skExcluded, kListenerType, excluded);
    DoBroadcast(mgr, Properties< SLdrBroadcastSpatial >().x8_, payload.mValue, mShapes,
                EntityGOC()->Placement().mTransform, EntityGOC()->Placement().mScale, *this, originator, excluded,
                AreaToBroadcastIn());
  }
}

void CBroadcastSpatialGOC::OnAction_BroadcastOneShotWithOriginatorTransform(
    CStateManager& mgr, const CScriptMsg& msg, const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive() && msg.GetOriginator().mTransform.valid()) {
    const CVector3f& scale = EntityGOC()->Placement().mScale;
    rstl::vector< TUniqueId > excluded;
    FindLinkedComponents(mgr.ObjectManager(), skExcluded, kListenerType, excluded);
    DoBroadcast(mgr, Properties< SLdrBroadcastSpatial >().x8_, payload.mValue, mShapes, *msg.GetOriginator().mTransform,
                scale, *this, msg.GetOriginator(), excluded, AreaToBroadcastIn());
  }
}

inline void CBroadcastSpatialGOC::BroadcastAll(CStateManager& mgr, const CScriptMsg& msg, const CDataEnumValue& tag) {
  const NScriptMsg::SOriginator originator = OriginatorFor(msg);
  rstl::vector< TUniqueId > excluded;
  FindLinkedComponents(mgr.ObjectManager(), skExcluded, kListenerType, excluded);
  const CComponentSpatialLookupManager& lookup = *mgr.GameData()->GetComponentSpatialLookupManager();
  CBroadcastVisitor visitor(*this, CreateBroadcastMsg(GetUniqueId(), originator, tag), excluded);
  const CGuid& kind = Properties< SLdrBroadcastSpatial >().x8_;
  if (!Properties< SLdrBroadcastSpatial >().x48_) {
    lookup.VisitAllComponents(kind, visitor);
  } else {
    lookup.VisitAllComponentsForArea(kind, EntityGOC()->GetAreaId(), visitor);
  }
}

void CBroadcastSpatialGOC::OnAction_BroadcastAllDeprecated(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    BroadcastAll(mgr, msg, Properties< SLdrBroadcastSpatial >().x18_);
  }
}

void CBroadcastSpatialGOC::OnAction_BroadcastAll(CStateManager& mgr, const CScriptMsg& msg,
                                                 const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive()) {
    BroadcastAll(mgr, msg, payload.mValue);
  }
}

inline void CBroadcastSpatialGOC::Begin(const CScriptMsg& msg, const CDataEnumValue& tag) {
  mState = kBS_Broadcasting;
  mTag = tag;
  mOriginator = msg.GetOriginator();
  if (mOriginator.mId == kInvalidUniqueId) {
    mOriginator = OriginatorOf(*this);
  }
  mThinkSlot.SetActive(true);
}

void CBroadcastSpatialGOC::OnAction_BeginBroadcastingDeprecated(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    Begin(msg, Properties< SLdrBroadcastSpatial >().x18_);
  }
}

void CBroadcastSpatialGOC::OnAction_BeginBroadcasting(CStateManager& mgr, const CScriptMsg& msg,
                                                      const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive()) {
    Begin(msg, payload.mValue);
  }
}

void CBroadcastSpatialGOC::OnAction_EndBroadcasting(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mState = kBS_Idle;
    mThinkSlot.SetActive(false);
  }
}

void CBroadcastSpatialGOC::DoBroadcast(CStateManager& mgr, const CGuid& kind, const CDataEnumValue& tag,
                                       const TPrimitiveShapeList& shapes, const CGameObjectComponent& sender,
                                       const NScriptMsg::SOriginator& originator,
                                       const rstl::vector< TUniqueId >& excluded, TAreaId area) {
  const CEntityGOC::SPlacement& placement = sender.EntityGOC()->Placement();
  DoBroadcast(mgr, kind, tag, shapes, placement.mTransform, placement.mScale, sender, originator, excluded, area);
}

void CBroadcastSpatialGOC::DoBroadcast(CStateManager& mgr, const CGuid& kind, const CDataEnumValue& tag,
                                       const TPrimitiveShapeList& shapes, const CTransform4f& xf,
                                       const CVector3f& scale, const CGameObjectComponent& sender,
                                       const NScriptMsg::SOriginator& originator,
                                       const rstl::vector< TUniqueId >& excluded, TAreaId area) {
  if (kind == CGuid()) {
    return;
  }
  rstl::growable_reserved_vector< TUniqueId, 128 > targets;
  const CComponentSpatialLookupManager& lookup = *mgr.GameData()->GetComponentSpatialLookupManager();
  if (kInvalidAreaUniqueId == area) {
    lookup.GetComponentsInBounds(mgr, kind, shapes, xf, scale, targets);
  } else {
    lookup.GetComponentsInBoundsForArea(mgr, kind, shapes, xf, scale, area, targets);
  }
  if (targets.empty()) {
    return;
  }
  for (const TUniqueId& id : excluded) {
    rstl::growable_reserved_vector< TUniqueId, 128 >::iterator at = rstl::find(targets.begin(), targets.end(), id);
    if (at != targets.end()) {
      *at = targets[targets.size() - 1];
      targets.pop_back();
    }
  }
  CGameArea& from = *sender.EntityGOC()->GetArea();
  CScriptMsg msg = CreateBroadcastMsg(sender.GetUniqueId(), originator, tag);
  for (const TUniqueId& id : targets) {
    msg.SetTarget(id);
    from.QueueScriptMsg(msg);
  }
}

void CBroadcastSpatialGOC::Think(CStateManager& mgr, float dt) {
  rstl::vector< TUniqueId > excluded;
  FindLinkedComponents(mgr.ObjectManager(), skExcluded, kListenerType, excluded);
  const SLdrBroadcastSpatial& properties = Properties< SLdrBroadcastSpatial >();
  DoBroadcast(mgr, properties.x8_, mTag, mShapes, EntityGOC()->Placement().mTransform, EntityGOC()->Placement().mScale,
              *this, mOriginator, excluded, AreaToBroadcastIn());
}

void CBroadcastSpatialGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  NTouchableUtils::BuildPrimitiveShapeList(Properties< SLdrBroadcastSpatial >().x20_, *EntityGOC(),
                                           EntityGOC()->Placement().mScale, mShapes);
  FindLinkedComponents(mgr.ObjectManager(), skStopping, EComponentInterfaceType(0xf0240d23), mStopping);
}

void CBroadcastSpatialGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  UpdateThinkStatus();
}

void CBroadcastSpatialGOC::UpdateThinkStatus() {
  mThinkSlot.SetActive(IsReallyActive() && mState == kBS_Broadcasting);
}

void CBroadcastSpatialGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  UpdateThinkStatus();
}

void CBroadcastSpatialGOC::SetPrimitiveShapeList(const TPrimitiveShapeList& shapes) {
  if (&shapes != &mShapes) {
    mShapes = shapes;
  }
  mShapesGiven = true;
}

COMPONENT_CONSTRUCT(CBroadcastSpatialGOC)
COMPONENT_SIZE(CBroadcastSpatialGOC)
