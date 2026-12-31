#pragma once

#include "Kyoto/CDataEnumValue.hpp"
#include "MetroidPrime/CConditionalTest.hpp"
#include "rstl/pair.hpp"
#include "rstl/vector.hpp"

// The pickups that can come when the tests pass, with their probabilities.
struct SPickupLogic {
  SPickupLogic();
  SPickupLogic(rstl::vector< CConditionalTest > tests,
               rstl::vector< rstl::pair< CDataEnumValue, float > > probabilities);

  rstl::vector< CConditionalTest > mTests;
  rstl::vector< rstl::pair< CDataEnumValue, float > > mProbabilities;
};
CHECK_SIZEOF(SPickupLogic, 0x20);
