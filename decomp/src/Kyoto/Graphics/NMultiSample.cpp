#include "Kyoto/Graphics/NMultiSample.hpp"

namespace NMultiSample {

uint multisample_value_to_sample_count(EMultiSample value) {
  switch (value) {
  case kMS_2:
    return 2;
  case kMS_4:
    return 4;
  case kMS_8:
    return 8;
  default:
    return 1;
  }
}

EMultiSample multisample_count_to_value(uint count) {
  switch (count) {
  case 2:
    return kMS_2;
  case 4:
    return kMS_4;
  case 8:
    return kMS_8;
  default:
    return kMS_1;
  }
}

} // namespace NMultiSample
