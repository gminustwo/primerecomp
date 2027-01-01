#include "MetroidPrime/NCustomRenderMPT.hpp"

#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Graphics/CScopedDepthRangeResetter.hpp"
#include "Kyoto/Graphics/NReflectionProbeUtil.hpp"

namespace NCustomRender {

namespace {
// From near to far; the names are guesses.
const float skNearestNear = 0.0048828106f;
const float skNearestFar = 0.009765623f;
const float skNearNear = 0.009765623f;
const float skNearFar = 0.038671874f;
const float skMiddleNear = 0.038671874f;
const float skMiddleFar = 0.0390625f;
const float skWorldNear = 0.0390625f;
const float skWorldFar = 1.f;
} // namespace

void construct_depth_range_from_flags(CGraphicsDeviceContext& context,
                                      rstl::optional_object< CScopedDepthRangeResetter >& range,
                                      const CModelFlagsMPT& flags) {
  if (flags.GetOtherFlags().Has(kMF_DepthRangeNear)) {
    range.emplace(context, skNearNear, skNearFar);
  } else if (flags.GetOtherFlags().Has(kMF_DepthRangeWorld)) {
    range.emplace(context, skWorldNear, skWorldFar);
  } else if (flags.GetOtherFlags().Has(kMF_DepthRangeNearest)) {
    range.emplace(context, skNearestNear, skNearestFar);
  } else if (flags.GetOtherFlags().Has(kMF_DepthRangeMiddle)) {
    range.emplace(context, skMiddleNear, skMiddleFar);
  }
}

bool should_render_with_flags(const CModelFlagsMPT& flags) {
  return flags.ShouldRender() &&
         (!flags.GetOtherFlags().Has(kMF_DepthRangeNear) || !NReflectionProbeUtil::is_capturing());
}

bool should_instance_with_flags(const CModelFlagsMPT& flags) { return flags == CModelFlagsMPT::Normal(); }

} // namespace NCustomRender
