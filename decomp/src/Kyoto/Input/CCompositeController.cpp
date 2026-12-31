#include "Kyoto/Input/CCompositeController.hpp"

#include "Kyoto/Input/CNXJoyCon_NPad.hpp"
#include "Kyoto/Input/CNXTouchScreen.hpp"
#include "rstl/new.hpp"

typedef rstl::reserved_vector< rstl::auto_ptr< IController >, 2 > TControllers;

static inline IController* FindController(const TControllers& controllers, int controller, int& ownController) {
  ownController = controller;
  for (int i = 0; i < 2; ++i) {
    if (ownController < controllers[i]->GetMaximumDeviceCount()) {
      return controllers[i].get();
    }
    ownController -= controllers[i]->GetMaximumDeviceCount();
  }
  ownController = 0;
  return nullptr;
}

CCompositeController::CCompositeController(const COsContext& context) : mControllers(2) {
  mControllers[kC_Gamepads] = rstl::auto_ptr< IController >(NEW CNXJoyCon_NPad(context));
  mControllers[kC_TouchScreen] = rstl::auto_ptr< IController >(NEW CNXTouchScreen());
}

bool CCompositeController::Initialize() {
  bool result = true;
  for (rstl::auto_ptr< IController >& controller : mControllers) {
    result = result && controller->Initialize();
  }
  return result;
}

void CCompositeController::Poll(float dt) {
  for (rstl::auto_ptr< IController >& controller : mControllers) {
    controller->Poll(dt);
  }
}

int CCompositeController::GetMaximumDeviceCount() const {
  int count = 0;
  for (const rstl::auto_ptr< IController >& controller : mControllers) {
    count += controller->GetMaximumDeviceCount();
  }
  return count;
}

const CControllerGamepadData& CCompositeController::GetGamepadData(int controller) const {
  int own;
  if (const IController* found = GetControllerForIndex(controller, own)) {
    return found->GetGamepadData(own);
  }
  return mNoData;
}

const IController* CCompositeController::GetControllerForIndex(int controller, int& ownController) const {
  return FindController(mControllers, controller, ownController);
}

void CCompositeController::SetGamepadData(const CControllerGamepadData& data, int controller) {
  int own;
  if (IController* found = ControllerForIndex(controller, own)) {
    found->SetGamepadData(data, own);
  }
}

IController* CCompositeController::ControllerForIndex(int controller, int& ownController) const {
  return FindController(mControllers, controller, ownController);
}

IController::EDeviceType CCompositeController::GetDeviceType(int controller) const {
  int own;
  if (const IController* found = GetControllerForIndex(controller, own)) {
    return found->GetDeviceType(own);
  }
  return kCT_None;
}

IController::EDeviceType CCompositeController::GetStableDeviceType(int controller) const {
  int own;
  if (const IController* found = GetControllerForIndex(controller, own)) {
    return found->GetStableDeviceType(own);
  }
  return kCT_None;
}

void CCompositeController::StopVibration(int controller) {
  int own;
  if (IController* found = ControllerForIndex(controller, own)) {
    found->StopVibration(own);
  }
}

void CCompositeController::UpdateVibration() {
  for (rstl::auto_ptr< IController >& controller : mControllers) {
    controller->UpdateVibration();
  }
}

void CCompositeController::AppendLRAStates(int controller, const NController::SLRAState& left,
                                           const NController::SLRAState& right) {
  int own;
  if (IController* found = ControllerForIndex(controller, own)) {
    found->AppendLRAStates(own, left, right);
  }
}

void CCompositeController::Vibrate(int controller, CVibration& vibration, EVibrationType type,
                                   TSignalR< void, const bool >& pauseSignal) {
  int own;
  if (IController* found = ControllerForIndex(controller, own)) {
    found->Vibrate(own, vibration, type, pauseSignal);
  }
}

void CCompositeController::SetVibrationMixModes(int controller, EVibrationMixMode first,
                                                EVibrationMixMode second) {
  int own;
  if (IController* found = ControllerForIndex(controller, own)) {
    found->SetVibrationMixModes(own, first, second);
  }
}

void CCompositeController::SetAllowConnection(int controller, bool allow) {
  int own;
  if (IController* found = ControllerForIndex(controller, own)) {
    found->SetAllowConnection(own, allow);
  }
}

void CCompositeController::ResetLeftCursor(int controller) {
  int own;
  if (IController* found = ControllerForIndex(controller, own)) {
    found->ResetLeftCursor(own);
  }
}

void CCompositeController::ResetRightCursor(int controller) {
  int own;
  if (IController* found = ControllerForIndex(controller, own)) {
    found->ResetRightCursor(own);
  }
}

bool CCompositeController::CheckForInput(int controller) const {
  int own;
  if (const IController* found = GetControllerForIndex(controller, own)) {
    return found->CheckForInput(own);
  }
  return false;
}

bool CCompositeController::CheckForButtonInput(int controller) const {
  int own;
  if (const IController* found = GetControllerForIndex(controller, own)) {
    return found->CheckForButtonInput(own);
  }
  return false;
}

bool CCompositeController::IsUnknownDeviceType(int) const { return false; }

IController* CCompositeController::GetController(EController which) const {
  return uint(which) < 2 ? mControllers[which].get() : nullptr;
}

CCompositeController::~CCompositeController() {}
