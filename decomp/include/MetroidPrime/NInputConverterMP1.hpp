#pragma once

#include "GuiSys/NGuiUtils.hpp"

class CFinalInput;
class CStateManager;

namespace NInputConverterMP1 {
NGuiUtils::SWidgetInput ConvertFinalInputToWidgetInput(const CStateManager& mgr,
                                                       const CFinalInput& input);
} // namespace NInputConverterMP1
