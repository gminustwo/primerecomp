#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IGameHintGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSampleBankHint.hpp"
#include "types.h"

// Gives a channel of the audio sampler a bank of samples.
class CSampleBankHintGOC : public IGameHintGOC {
public:
  COMPONENT_CASTS(CSampleBankHintGOC);

  CSampleBankHintGOC(SGOComponentInfo& info);
  ~CSampleBankHintGOC() override;
  EGOComponentType GetComponentType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  const SLdrGameHintData& GetHintData() const override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void SetVolume(CStateManager& mgr, float volume);
  void AddHint(CStateManager& mgr, TUniqueId sender);
  void RemoveHint(CStateManager& mgr, TUniqueId sender);

  // The game inlines these; the names are guesses.
  inline const CObjectId& GetBank() const { return mBank; }
  inline float GetVolume() const { return mVolume; }
  inline const SLdrSampleBankHint& GetData() const { return Properties< SLdrSampleBankHint >(); }

private:
  uint mChannel;
  CObjectId mBank;
  bool mRemoved; // guess: by RemoveHint, until AddHint brings it back
  float mVolume;
};
CHECK_SIZEOF(CSampleBankHintGOC, 0x80);
