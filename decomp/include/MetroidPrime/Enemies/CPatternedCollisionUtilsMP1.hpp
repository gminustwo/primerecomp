#pragma once

#include "types.h"

// Tables of the shapes that creatures put on their joints.
class CPatternedCollisionUtilsMP1 {
public:
  struct SSphereJointInfo {
    const char* name;
    float radius;
  };
  struct SAABoxJointInfo {
    const char* name;
    float x;
    float y;
    float z;
  };
  struct SOBBoxJointInfo {
    const char* from;
    const char* to;
    float x;
    float y;
    float z;
  };
};
