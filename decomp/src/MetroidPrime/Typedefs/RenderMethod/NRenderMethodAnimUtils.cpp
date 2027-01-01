#include "MetroidPrime/Typedefs/RenderMethod/NRenderMethodAnimUtils.hpp"

#include "Kyoto/Graphics/CModelRenderState.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRenderAnimatedModelFlags.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRenderAnimatedModelSort.hpp"

namespace NRenderMethodAnimUtils {
NModelSceneNode::TFlags build_create_data_flags(const SLdrRenderAnimatedModelFlags& flags,
                                                const SLdrRenderAnimatedModelSort& sort, bool x3) {
  const uint type = uint(sort.mWaterSortType);
  return NModelSceneNode::TFlags(ushort((type == 1) | (type == 2) << 1 | x3 << 3 | flags.x1_ << 4 | flags.x2_ << 5 |
                                        flags.x3_ << 6 | flags.x4_ << 7 | flags.x5_ << 8 | flags.x6_ << 9));
}

void setup_model_state_flags_from_scripting(CModelRenderState& state, const SLdrRenderAnimatedModelFlags& flags,
                                            const SLdrRenderAnimatedModelSort& sort) {
  state.mOverrides = (state.mOverrides & ~0x100u) | uint(sort.x8_) << 8;
}
} // namespace NRenderMethodAnimUtils
