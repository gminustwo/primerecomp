#include "Kyoto/Input/NController.hpp"

#include "Kyoto/Math/CMath.hpp"

#include "libm.h"

static const float skTwoPi = 6.2831855f;
static const float skHalfPi = 1.5707964f;

CVector2f NController::ApplyDeadZoneToStick(CVector2f stick, float inner, float outer, float edge, CAbsAngle deadAngle,
                                            CRelAngle turn) {
  const float magnitude = stick.Magnitude();
  if (magnitude <= inner || magnitude <= 0.f) {
    return CVector2f(0.f, 0.f);
  }
  stick /= magnitude;
  float radians = float(acos(double(CMath::Clamp(-1.f, stick.GetX(), 1.f))));
  if (stick.GetY() < 0.f) {
    radians = skTwoPi - radians;
  }
  const CAbsAngle angle = CAbsAngle::FromRadians(radians);
  const float dead = deadAngle.AsRadians();
  if (!(__builtin_fabsf(dead) < 0.00001f)) {
    // Near an axis it is the axis; the rest of the quarter is stretched to fill it.
    const float turned = CAbsAngle::FromRadians(angle.AsRadians() - turn.AsRadians()).AsRadians();
    const float quarters = turned * (2.f / 3.1415927f);
    const float rest = CAbsAngle::FromRadians(turned - float(int(quarters)) * skHalfPi).AsRadians();
    const float part = CMath::Clamp(0.f, (rest - dead) / (skHalfPi - (dead + dead)), 1.f);
    const float now = CAbsAngle::FromRadians((__builtin_floorf(quarters) + part) * skHalfPi).AsRadians();
    stick = CVector2f(cosf(now), sinf(now));
  }
  if (!(__builtin_fabsf(outer - edge) < 0.00001f)) {
    // The edge is nearer between the axes.
    const float around = angle.AsRadians();
    const float rest =
        CAbsAngle::FromRadians(around - float(int(around * (2.f / 3.1415927f))) * skHalfPi).AsRadians();
    const float part = CMath::Clamp(0.f, (rest - dead) / (skHalfPi - (dead + dead)), 1.f);
    const float fromMiddle = __builtin_fabsf(0.5f - part);
    outer = edge + (outer - edge) * (fromMiddle + fromMiddle);
  }
  const float scale = CMath::Clamp(0.f, (magnitude - inner) / (outer - inner), 1.f);
  return stick * scale;
}
