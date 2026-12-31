#include "MetroidPrime/SPickupLogic.hpp"

SPickupLogic::SPickupLogic() {}

SPickupLogic::SPickupLogic(rstl::vector< CConditionalTest > tests,
                           rstl::vector< rstl::pair< CDataEnumValue, float > > probabilities)
: mTests(tests), mProbabilities(probabilities) {}
