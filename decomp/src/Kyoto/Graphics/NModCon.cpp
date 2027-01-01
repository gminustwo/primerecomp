#include "Kyoto/Graphics/NModCon.hpp"

ushort NModCon::get_job_count_for_duty(EDuty duty) {
  switch (duty) {
  case kD_CheckVisibility:
  case kD_PickLodLevels:
  case kD_BinData:
  case kD_UpdateVisibleRefs:
    return 2;
  case kD_SetupInstancing:
  case kD_RememberVisible:
    return 1;
  default:
    return 0;
  }
}
