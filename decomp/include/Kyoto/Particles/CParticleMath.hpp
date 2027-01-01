#pragma once

#include "Kyoto/Math/CColor4f16.hpp"
#include "Kyoto/Math/CColor4i.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "types.h"

class CMatrix3f;

// Math that only the particles use.
namespace CParticleMath {
CTransform4f CreateTransformFromEulerAnglesDeg_ZYX(const CVector3f& angles);
CQuaternion CreateQuaternionFromEulerAnglesDeg_XYZ(const CVector3f& angles);

CColor4i ColorModulate(const CColor4i& a, const CColor4i& b);
CColor4i ColorModulate2x(const CColor4i& a, const CColor4i& b);
CColor4f16 ColorModulate2x(const CColor4f16& a, const CColor4f16& b);
CColor4i ColorLerp(const CColor4i& a, const CColor4i& b, float t);

// Rows are given by their place in the matrix, in floats. False if they're parallel.
bool CrossIntoMatrixRow(CMatrix3f* matrix, int row1, int row2, int toRow);

// Layers of noise, each with twice the scale of the one before and weaker by `persistence`.
float PerlinNoiseOctave3d(float x, float y, float z, float scale, int octaves, float persistence);
float PerlinNoiseOctave2dSliceXY(float x, float y, float scale, int octaves, float persistence);
float PerlinNoiseOctave2dSliceXZ(float x, float z, float scale, int octaves, float persistence);
float PerlinNoiseOctave2dSliceYZ(float y, float z, float scale, int octaves, float persistence);
CVector3f CurlNoise_PerlinOctave3d(float x, float y, float z, float scale, int octaves,
                                   float persistence, float step);
CVector2f CurlNoise_PerlinOctave2dSliceXY(float x, float y, float scale, int octaves,
                                          float persistence, float step);
CVector2f CurlNoise_PerlinOctave2dSliceXZ(float x, float z, float scale, int octaves,
                                          float persistence, float step);
CVector2f CurlNoise_PerlinOctave2dSliceYZ(float y, float z, float scale, int octaves,
                                          float persistence, float step);
} // namespace CParticleMath
