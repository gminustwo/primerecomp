#include "MetroidPrime/Components/CWindWakerGOC.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/CWindManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/NEntityPredicates.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/NPlayerUtils.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptLoader/SLdrWindImpulseCompleteEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrWindImpulseDataActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrWindWaker.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_ImpulseComplete = {0x0c595b31};
static const NScriptMsg::EScriptLink skSL_ImpulsePosition = {0x97edb496};
static const ELdrWindImpulsePosition skAtWaker = ELdrWindImpulsePosition(0);
static const ELdrWindImpulsePosition skAtLinkedObject = ELdrWindImpulsePosition(1);
static const ELdrWindImpulsePosition skAtPlayer = ELdrWindImpulsePosition(2);

COMPONENT_CASTS_SOURCE(CWindWakerGOC, 0x53744d89)

COMPONENT_TYPE_SOURCE(CWindWakerGOC, 0x53744d89)

COMPONENT_INTERFACE_SOURCE(CWindWakerGOC, 0x53744d89)

void CWindWakerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x931d274d:
    OnAction_CreateImpulse(mgr, msg, PayloadOf< SLdrWindImpulseDataActionPayload >(msg));
    break;
  }
}

void CWindWakerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(IsReallyActive());
}

void CWindWakerGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

void CWindWakerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

CWindWakerGOC::CWindWakerGOC(SGOComponentInfo& info)
: CGameObjectComponent(info), mThinkSlot(*this, &CWindWakerGOC::Think), mImpulses(2), mImpulseActive() {}

CWindWakerGOC::~CWindWakerGOC() {}

void CWindWakerGOC::OnAction_CreateImpulse(CStateManager& mgr, const CScriptMsg& msg, const SLdrWindImpulseDataActionPayload& payload) {
  const int channel = payload.mWindImpulseData.mWindImpulseChannel;
  mImpulseActive[channel] = true;
  mImpulses[channel] = NWind::SWindImpulseTrackingData(payload.mWindImpulseData, CalculateImpulsePosition(mgr, payload.mWindImpulseData));
}

void CWindWakerGOC::Think(CStateManager& mgr, float dt) {
  bool ended[2] = {};
  for (int i = 0; i < 2; ++i) {
    if (!mImpulseActive[i]) {
      continue;
    }
    NWind::SWindImpulseTrackingData& impulse = mImpulses[i];
    const float end = impulse.mData.x20_ + impulse.mData.x24_;
    if (impulse.mTime < end) {
      if (impulse.mData.x44_) {
        impulse.mPosition = CalculateImpulsePosition(mgr, impulse.mData);
      }
    } else {
      mImpulseActive[i] = false;
      ended[i] = true;
    }
    impulse.mTime = CMath::FastMin(impulse.mTime + dt, end);
    if (mImpulseActive[i]) {
      mgr.GameData()->WindManager()->PushWindImpulse(*this, NWind::EWindImpulseChannel(i));
    }
  }
  const NScriptMsg::SOriginator originator = OriginatorOf(*this);
  const SConnectionRange connections = GetConnectionRange(skSE_ImpulseComplete, ETypedefInterfaceType(0xa1e65289));
  SConnectionRange::const_iterator it = connections.begin();
  const SConnectionRange::const_iterator last = connections.end();
  for (; it != last; ++it) {
    if (ended[static_cast< const SLdrWindImpulseCompleteEventCriteria& >(*it->mCriteria).mWindImpulseChannel]) {
      QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(), originator);
    }
  }
  if (Properties< SLdrWindWaker >().x58_) {
    mgr.GameData()->WindManager()->PushWindState(*this);
  }
}

const SLdrGlobalWindData& CWindWakerGOC::GetGlobalWindData() const { return Properties< SLdrWindWaker >().mGlobalWindData; }

const NWind::SWindImpulseTrackingData& CWindWakerGOC::GetImpulse(NWind::EWindImpulseChannel channel) const { return mImpulses[channel]; }

NWind::SWindImpulseTrackingData& CWindWakerGOC::Impulse(NWind::EWindImpulseChannel channel) { return mImpulses[channel]; }

CVector3f CWindWakerGOC::CalculateImpulsePosition(const CStateManager& mgr, const SLdrWindImpulseData& data) const {
  CVector3f position = CVector3f::skZeroVector;
  switch (data.mWindImpulsePosition) {
  case skAtWaker:
    position = EntityGOC()->Placement().mTransform.GetTranslation();
    break;
  case skAtLinkedObject: {
    const TUniqueId id = FindOneLinkedObject_if(mgr.GetObjectManager(), skSL_ImpulsePosition, NEntityUtils::CIsActiveEntityPredicate());
    if (const CEntityGOC* const entity = NGOCUtils::GetRepresentativeEntity(id, mgr)) {
      position = entity->Placement().mTransform.GetTranslation();
    }
    break;
  }
  case skAtPlayer: {
    const rstl::optional_object< CVector3f > player = NPlayerUtils::GetPlayerPosition(mgr);
    if (player.valid()) {
      position = *player;
    }
    break;
  }
  default:
    break;
  }
  return position + data.x0_;
}

COMPONENT_CONSTRUCT(CWindWakerGOC)
COMPONENT_SIZE(CWindWakerGOC)
