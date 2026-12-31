#pragma once

#include "types.h"

class CInputStream;
class COutputStream;

// What the old game kept on its memory card for all its saves.
class CSystemStateMP1 {
public:
  enum EAutoMapperPaneMode { kAMPM_Both, kAMPM_OnlyInstructions, kAMPM_None }; // the names are guesses

  CSystemStateMP1();
  CSystemStateMP1(CInputStream& in);
  void PutTo(COutputStream& out) const;

  bool AreFreezeInstructionsStillEnabledFirstPerson() const;
  void IncNumFreezeInstructionsPrintedFirstPerson();
  bool AreFreezeInstructionsStillEnabledMorphBall() const;
  void IncNumFreezeInstructionsPrintedMorphBall();
  bool ArePowerBombPickupMessagesStillEnabled() const;
  void IncNumPowerBombPickupMessages();
  int GetPercentSlideShowScans() const;
  void SetPercentSlideShowScans(int percent);
  bool IsMetroidPrimeCompleted() const;
  bool IsHardModeCompleted() const;
  void SetIsMetroidPrimeCompleted(bool completed);
  void SetIsHardModeCompleted(bool completed);
  void SetIsAllPickupsFound(bool found);
  void SetAutoMapperPaneMode(EAutoMapperPaneMode mode);

  inline EAutoMapperPaneMode GetAutoMapperPaneMode() const { return mAutoMapperPaneMode; }
  inline bool IsAllPickupsFound() const { return mAllPickupsFound; }

private:
  EAutoMapperPaneMode mAutoMapperPaneMode;
  int mNumFreezeInstructionsFirstPerson;
  int mNumFreezeInstructionsMorphBall;
  int mNumPowerBombPickupMessages;
  int mPercentSlideShowScans;
  bool mMetroidPrimeCompleted : 1;
  bool mHardModeCompleted : 1;
  bool mAllPickupsFound : 1;
};
CHECK_SIZEOF(CSystemStateMP1, 0x18);
