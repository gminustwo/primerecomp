// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SComplexPropertyLoadEntry.hpp"

bool SLdrDeltaTimeModifier_MP1PlayerSpeed_return_true();
bool SLdrMP1CameraBehaviorData_return_true();
bool SLdrMetroidPrimeVulnerabilityCriteria_return_true();
bool SLdrPerformanceTestPathCameraMP1BehaviorData_return_true();
bool SLdrPlayerMorphBallStateMP1EventCriteria_return_true();
bool SLdrPlayerVisorMP1EventCriteria_return_true();
bool SLdrScanStateEventMP1EventCriteria_return_true();

bool workaround_deadcode_clangissueMP1() {
  bool result = SLdrMP1CameraBehaviorData_return_true();
  result &= SLdrPerformanceTestPathCameraMP1BehaviorData_return_true();
  result &= SLdrScanStateEventMP1EventCriteria_return_true();
  result &= SLdrPlayerVisorMP1EventCriteria_return_true();
  result &= SLdrPlayerMorphBallStateMP1EventCriteria_return_true();
  result &= SLdrDeltaTimeModifier_MP1PlayerSpeed_return_true();
  result &= SLdrMetroidPrimeVulnerabilityCriteria_return_true();
  return result;
}
