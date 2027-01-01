#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialModes.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CColor4f;
class CGraphicsTextureToken;
struct SMaterialFunctionDesc;

// The material letters are drawn with.
namespace NMaterialFont {

typedef rstl::enum_bit_field< EFeatureFlag, uint, EFeatureFlag(6) > TFeatureFlags;

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_color_id();
EMaterialDataId get_texture_id();
EMaterialDataId get_flags_id();
EMaterialDataId get_outline_width_id();

rstl::single_ptr< CMaterialInstanceData >
build_font_instance(const TMaterialFlags& flags, const CColor4f& color, int outlineSize,
                    const TCachedToken< CGraphicsTextureToken >& texture, const TFeatureFlags& features);
rstl::single_ptr< CMaterialInstanceData >
build_font_instance(const TMaterialFlags& flags, const CColor4f& color, int outlineSize,
                    const rstl::ncrc_ptr< CGraphicsTextureToken >& texture, const TFeatureFlags& features);

} // namespace NMaterialFont
