#pragma once

#include "Kyoto/CDataEnumBitField.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IAIPostGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSniperPoint.hpp"
#include "rstl/intrusive_list_hook.hpp"
#include "types.h"

class CEntityGOC;

class CSniperPointGOC : public IAIPostGOC {
public:
  COMPONENT_CASTS(CSniperPointGOC);

  CSniperPointGOC(SGOComponentInfo& info);
  ~CSniperPointGOC() override;
  EGOComponentType GetComponentType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void SetFunctorsActive(CStateManager& mgr, bool b);
  bool TryReserve(CStateManager& mgr, const CEntityGOC& entity) override;
  bool IsReserved() const override;
  bool IsReservedBy(TUniqueId id) const override;
  void Release(TUniqueId id) override;
  void DecrementDirectlyLinkingCreatures();
  // The game inlines these; the names are guesses.
  inline void IncrementDirectlyLinkingCreatures() { ++mDirectlyLinkingCreatures; }
  inline int GetDirectlyLinkingCreatures() const { return mDirectlyLinkingCreatures; }
  inline TUniqueId GetReservedBy() const { return mReservedBy; }
  inline const CDataEnumBitField& GetFactions() const { return mFactions; }
  inline const SLdrSniperPoint& GetProperties() const { return Properties< SLdrSniperPoint >(); }
  void NotifyOwnerArrived(CStateManager& mgr);
  TUniqueId GetOwnerEntityId() const override;
  const SLdrAIPostCommonData& GetCommonData() const override;

private:
  TUniqueId mReservedBy;
  int mDirectlyLinkingCreatures;
  CDataEnumBitField mFactions;

public: // the lists of the objects name it
  rstl::intrusive_list_hook< CSniperPointGOC, 0, true > mLinkSniperPoint;
};
CHECK_SIZEOF(CSniperPointGOC, 0xc0);
