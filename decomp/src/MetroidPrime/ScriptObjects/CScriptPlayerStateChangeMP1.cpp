#include "MetroidPrime/ScriptObjects/CScriptPlayerStateChangeMP1.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/NControlMapper.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"

static bool sCommandDisabled = false;

// The GameCube game had all the commands to lock on here; which one this is, is a guess.
static const NControlCommands::ECommand skOrbitCommand = NControlCommands::ECommand(0x16);

CScriptPlayerStateChangeMP1::CScriptPlayerStateChangeMP1(const CEntityInfoMP1& info, int itemType,
                                                         int itemCount, int itemCapacity,
                                                         EControl control,
                                                         EControlCommandOption controlCommandOption)
: CEntityMP1(info)
, mItemType(itemType)
, mItemCount(itemCount)
, mItemCapacity(itemCapacity)
, mControl(control)
, mControlCommandOption(controlCommandOption) {}

void CScriptPlayerStateChangeMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender,
                                                  CStateManager& mgr) {
  if (msg == kSM_SetToZero && GetActive()) {
    CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    logic.PlayerState()->AddPowerUp(CPlayerStateMP1::EItemType(mItemType), mItemCapacity);
    const int count = mItemCount;
    CPlayerStateMP1* state = logic.PlayerState();
    if (count < 0) {
      state->DecrPickUp(CPlayerStateMP1::EItemType(mItemType), -mItemCount);
    } else {
      state->IncrPickUp(CPlayerStateMP1::EItemType(mItemType), mItemCount);
    }
    if (mControlCommandOption != kCCO_Unfiltered && mControl == kC_Filtered) {
      if (mControlCommandOption == kCCO_Filtered) {
        if (sCommandDisabled) {
          sCommandDisabled = false;
          mgr.CommandFrame().DisableCommandStopNextFrame(
              NControlCommands::GetDataEnumValueForCommand(skOrbitCommand));
        }
      } else if (!sCommandDisabled) {
        sCommandDisabled = true;
        mgr.CommandFrame().DisableCommandStartNextFrame(
            NControlCommands::GetDataEnumValueForCommand(skOrbitCommand));
      }
    }
  }
  CEntityMP1::AcceptScriptMsg(msg, sender, mgr);
}
