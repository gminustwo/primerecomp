#pragma once

#include "Kyoto/Input/CControllerGamepadData.hpp"
#include "Kyoto/Input/NController.hpp"
#include "rstl/TSignal.hpp"
#include "types.h"

class COsContext;
class CVibration;

// All controllers of a kind; the number says which one.
class IController {
public:
  enum EVibrationType : int {};
  enum EVibrationMixMode : int { kVMM_Strongest, kVMM_StrongestPerBand, kVMM_Sum }; // guesses
  // The names of the values are guesses.
  enum EControllerType : int { kCT_Pad = 0, kCT_One = 1, kCT_Two = 2, kCT_Three = 3, kCT_None = 5 };
  typedef EControllerType EDeviceType;

  // What the axes go from and to: nothing reads them.
  static const float kZero;
  static const float kAbsoluteMinimum;
  static const float kAbsoluteMaximum;
  static const float kRelativeMinimum;
  static const float kRelativeMaximum;

  IController();
  virtual ~IController();
  // The console's controllers, or null when they don't start.
  static IController* Create(const COsContext& context);
  virtual bool Initialize() = 0; // whether it worked: a guess
  virtual void Poll(float dt) = 0;
  virtual int GetMaximumDeviceCount() const = 0;
  virtual const CControllerGamepadData& GetGamepadData(int controller) const = 0;
  virtual void SetGamepadData(const CControllerGamepadData& data, int controller) = 0;
  virtual EDeviceType GetDeviceType(int controller) const = 0;
  virtual EDeviceType GetStableDeviceType(int controller) const = 0;
  virtual void StopVibration(int controller) = 0;
  virtual void UpdateVibration() = 0;
  virtual void AppendLRAStates(int controller, const NController::SLRAState& left, const NController::SLRAState& right) = 0;
  // Whoever sends the signal pauses the vibration or lets it go on.
  virtual void Vibrate(int controller, CVibration& vibration, EVibrationType type,
                       TSignalR< void, const bool >& pauseSignal) = 0;
  virtual void SetVibrationMixModes(int controller, EVibrationMixMode first, EVibrationMixMode second) = 0;
  virtual void SetAllowConnection(int controller, bool allow) = 0;
  virtual void ResetLeftCursor(int controller) = 0;
  virtual void ResetRightCursor(int controller) = 0;
  virtual bool CheckForInput(int controller) const = 0; // the results of the last two are guesses
  virtual bool CheckForButtonInput(int controller) const = 0;
};
