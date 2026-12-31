#include "MetroidPrime/Components/CAnimVisibilityStateGroupManagerGOC.hpp"

#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharPose.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CExplosionGOC.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/SGOComponentInfo.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnimVisibilityStateGroupManager.hpp"

static inline bool HasExplosion(const SLdrExplosionData& data) {
  return !(data.x0_ == gkInvalidAssetId && data.x10_ == gkInvalidAssetId);
}

COMPONENT_CASTS_SOURCE(CAnimVisibilityStateGroupManagerGOC, 0xd34ab306)

CAnimVisibilityStateGroupManagerGOC::CAnimVisibilityStateGroupManagerGOC(SGOComponentInfo& info)
: CGameObjectComponent(info) {}

COMPONENT_TYPE_SOURCE(CAnimVisibilityStateGroupManagerGOC, 0xd34ab306)

COMPONENT_INTERFACE_SOURCE(CAnimVisibilityStateGroupManagerGOC, 0xd34ab306)

void CAnimVisibilityStateGroupManagerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  }
}

void CAnimVisibilityStateGroupManagerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CAnimVisibilityStateGroupManagerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CAnimVisibilityStateGroupManagerGOC::~CAnimVisibilityStateGroupManagerGOC() {}

void CAnimVisibilityStateGroupManagerGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (Properties< SLdrAnimVisibilityStateGroupManager >().x8_.size() <= 0) {
    return;
  }
  const CChar* const character = NEntityUtils::GetCharacterFromEntityById(mgr, GetUniqueId());
  if (character == nullptr) {
    return;
  }
  mStateBits.reserve(ulong(long(Properties< SLdrAnimVisibilityStateGroupManager >().x8_.size())));
  for (int i = 0; i < Properties< SLdrAnimVisibilityStateGroupManager >().x8_.size(); ++i) {
    mStateBits.push_back(rstl::vector< int >());
    if (Properties< SLdrAnimVisibilityStateGroupManager >().x8_[i].x0_.size() <= 0) {
      continue;
    }
    mStateBits[i].reserve(ulong(long(Properties< SLdrAnimVisibilityStateGroupManager >().x8_[i].x0_.size())));
    for (int j = 0; j < Properties< SLdrAnimVisibilityStateGroupManager >().x8_[i].x0_.size(); ++j) {
      const rstl::string& name = Properties< SLdrAnimVisibilityStateGroupManager >().x8_[i].x0_[j].x0_;
      mStateBits[i].push_back(name.empty() ? -1 : character->GetStateId(name));
    }
  }
}

void CAnimVisibilityStateGroupManagerGOC::GetVisibilityStateBitAndGroupIndexForStateName(const rstl::string& name,
                                                                                         int& bit, int& group) const {
  bit = -1;
  group = -1;
  for (int i = 0; i < Properties< SLdrAnimVisibilityStateGroupManager >().x8_.size(); ++i) {
    for (int j = 0; j < Properties< SLdrAnimVisibilityStateGroupManager >().x8_[i].x0_.size(); ++j) {
      if (Properties< SLdrAnimVisibilityStateGroupManager >().x8_[i].x0_[j].x0_ == name) {
        bit = mStateBits[i][j];
        group = i;
        return;
      }
    }
  }
}

void CAnimVisibilityStateGroupManagerGOC::SetVisibilityStateBit(CStateManager& mgr, int bit, int group) {
  if (bit < 0 || group < 0 || !IsReallyActive() || group >= mStateBits.size()) {
    return;
  }
  CChar* const character = NEntityUtils::CharacterFromEntityById(mgr, GetUniqueId());
  if (character == nullptr) {
    return;
  }
  for (int i = 0; i < mStateBits[group].size(); ++i) {
    const int state = mStateBits[group][i];
    if (state == -1) {
      continue;
    }
    bool shows = false;
    bool hides = false;
    if (state == bit) {
      if (HasExplosion(StateData(group, i).x18_)) {
        shows = !character->GetPose().GetStateBit(bit);
      }
    } else if (HasExplosion(StateData(group, i).x50_)) {
      hides = character->GetPose().GetStateBit(state);
    }
    CTransform4f xf = EntityGOC()->Placement().mTransform;
    if ((hides || shows) && !StateData(group, i).x88_.empty()) {
      xf = character->GetTransform(character->GetNodeId(StateData(group, i).x88_, NAnim::EAttrSpace(3)));
    }
    if (hides) {
      CExplosionGOC::CreateExplosion(mgr, GetUniqueId(), EntityGOC()->GetAreaId(), xf, CVector3f::skOneVector,
                                     StateData(group, i).x50_, rstl::optional_object< CModelLightingData >(),
                                     EntityGOC()->GetUniqueId());
    }
    if (shows) {
      CExplosionGOC::CreateExplosion(mgr, GetUniqueId(), EntityGOC()->GetAreaId(), xf, CVector3f::skOneVector,
                                     StateData(group, i).x18_, rstl::optional_object< CModelLightingData >(),
                                     EntityGOC()->GetUniqueId());
    }
    character->Pose()->SetStateBit(mStateBits[group][i], state == bit);
  }
}

void CAnimVisibilityStateGroupManagerGOC::ClearVisibilityStateBit(CStateManager& mgr, int state, int group) {
  if (state < 0 || group < 0 || !IsReallyActive() || group >= mStateBits.size() ||
      state >= mStateBits[group].size()) {
    return;
  }
  CChar* const character = NEntityUtils::CharacterFromEntityById(mgr, GetUniqueId());
  if (character == nullptr) {
    return;
  }
  const int bit = mStateBits[group][state];
  if (bit == -1 || !character->GetPose().GetStateBit(bit)) {
    return;
  }
  const bool explodes = HasExplosion(StateData(group, state).x50_);
  CTransform4f xf = EntityGOC()->Placement().mTransform;
  if (explodes) {
    if (!StateData(group, state).x88_.empty()) {
      xf = character->GetTransform(character->GetNodeId(StateData(group, state).x88_, NAnim::EAttrSpace(3)));
    }
    CExplosionGOC::CreateExplosion(mgr, GetUniqueId(), EntityGOC()->GetAreaId(), xf, CVector3f::skOneVector,
                                   StateData(group, state).x50_, rstl::optional_object< CModelLightingData >(),
                                   EntityGOC()->GetUniqueId());
  }
  character->Pose()->SetStateBit(mStateBits[group][state], false);
}

COMPONENT_CONSTRUCT(CAnimVisibilityStateGroupManagerGOC)
COMPONENT_SIZE(CAnimVisibilityStateGroupManagerGOC)
