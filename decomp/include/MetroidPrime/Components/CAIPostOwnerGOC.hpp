#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class IAIPostGOC;

namespace NResetObject {
class SResetContext;
}

class CAIPostOwnerGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CAIPostOwnerGOC);

  CAIPostOwnerGOC(SGOComponentInfo& info);
  ~CAIPostOwnerGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  const IAIPostGOC* GetOwnedAIPost(const CStateManager& mgr) const;
  bool TryReservePost(CStateManager& mgr, IAIPostGOC& post);
  void ReleasePost(CStateManager& mgr);
  rstl::single_ptr< ISlot > ConnectAIPostChanged(const TFunctorR< void, CStateManager&, const TUniqueId >& callback);
  inline TUniqueId GetOwnedAIPostId() const { return mOwnedAIPostId; } // the name is a guess
  inline TUniqueId GetPreviousOwnedAIPostId() const { return mPreviousOwnedAIPostId; } // the name is a guess
  inline bool OwnsPost() const { return mOwnedAIPostId != kInvalidUniqueId; } // the name is a guess
  enum EEmitPostChangedSignal { kEPCS_No, kEPCS_Yes };                        // the names of the values are guesses
  void ConnectCreatureFunctors(CStateManager& mgr);
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  void ReleasePostInternal(CStateManager& mgr, EEmitPostChangedSignal emit);
  const IAIPostGOC* GetPreviousOwnedAIPost(const CStateManager& mgr) const;
  void SetOwnedAIPost(CStateManager& mgr, const TUniqueId id, EEmitPostChangedSignal emit);

private:
  TUniqueId mOwnedAIPostId;
  TUniqueId mPreviousOwnedAIPostId;
  TSignalR< void, CStateManager&, const TUniqueId > mAIPostChanged;
};
CHECK_SIZEOF(CAIPostOwnerGOC, 0x80);
