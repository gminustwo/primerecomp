#pragma once

#include "Kyoto/Graphics/ISkinnedModelSurfaceDataMPT.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "Kyoto/Math/CVector4i.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CModelSurfaceMetaDataMPT;

namespace NModelSurfaceDataMPT {
enum EGenerationState : int { kGS_Off, kGS_On }; // the names are guesses

int get_max_triangles_per_set();
int get_max_triangle_sets();
void generate_probabilities_for_triangle_set(rstl::vector< float >& probabilities);
CVector3f generate_random_barycentric_coordinate(CRandom16& random);
CVector3f get_centroid_barycentric_coordinate();

extern uint sRandomSeed;
} // namespace NModelSurfaceDataMPT

// Some triangles of a model with bones, as they are before the bones move them. The names of the fields are guesses.
class CModelSurfaceDataTriangleSetMPT {
public:
  CModelSurfaceDataTriangleSetMPT();
  ~CModelSurfaceDataTriangleSetMPT();

  void AddTriangle(const CVector3f& position1, const CVector3f& position2, const CVector3f& position3,
                   const CVector3f& weights1, const CVector3f& weights2, const CVector3f& weights3,
                   const CVector4i& bones1, const CVector4i& bones2, const CVector4i& bones3);
  void Clear();
  int GetTriangleCount() const;
  bool IsValid() const; // as many as it has room for
  CVector3f GetAnimatedNormal(int triangle, const CAnimRenderDataRef& renderData) const;
  CVector3f GetAnimatedVertexPosition(int triangle, int vertex, const CAnimRenderDataRef& renderData) const;
  CVector3f GetAnimatedCentroidPosition(int triangle, const CAnimRenderDataRef& renderData) const;
  CVector3f GetAnimatedSurfacePosition(int triangle, CRandom16& random, const CAnimRenderDataRef& renderData) const;
  SModelSurfaceSampleMPT GetAnimatedSurfaceSample(int triangle, CRandom16& random,
                                                  const CAnimRenderDataRef& renderData, const CTransform4f& xf) const;
  void GetSurfaceData(int triangle, SModelSurfaceDataMPT& data);

private:
  inline int WrapTriangle(int triangle) const { return (triangle > 0 ? triangle : 0) % mNormals.size(); }

  rstl::vector< CVector3f > mNormals;
  rstl::vector< CVector3f > mPositions; // three for each triangle, like the next two
  rstl::vector< CVector4f > mWeights;
  rstl::vector< CVector4i > mBones;
};
CHECK_SIZEOF(CModelSurfaceDataTriangleSetMPT, 0x40);

// The names of the fields are guesses.
class CSkinnedModelSurfaceDataMPT : public ISkinnedModelSurfaceDataMPT {
public:
  typedef rstl::ncrc_ptr< CModelSurfaceDataTriangleSetMPT > TTriangleSet;

  CSkinnedModelSurfaceDataMPT(const rstl::rc_ptr< CModelSurfaceMetaDataMPT >& metaData);
  ~CSkinnedModelSurfaceDataMPT() override;

  const rstl::rc_ptr< CModelSurfaceMetaDataMPT >& GetMetaData() const;
  bool ShouldGenerateQueryData() const;
  void SwapTriangleSets(TTriangleSet& set); // takes a new one, gives back an old one
  void SetGenerationState(NModelSurfaceDataMPT::EGenerationState state);

  bool IsReady() const override;
  CVector3f GetNextTriangleCentroidLocalSpace(const CAnimRenderDataRef& renderData) override;
  CVector3f GetNextTriangleCentroidWorldSpace(const CAnimRenderDataRef& renderData, const CTransform4f& xf) override;
  CVector3f GetNextVertexPositionLocalSpace(const CAnimRenderDataRef& renderData) override;
  CVector3f GetNextVertexPositionWorldSpace(const CAnimRenderDataRef& renderData, const CTransform4f& xf) override;
  void GetNextSurfaceSample(CRandom16& random, const CAnimRenderDataRef& renderData, const CTransform4f& xf,
                            SModelSurfaceSampleMPT& sample) override;
  bool GetNextSurfaceSampleTowardDirection(int tries, const CUnitVector3f& dir, float minDot, CRandom16& random,
                                           const CAnimRenderDataRef& renderData, const CTransform4f& xf,
                                           SModelSurfaceSampleMPT& sample) override;
  void GetNextSurfaceData(SModelSurfaceDataMPT& data) override;
  bool GetNextSurfaceDataTowardDirection(int tries, const CUnitVector3f& dir, float minDot,
                                         const CAnimRenderDataRef& renderData, const CTransform4f& xf,
                                         SModelSurfaceDataMPT& data) override;
  void GetAnimatedSurfaceSample(const SModelSurfaceDataMPT& data, CRandom16& random,
                                const CAnimRenderDataRef& renderData, SModelSurfaceSampleMPT& sample) override;

private:
  enum EState { kS_Filling, kS_Ready };

  inline void NextTriangle();

  rstl::rc_ptr< CModelSurfaceMetaDataMPT > mMetaData;
  rstl::vector< TTriangleSet > mSets;
  uchar mGenerationState;
  EState mState;
  int mSet;
  int mTriangle;
};
CHECK_SIZEOF(CSkinnedModelSurfaceDataMPT, 0x38);
