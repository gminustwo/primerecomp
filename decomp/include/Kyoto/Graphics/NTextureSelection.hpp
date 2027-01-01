#pragma once

#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "types.h"

// Which part of a texture: a side of a cube, or all of it.
enum ETextureSelection : signed char {
  kTSel_CubeFace0,
  kTSel_CubeFace1,
  kTSel_CubeFace2,
  kTSel_CubeFace3,
  kTSel_CubeFace4,
  kTSel_CubeFace5,
  kTSel_All // the name is a guess
};

namespace NTextureType {
bool is_array_texture_type(ETextureType type);
bool is_cube_texture_type(ETextureType type);
bool is_msaa_texture_type(ETextureType type);
} // namespace NTextureType

namespace NTextureSelection {
bool is_cube_face_selection(ETextureSelection selection);
int get_cube_face_index(ETextureSelection selection);
uint get_slice_index(ETextureType type, uint item, ETextureSelection selection);
} // namespace NTextureSelection
