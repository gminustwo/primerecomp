#pragma once

#include "rstl/optional_object.hpp"
#include "types.h"

class CGraphicsDeviceContext;
class CModelFlagsMPT;
class CScopedDepthRangeResetter;

namespace NCustomRender {

// What is drawn in front of everything else, or behind it, has a part of the depth buffer for itself.
void construct_depth_range_from_flags(CGraphicsDeviceContext& context,
                                      rstl::optional_object< CScopedDepthRangeResetter >& range,
                                      const CModelFlagsMPT& flags);
bool should_render_with_flags(const CModelFlagsMPT& flags);
bool should_instance_with_flags(const CModelFlagsMPT& flags);

} // namespace NCustomRender
