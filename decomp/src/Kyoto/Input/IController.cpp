#include "Kyoto/Input/IController.hpp"

#include "Kyoto/Input/CCompositeController.hpp"
#include "rstl/new.hpp"

const float IController::kZero = 0.f;
const float IController::kAbsoluteMinimum = -1.f;
const float IController::kAbsoluteMaximum = 1.f;
const float IController::kRelativeMinimum = -1.f;
const float IController::kRelativeMaximum = 1.f;

IController::IController() {}

IController::~IController() {}

IController* IController::Create(const COsContext& context) {
  IController* controller = NEW CCompositeController(context);
  if (!controller->Initialize()) {
    delete controller;
    return nullptr;
  }
  return controller;
}
