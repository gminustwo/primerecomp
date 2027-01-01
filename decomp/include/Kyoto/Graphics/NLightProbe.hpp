#pragma once

#include "Kyoto/Graphics/CSHProbe.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "types.h"

class CInputStream;
class CMatrix3f;
class COutputStream;
class CShaderDefines;
class CTransform4f;

// The light that reaches a point from all around, in one of three forms. What the game stores is
// the nonlinear one, which it calls just "the probe".
namespace NLightProbe {

// The names of the values are guesses, as are all fields' names below.
enum EProbeMode { kPM_SH4 = 1, kPM_Nonlinear = 2, kPM_SH9 = 3 };

// Which coefficients a layer of a probe texture holds.
enum EProbeSH4GPUTextureLayer { kPSH4_Ambient, kPSH4_X, kPSH4_Y, kPSH4_Z };
enum EProbeNonlinearGPUTextureLayer {
  kPNL_Ambient,
  kPNL_Range,
  kPNL_Exponent,
  kPNL_RedDirection,
  kPNL_GreenDirection,
  kPNL_BlueDirection
};
enum EProbeSH9GPUTextureLayer {
  kPSH9_Ambient,
  kPSH9_LinearRed,
  kPSH9_LinearGreen,
  kPSH9_LinearBlue,
  kPSH9_QuadraticRed,
  kPSH9_QuadraticGreen,
  kPSH9_QuadraticBlue
};

// Harmonics of four numbers as the shaders want them: a register for each color.
struct SProbeSH4GPU {
  CVector4f mRed;
  CVector4f mGreen;
  CVector4f mBlue;
};
CHECK_SIZEOF(SProbeSH4GPU, 0x30);

// Each color has one direction it mostly comes from, and rises towards it by a power.
struct SProbeNonlinear {
  CVector3f mAmbient; // the middle between the darkest and the brightest side
  CVector3f mRange;   // from there to either
  CVector3f mExponent;
  CVector3f mRedDirection;
  CVector3f mGreenDirection;
  CVector3f mBlueDirection;
};
CHECK_SIZEOF(SProbeNonlinear, 0x48);

struct SProbeNonlinearGPU {
  CVector4f mAmbient;
  CVector4f mRange;
  CVector4f mRed; // a direction and the exponent
  CVector4f mGreen;
  CVector4f mBlue;
};
CHECK_SIZEOF(SProbeNonlinearGPU, 0x50);

struct SProbeSH9GPU {
  CVector4f mRed;
  CVector4f mGreen;
  CVector4f mBlue;
  CVector4f mQuadraticRed;
  CVector4f mQuadraticGreen;
  CVector4f mQuadraticBlue;
  CVector4f mLast; // the ninth number, of all colors
};
CHECK_SIZEOF(SProbeSH9GPU, 0x70);

typedef CSHProbe< CVector3f, 4 > CProbeSH4;
typedef CSHProbe< CVector3f, 9 > CProbeSH9;

// The functions that check something correct what isn't right, and return whether all was.
void write_probe_sh4_to_stream(COutputStream& out, const CProbeSH4& probe);
CProbeSH4 build_probe_sh4_from_stream(CInputStream& in);
CVector3f get_ambient_from_probe_sh4(const CProbeSH4& probe);
CVector3f evaluate_probe_sh4(const CProbeSH4& probe, const CVector3f& direction);
CProbeSH4 lerp_probe_sh4(const CProbeSH4& a, const CProbeSH4& b, float t);
bool ensure_numerically_valid(CProbeSH4& probe);
bool ensure_valid_for_probe_sh4_gpu(CProbeSH4& probe);
SProbeSH4GPU build_probe_sh4_gpu(const CProbeSH4& probe);
bool ensure_valid_for_probe_sh4_gpu_texture(CProbeSH4& probe);
void write_probe_sh4_gpu_raw_texture_layer(void* out, const CProbeSH4& probe,
                                           EProbeSH4GPUTextureLayer layer);
CVector3f get_ambient_from_probe_sh4(const SProbeSH4GPU& probe);

void write_probe_nonlinear_to_stream(COutputStream& out, const SProbeNonlinear& probe);
SProbeNonlinear build_probe_nonlinear_from_stream(CInputStream& in);
SProbeNonlinear& operator+=(SProbeNonlinear& a, const SProbeNonlinear& b);
SProbeNonlinear& operator*=(SProbeNonlinear& probe, float scale);
SProbeNonlinear build_probe_nonlinear_from_probe_sh4(const CProbeSH4& probe);
CVector3f get_ambient_from_probe_nonlinear(const SProbeNonlinear& probe);
bool close_enough_nonlinear(const SProbeNonlinear& a, const SProbeNonlinear& b, float epsilon);
CVector3f evaluate_probe_nonlinear(const SProbeNonlinear& probe, const CVector3f& direction);
SProbeNonlinear lerp_probe_nonlinear(const SProbeNonlinear& a, const SProbeNonlinear& b, float t);
bool ensure_numerically_valid(SProbeNonlinear& probe);
bool ensure_valid_for_probe_nonlinear_gpu(SProbeNonlinear& probe);
SProbeNonlinearGPU build_probe_nonlinear_gpu(const SProbeNonlinear& probe);
bool ensure_valid_for_probe_nonlinear_gpu_texture(SProbeNonlinear& probe);
void write_probe_nonlinear_gpu_raw_texture_layer(void* out, const SProbeNonlinear& probe,
                                                 EProbeNonlinearGPUTextureLayer layer);
CVector3f get_ambient_from_probe_nonlinear(const SProbeNonlinearGPU& probe);

void write_probe_sh9_to_stream(COutputStream& out, const CProbeSH9& probe);
CProbeSH9 build_probe_sh9_from_stream(CInputStream& in);
CVector3f get_ambient_from_probe_sh9(const CProbeSH9& probe);
CVector3f evaluate_probe_sh9(const CProbeSH9& probe, const CVector3f& direction);
CProbeSH9 lerp_probe_sh9(const CProbeSH9& a, const CProbeSH9& b, float t);
bool ensure_numerically_valid(CProbeSH9& probe);
bool ensure_valid_for_probe_sh9_gpu(CProbeSH9& probe);
SProbeSH9GPU build_probe_sh9_gpu(const CProbeSH9& probe);
bool ensure_valid_for_probe_sh9_gpu_texture(CProbeSH9& probe);
void write_probe_sh9_gpu_raw_texture_layer(void* out, const CProbeSH9& probe,
                                           EProbeSH9GPUTextureLayer layer);
CVector3f get_ambient_from_probe_sh9(const SProbeSH9GPU& probe);

void add_probe_mode_shader_defines(CShaderDefines& defines);

// The same for the form in use. Light is gathered in harmonics of four numbers.
SProbeNonlinear build_probe_from_accumulator(const CProbeSH4& accumulator);
CVector3f get_ambient_from_probe(const SProbeNonlinear& probe);
CVector3f get_ambient_from_probe(const SProbeNonlinearGPU& probe);
void scale_probe_intensity(SProbeNonlinear& probe, float scale);
void probe_accumulate_radiance(CProbeSH4& accumulator, const CVector3f& direction,
                               const CVector3f& radiance);
CVector3f evaluate_probe(const SProbeNonlinear& probe, const CVector3f& direction);
CMatrix3f build_world_to_view_probe_rotation(const CTransform4f& view);
void rotate_probe(SProbeNonlinear& probe, const CMatrix3f& rotation);
SProbeNonlinear lerp_probe(const SProbeNonlinear& a, const SProbeNonlinear& b, float t);
SProbeNonlinearGPU build_probe_gpu(const SProbeNonlinear& probe);
void write_probe_gpu_raw_texture_layer(void* out, const SProbeNonlinear& probe,
                                       EProbeNonlinearGPUTextureLayer layer);

} // namespace NLightProbe

bool close_enough(const NLightProbe::SProbeNonlinear& a, const NLightProbe::SProbeNonlinear& b,
                  float epsilon);
