#pragma once

#include "Kyoto/Input/IController.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/reserved_vector.hpp"

class COsContext;

// All of the console's controllers behind one list of numbers: the gamepads, then the touch screen.
class CCompositeController : public IController {
public:
  enum EController { kC_Gamepads, kC_TouchScreen }; // the names of the values are guesses

  explicit CCompositeController(const COsContext& context);
  ~CCompositeController() override;
  // Whether the last one said so.
  bool Initialize() override;
  void Poll(float dt) override;
  int GetMaximumDeviceCount() const override;
  const CControllerGamepadData& GetGamepadData(int controller) const override;
  void SetGamepadData(const CControllerGamepadData& data, int controller) override;
  EDeviceType GetDeviceType(int controller) const override;
  EDeviceType GetStableDeviceType(int controller) const override;
  void StopVibration(int controller) override;
  void UpdateVibration() override;
  void AppendLRAStates(int controller, const NController::SLRAState& left,
                       const NController::SLRAState& right) override;
  void Vibrate(int controller, CVibration& vibration, EVibrationType type,
               TSignalR< void, const bool >& pauseSignal) override;
  void SetVibrationMixModes(int controller, EVibrationMixMode first, EVibrationMixMode second) override;
  void SetAllowConnection(int controller, bool allow) override;
  void ResetLeftCursor(int controller) override;
  void ResetRightCursor(int controller) override;
  bool CheckForInput(int controller) const override;
  bool CheckForButtonInput(int controller) const override;

  // The one that has the number, and its own number for it. Null and 0 when none has.
  const IController* GetControllerForIndex(int controller, int& ownController) const;
  IController* ControllerForIndex(int controller, int& ownController) const;
  bool IsUnknownDeviceType(int controller) const;
  IController* GetController(EController which) const;

private:
  rstl::reserved_vector< rstl::auto_ptr< IController >, 2 > mControllers;
  CControllerGamepadData mNoData;
};
CHECK_SIZEOF(CCompositeController, 0x3a0);
