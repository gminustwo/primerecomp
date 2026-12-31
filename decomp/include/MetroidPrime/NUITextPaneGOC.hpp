#pragma once

namespace NUITextPaneGOC {

// Where a text pane takes its text from. The names of the values are guesses; that there are 15 is shown by the table of
// the component's interface types and by its switch.
enum ETextPaneSourceType {
  kTPST_None,
  kTPST_InventoryItem,
  kTPST_Counter,
  kTPST_ListText,
  kTPST_ListValue,
  kTPST_ListSize,
  kTPST_EnvironmentVar,
  kTPST_TimerMilliseconds, // of the second
  kTPST_TimerTotalSeconds,
  kTPST_TimerSeconds, // of the minute
  kTPST_TimerTotalMilliseconds,
  kTPST_TimerMinutes, // of the hour
  kTPST_TimerTotalMinutes,
  kTPST_TimerHours,
  kTPST_RealNumber
};

} // namespace NUITextPaneGOC
