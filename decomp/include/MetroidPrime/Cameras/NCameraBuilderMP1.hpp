#pragma once

#include "MetroidPrime/Cameras/NCameraBuilder.hpp"

// Adds this game's own camera behavior to the engine's.
namespace NCameraBuilderMP1 {

const CCameraBehavior* get_behavior(const NCameraBuilder::TBehaviors& behaviors,
                                    NCameraData::ECameraBehaviorType type);
void CreateMP1CameraBehavior(const rstl::rc_ptr< SLdrICameraBehaviorData >& data,
                             NCameraBuilder::TBehaviors& out);
void RegisterLoaders();
void UnregisterLoaders();

} // namespace NCameraBuilderMP1
