#pragma once

#include "Kyoto/Text/CStringTableMPT.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/HUD/CHUDMemoParmsMP1.hpp"
#include "types.h"

// Shows a message on the head-up display, or stops the game to show it.
class CScriptHUDMemoMP1 : public CEntityMP1 {
public:
  // kDT_ExtrasUnlocked is a guess: it has the sound for it.
  enum EDisplayType { kDT_StatusMessage, kDT_MessageBox, kDT_ExtrasUnlocked };

  CScriptHUDMemoMP1(const CEntityInfoMP1& info, const CHUDMemoParmsMP1& parms,
                    EDisplayType displayType, uint message);
  ~CScriptHUDMemoMP1() override;

  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;

private:
  CHUDMemoParmsMP1 mParms;
  EDisplayType mDisplayType;
  CStringTableMPT mStringTable;
  bool mShown; // guess: only ever set here

  friend struct SScriptHUDMemoMP1Layout;
};
CHECK_SIZEOF(CScriptHUDMemoMP1, 0x58);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SScriptHUDMemoMP1Layout {
  CHECK_OFFSETOF(CScriptHUDMemoMP1, mParms, 0x1c);
  CHECK_OFFSETOF(CScriptHUDMemoMP1, mStringTable, 0x38);
  CHECK_OFFSETOF(CScriptHUDMemoMP1, mShown, 0x50);
};
#pragma clang diagnostic pop
