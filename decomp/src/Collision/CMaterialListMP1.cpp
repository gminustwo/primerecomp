#include "Collision/CMaterialListMP1.hpp"

int CMaterialListMP1::BitPosition(ulong flags) {
  for (int i = 0; i < 32; ++i) {
    if ((uint(flags) & (1u << i)) != 0) {
      return i;
    }
  }
  return -1;
}
