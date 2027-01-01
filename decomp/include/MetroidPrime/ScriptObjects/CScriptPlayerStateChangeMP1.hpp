#pragma once

#include "MetroidPrime/CEntityMP1.hpp"
#include "types.h"

// Gives or takes one of the player's items, or keeps a command from working.
class CScriptPlayerStateChangeMP1 : public CEntityMP1 {
public:
  enum EControl { kC_Unfiltered, kC_Filtered };
  enum EControlCommandOption { kCCO_Unfiltered, kCCO_Filtered };

  CScriptPlayerStateChangeMP1(const CEntityInfoMP1& info, int itemType, int itemCount,
                              int itemCapacity, EControl control,
                              EControlCommandOption controlCommandOption);
  ~CScriptPlayerStateChangeMP1() override = default;

  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;

private:
  int mItemType;
  int mItemCount;
  int mItemCapacity;
  EControl mControl;
  EControlCommandOption mControlCommandOption;
};
CHECK_SIZEOF(CScriptPlayerStateChangeMP1, 0x30);
