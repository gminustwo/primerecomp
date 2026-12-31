#pragma once

// One for each NActorMovement::EContext. The game's data has none of them: only a function that reads one is left.
struct SLdrMovementContextFlags {
  bool mContexts[6];
};
