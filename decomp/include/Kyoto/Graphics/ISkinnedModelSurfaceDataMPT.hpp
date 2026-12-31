#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "Kyoto/Math/CVector4i.hpp"
#include "types.h"

class CAnimRenderDataRef;
class CRandom16;
class CTransform4f;
class CUnitVector3f;

// A triangle of a model's surface, wherever the animation takes it. The names of the fields are guesses.
struct SModelSurfaceDataMPT {
  inline SModelSurfaceDataMPT() : mWeights{}, mBones{}, mPositions{} {}

  CVector4f mWeights[3];
  CVector4i mBones[3];
  CVector3f mPositions[3];
};
CHECK_SIZEOF(SModelSurfaceDataMPT, 0x84);

struct SModelSurfaceSampleMPT {
  inline SModelSurfaceSampleMPT() : mPosition(CVector3f::skZeroVector), mNormal(CVector3f::skZeroVector) {}

  CVector3f mPosition;
  CVector3f mNormal;
};
CHECK_SIZEOF(SModelSurfaceSampleMPT, 0x18);

// Gives places on an animated model's surface.
class ISkinnedModelSurfaceDataMPT {
public:
  virtual ~ISkinnedModelSurfaceDataMPT() {}
  virtual bool IsReady() const = 0;
  virtual CVector3f GetNextTriangleCentroidLocalSpace(const CAnimRenderDataRef& renderData) = 0;
  virtual CVector3f GetNextTriangleCentroidWorldSpace(const CAnimRenderDataRef& renderData,
                                                      const CTransform4f& xf) = 0;
  virtual CVector3f GetNextVertexPositionLocalSpace(const CAnimRenderDataRef& renderData) = 0;
  virtual CVector3f GetNextVertexPositionWorldSpace(const CAnimRenderDataRef& renderData,
                                                    const CTransform4f& xf) = 0;
  virtual void GetNextSurfaceSample(CRandom16& random, const CAnimRenderDataRef& renderData,
                                    const CTransform4f& xf, SModelSurfaceSampleMPT& sample) = 0;
  // Tries so many places, for one that faces the direction.
  virtual bool GetNextSurfaceSampleTowardDirection(int tries, const CUnitVector3f& dir, float minDot,
                                                   CRandom16& random,
                                                   const CAnimRenderDataRef& renderData,
                                                   const CTransform4f& xf,
                                                   SModelSurfaceSampleMPT& sample) = 0;
  virtual void GetNextSurfaceData(SModelSurfaceDataMPT& data) = 0;
  virtual bool GetNextSurfaceDataTowardDirection(int tries, const CUnitVector3f& dir, float minDot,
                                                 const CAnimRenderDataRef& renderData,
                                                 const CTransform4f& xf,
                                                 SModelSurfaceDataMPT& data) = 0;
  virtual void GetAnimatedSurfaceSample(const SModelSurfaceDataMPT& data, CRandom16& random,
                                        const CAnimRenderDataRef& renderData,
                                        SModelSurfaceSampleMPT& sample) = 0;
};
