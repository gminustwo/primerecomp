#pragma once

namespace NCommonFunctors {

// What one of several functions says to who calls them one after the other. The values' names are guesses.
enum EUpdateResult : int {
  kUR_Continue,
  kUR_Done, // the rest aren't called
};

} // namespace NCommonFunctors
