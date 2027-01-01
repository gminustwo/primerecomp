#include "GuiSys/CGuiAutoRepeatData.hpp"

CGuiAutoRepeatData::CGuiAutoRepeatData() : mTimer(0.0f) {}

bool CGuiAutoRepeatData::Update(float dt, bool pressed) {
  if (mTimer == 0.0f) {
    if (pressed) {
      mTimer = 0.6f;
      return true;
    }
    return false;
  }
  if (!pressed) {
    mTimer = 0.0f;
    return false;
  }
  mTimer -= dt;
  if (mTimer <= 0.0f) {
    mTimer = 0.05f;
    return true;
  }
  return false;
}
