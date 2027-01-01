#include "MetroidPrime/NRenderUtilMPT.hpp"

#include "Kyoto/Basics/COsContext.hpp"
#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Graphics/SProjectionState.hpp"
#include "Kyoto/Math/CAABox2f.hpp"
#include "Reprimed.hpp"

namespace NRenderUtilMPT {

struct SRenderTimings {
  uint mFrame; // of the last 15 minutes
  float mSeconds;
};
static SRenderTimings sTimings;
} // namespace NRenderUtilMPT
PORT_TABLE(render_timings, NRenderUtilMPT::sTimings)
namespace NRenderUtilMPT {

CMatrix4f BuildOrthoViewport(bool centered, float zNear, float zFar, CAABox2f& bounds) {
  const int width = COsContext::GetScreenWidth();
  const int halfWidth = width / 2;
  const int height = COsContext::GetScreenHeight();
  const int halfHeight = height / 2;
  const float left = centered ? float(-halfWidth) : 0.f;
  const float bottom = centered ? float(-halfHeight) : 0.f;
  const float right = float(centered ? halfWidth : width);
  const float top = float(centered ? halfHeight : height);
  bounds = CAABox2f(left, bottom, right, top);
  return CGraphicsMath::BuildProjectionMatrix(
      SProjectionState::BuildOrthographic(right, left, bottom, top, zNear, zFar));
}

void TickRenderTimings() {
  sTimings.mFrame = (sTimings.mFrame + 1) % (900 * 60);
  sTimings.mSeconds = float(sTimings.mFrame) / 60.f;
}

float GetSecondsMod900() { return sTimings.mSeconds; }

void GetViewport(int& x, int& y, int& width, int& height) {
  x = 0;
  y = 0;
  height = GetViewportHeight();
  width = GetViewportWidth();
}

int GetViewportHeight() { return COsContext::GetScreenHeight(); }

int GetViewportWidth() { return COsContext::GetScreenWidth(); }

} // namespace NRenderUtilMPT
