#pragma once

#include "Kyoto/Graphics/NColorAccessibilityProduction.hpp"
#include "types.h"

// Loads the table of colors for the mode the player asks for.
class CColorAccessibilityManager {
public:
  static void QueueColorBlindMode(NColorAccessibilityProduction::EColorBlindType type);
  static void RequestColorBlindMode(bool reset);
  static void ColorAccessibilityDataInitialized();

private:
  static bool sDataInitialized; // both names are guesses
  static NColorAccessibilityProduction::EColorBlindType sQueuedType;
};
