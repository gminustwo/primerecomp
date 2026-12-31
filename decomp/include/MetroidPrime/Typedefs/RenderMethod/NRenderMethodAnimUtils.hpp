#pragma once

#include "Kyoto/Graphics/CModelSceneNodeCreateData.hpp"

class CModelRenderState;
struct SLdrRenderAnimatedModelFlags;
struct SLdrRenderAnimatedModelSort;

// Shared by the two render methods with animated characters.
namespace NRenderMethodAnimUtils {
NModelSceneNode::TFlags build_create_data_flags(const SLdrRenderAnimatedModelFlags& flags,
                                                const SLdrRenderAnimatedModelSort& sort, bool x3);
void setup_model_state_flags_from_scripting(CModelRenderState& state, const SLdrRenderAnimatedModelFlags& flags,
                                            const SLdrRenderAnimatedModelSort& sort);
} // namespace NRenderMethodAnimUtils
