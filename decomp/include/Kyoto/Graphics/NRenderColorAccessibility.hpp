#pragma once

#include "types.h"

namespace NRenderColorAccessibility {
enum EColorBlindRenderState { kCBR_Off, kCBR_On }; // the names are guesses, like the next two enums'
enum EColorBlindRenderMode { kCRM_Always, kCRM_IfColorBlind };
enum EFrameBufferTarget { kFBT_Bound, kFBT_Main, kFBT_Content };

void set_color_blind_render_state(EColorBlindRenderState state);
bool is_color_blind_render_active();
// Changes the colors of what has been drawn so far.
void apply_color_blind_lut(EColorBlindRenderMode mode, EFrameBufferTarget target);

// Whether the colors are changed for people who see fewer of them, for as long as it lives.
class CScopedColorBlindRenderState {
public:
  explicit CScopedColorBlindRenderState(EColorBlindRenderState state);
  ~CScopedColorBlindRenderState();

private:
  EColorBlindRenderState mPrevious;
};
} // namespace NRenderColorAccessibility
