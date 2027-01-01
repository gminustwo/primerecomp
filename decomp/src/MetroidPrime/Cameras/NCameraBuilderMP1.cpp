#include "MetroidPrime/Cameras/NCameraBuilderMP1.hpp"

#include "MetroidPrime/Cameras/Behaviors/CMP1CameraBehavior.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMP1CameraBehaviorData.hpp"
#include "rstl/algorithm.hpp"

namespace NCameraBuilderMP1 {

const CCameraBehavior* get_behavior(const NCameraBuilder::TBehaviors& behaviors,
                                    NCameraData::ECameraBehaviorType type) {
  for (const rstl::ncrc_ptr< CCameraBehavior >& behavior : behaviors) {
    if (behavior->GetType() == type) {
      return behavior.get();
    }
  }
  return nullptr;
}

void CreateMP1CameraBehavior(const rstl::rc_ptr< SLdrICameraBehaviorData >& data,
                             NCameraBuilder::TBehaviors& out) {
  out.push_back(rstl::ncrc_ptr< CCameraBehavior >(
      NEW CMP1CameraBehavior(static_cast< const SLdrMP1CameraBehaviorData& >(*data))));
}

NCameraBuilder::SCameraBehaviorFactory sBehaviorFactories[] = {
    {ETypedefInterfaceType(0xcceddd28), CreateMP1CameraBehavior},
};
static const int skFactoryCount = sizeof(sBehaviorFactories) / sizeof(sBehaviorFactories[0]);
bool sIsBehaviorFactoriesSorted = false;

void RegisterLoaders() {
  if (!sIsBehaviorFactoriesSorted) {
    rstl::sort(sBehaviorFactories, sBehaviorFactories + skFactoryCount);
    sIsBehaviorFactoriesSorted = true;
  }
  NCameraBuilder::RegisterExtraFactories(sBehaviorFactories, skFactoryCount);
}

void UnregisterLoaders() { NCameraBuilder::UnregisterExtraFactories(sBehaviorFactories); }

} // namespace NCameraBuilderMP1
