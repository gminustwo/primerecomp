#pragma once

#include "Kyoto/Audio/CRetronomeSignalData.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

struct SLdrIntActionPayload;

class CRenderVertexAnimatedModel;
namespace NVertAnimUtil {
class CVertAnimUserNotify;
}
struct SLdrActorVertexAnimationPlayListEntry;

class CActorVertexAnimationPlayListGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CActorVertexAnimationPlayListGOC);

  CActorVertexAnimationPlayListGOC(SGOComponentInfo& info);
  ~CActorVertexAnimationPlayListGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_ResumeAnim(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_QueueAnimByIndex(CStateManager& mgr, const CScriptMsg& msg, const SLdrIntActionPayload& payload);
  void OnAction_PauseAnim(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StartAnimByIndex(CStateManager& mgr, const CScriptMsg& msg, const SLdrIntActionPayload& payload);

  void Think(CStateManager& mgr, float dt);
  enum EPlayAnimHint : int { kPAH_StopCurrent, kPAH_Last = 1 }; // the names are guesses
  typedef rstl::enum_bit_field< EPlayAnimHint, uchar, kPAH_Last > TPlayAnimHints;

  // Whether at least one model has it now.
  bool QueueAnimByIndex(CStateManager& mgr, const TUniqueId& originator, const SLdrIntActionPayload& payload,
                        const TPlayAnimHints& hints);
  bool QueueAnimByIndex(CStateManager& mgr, TUniqueId target, int index, const TPlayAnimHints& hints);
  bool SetAnimPhaseByIndex(CStateManager& mgr, int index, float phase);
  bool CheckPlayIndex(int index) const;
  const rstl::vector< TUniqueId >& UpdateActiveTargets(CStateManager& mgr);
  const rstl::vector< TUniqueId >& UpdateActiveTargets(CStateManager& mgr, const TUniqueId& originator);
  CRenderVertexAnimatedModel* RenderVertexAnimatedModelForComponent(CStateManager& mgr, TUniqueId id);
  const SLdrActorVertexAnimationPlayListEntry*
  GetNextAnimEntryPtr(const SLdrActorVertexAnimationPlayListEntry* entry) const;
  void OnVertAnimEvent(CStateManager& mgr, const NVertAnimUtil::CVertAnimUserNotify& notify, TUniqueId id);
  void RetronomeEventCallback(NAxal::EEventType event, uint value, const NAxal::SRetronomeBeatSettings& beat);

private:
  TFrameSignal::slot mThinkSlot;
  TUniqueId mOriginatorId;
  rstl::vector< TUniqueId > mTargets;
  bool mTargetsOwnObject; // its model has such an animation
  rstl::vector< rstl::single_ptr< ISlot > > mUserEventSlots;
  rstl::vector< TUniqueId > mConnectedIds; // sorted, one for each slot
  float mTempo;
  rstl::single_ptr< ISlot > mRetronomeSlot;
  bool mHasFollowUps;
};
CHECK_SIZEOF(CActorVertexAnimationPlayListGOC, 0x100);
