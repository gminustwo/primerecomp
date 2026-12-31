#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/Input/NController.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CObjectId;
class CVibrationData;
class CVibrationHelper;
class IObjectStore;

// A vibration and what plays it.
class CVibration {
public:
  CVibration(IObjectStore& store, const CObjectId& id, const CObjectId& areaId);
  ~CVibration();

  static rstl::single_ptr< CVibration > Create(IObjectStore& store, const CObjectId& id, const CObjectId& areaId);

  void SetPaused(bool paused);
  void SetModulation(const NController::SLRAState& left, const NController::SLRAState& right);
  bool GetIsPlaying() const;
  float GetCurrentTime() const;
  float GetDuration() const;
  CVibrationHelper* VibrationHelper(); // whether pointer or reference is a guess

private:
  TLockedToken< CVibrationData > mData;
  rstl::single_ptr< CVibrationHelper > mHelper;
};
CHECK_SIZEOF(CVibration, 0x20);
