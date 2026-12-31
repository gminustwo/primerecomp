#include "MetroidPrime/NInputConverterMP1.hpp"

#include "Kyoto/Input/CFinalInput.hpp"
#include "MetroidPrime/CCommandFrame.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NControlMapper.hpp"

namespace NInputConverterMP1 {

static inline bool is_held(const CStateManager& mgr, const CFinalInput& input, int command) {
  return mgr.GetCommandFrame().GetDigitalHeldInput(
      NControlCommands::GetDataEnumValueForCommand(NControlCommands::ECommand(command)), input,
      CCommandFrame::kFM_Filtered);
}

static inline bool is_pressed(const CStateManager& mgr, const CFinalInput& input, int command) {
  return mgr.GetCommandFrame().GetDigitalPressedInput(
      NControlCommands::GetDataEnumValueForCommand(NControlCommands::ECommand(command)), input,
      CCommandFrame::kFM_Filtered);
}

// Up and down go before left and right.
NGuiUtils::SWidgetInput ConvertFinalInputToWidgetInput(const CStateManager& mgr, const CFinalInput& input) {
  const bool up = is_held(mgr, input, 0x6c) || is_held(mgr, input, NControlCommands::kC_MapCircleUp);
  const bool down = is_held(mgr, input, 0x6d) || is_held(mgr, input, NControlCommands::kC_MapCircleDown);
  bool left = false;
  bool right = false;
  if (!up && !down) {
    left = is_pressed(mgr, input, 0x6e) || is_held(mgr, input, NControlCommands::kC_MapCircleLeft);
    right = is_pressed(mgr, input, 0x6f) || is_held(mgr, input, NControlCommands::kC_MapCircleRight);
  }
  NGuiUtils::SWidgetInput result;
  result.mController = input.GetControllerIndex();
  result.mTime = input.GetDeltaTime();
  result.mUp = up;
  result.mDown = down;
  result.mLeft = left;
  result.mRight = right;
  result.mAccept = is_pressed(mgr, input, NControlCommands::kC_MenuAccept);
  result.mCancel = is_pressed(mgr, input, NControlCommands::kC_MenuCancel);
  return result;
}

} // namespace NInputConverterMP1
