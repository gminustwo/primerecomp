#pragma once

#include "Kyoto/Math/CMatrix4f.hpp"
#include "types.h"

class CAABox2f;

namespace NRenderUtilMPT {
void TickRenderTimings();
float GetSecondsMod900();
void GetViewport(int& x, int& y, int& width, int& height);
int GetViewportWidth();
int GetViewportHeight();
// Of the whole screen, around its center or from a corner; the bounds are the result too. The names are guesses.
CMatrix4f BuildOrthoViewport(bool centered, float zNear, float zFar, CAABox2f& bounds);
} // namespace NRenderUtilMPT
