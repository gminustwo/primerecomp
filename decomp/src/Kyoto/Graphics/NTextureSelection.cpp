#include "Kyoto/Graphics/NTextureSelection.hpp"

bool NTextureType::is_array_texture_type(ETextureType type) {
  switch (type) {
  case kTT_1DArray:
  case kTT_2DArray:
  case kTT_2DMultiSampleArray:
  case kTT_CubeArray:
    return true;
  default:
    return false;
  }
}

bool NTextureType::is_cube_texture_type(ETextureType type) {
  return type == kTT_Cube || type == kTT_CubeArray;
}

bool NTextureType::is_msaa_texture_type(ETextureType type) {
  return type == kTT_2DMultiSample || type == kTT_2DMultiSampleArray;
}

bool NTextureSelection::is_cube_face_selection(ETextureSelection selection) {
  return selection >= kTSel_CubeFace0 && selection <= kTSel_CubeFace5;
}

int NTextureSelection::get_cube_face_index(ETextureSelection selection) {
  return is_cube_face_selection(selection) ? selection : 0;
}

uint NTextureSelection::get_slice_index(ETextureType type, uint item, ETextureSelection selection) {
  const uint sides = NTextureType::is_cube_texture_type(type) ? 6 : 1;
  return sides * item + get_cube_face_index(selection);
}
