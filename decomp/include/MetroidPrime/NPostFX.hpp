#pragma once

#include "rstl/optional_object.hpp"
#include "types.h"

class CColorGradeData;
class CScene;
class CTonemapContextSceneNode;
struct SBloomData;
struct SChromaticAberrationParams;
struct SHeatDistortionData;
struct STonemapParams;

// What the scene's context nodes say about the effects on the finished picture; null when there is none.
namespace NPostFX {
const SBloomData* get_bloom_data(const CScene& scene, ushort list);
const SHeatDistortionData* get_heat_distortion_data(const CScene& scene, ushort list,
                                                    rstl::optional_object< uchar, true > group);
CTonemapContextSceneNode* tonemap_node(CScene& scene, ushort list);
const CTonemapContextSceneNode* get_tonemap_node(const CScene& scene, ushort list);
const STonemapParams* get_tonemap_data(const CTonemapContextSceneNode* node);
const STonemapParams* get_tonemap_data(const CScene& scene, ushort list);
CColorGradeData get_color_grade_data(const CScene& scene, ushort list);
const SChromaticAberrationParams* get_chromatic_aberration_data(const CScene& scene, ushort list);
} // namespace NPostFX
