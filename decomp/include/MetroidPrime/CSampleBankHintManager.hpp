#pragma once

#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/CGameHintManager.hpp"
#include "types.h"

class CSampleBankHintGOC;

// Which sample bank one channel of the audio sampler plays from.
class CSampleBankHintManager : public CGameHintManager {
public:
  CSampleBankHintManager(uint channel);
  CSampleBankHintManager();
  ~CSampleBankHintManager() override;
  bool UseHint(const CGameHint* hint, CStateManager& mgr) override;
  void OnNoHintsLeft(CStateManager& mgr, IGameHintGOC* last) override;
  bool CompareAndUseNewHint(const CGameHint* hint, CStateManager& mgr) override;
  void OnCurrentHintRemoved(IGameHintGOC* hint, CStateManager& mgr) override;
  void OnHintAdded(IGameHintGOC* hint, CStateManager& mgr) override;
  void OnHintRemoved(IGameHintGOC* hint, CStateManager& mgr) override;
  void OnHintInvalidated(CStateManager& mgr, TUniqueId id) override;

  void SetBank(const CObjectId& bank, const CObjectId& area);
  void SetBankVolume(float volume);
  void ClearBank();
  bool GetOverridingSampleBankHintActive(const CStateManager& mgr) const;
  const CSampleBankHintGOC* GetCurrentSampleBankHint(const CStateManager& mgr) const;

private:
  uint mChannel;
};
CHECK_SIZEOF(CSampleBankHintManager, 0x50);
