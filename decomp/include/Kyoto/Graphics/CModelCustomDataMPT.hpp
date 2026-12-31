#pragma once

#include "Kyoto/CFourCC.hpp"
#include "Kyoto/Graphics/CRenderModel.hpp"
#include "Kyoto/Graphics/NModelCustomData.hpp"
#include "Kyoto/Math/CVector3i.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;
class COutputStream;

// The names of the fields are guesses.
struct STriangleMetaDataMPT {
  STriangleMetaDataMPT();
  STriangleMetaDataMPT(CInputStream& in);
  void PutTo(COutputStream& out) const;

  float mArea;
  CVector3i mVertices;
  uchar mVertexBuffer;
};
CHECK_SIZEOF(STriangleMetaDataMPT, 0x14);

// A model's triangles, to pick one by chance.
class CModelSurfaceMetaDataMPT {
public:
  CModelSurfaceMetaDataMPT(const rstl::vector< STriangleMetaDataMPT >& triangles);
  CModelSurfaceMetaDataMPT(CInputStream& in);
  ~CModelSurfaceMetaDataMPT();

  void PutTo(COutputStream& out) const;
  uint GetTriangleCount() const;
  void SelectTriangleByProbability(float probability, uchar& vertexBuffer, CVector3i& vertices) const;

private:
  rstl::vector< float > mProbabilities; // each with all those before it
  rstl::vector< CVector3i > mVertices;
  rstl::vector< uchar > mVertexBuffers;
};
CHECK_SIZEOF(CModelSurfaceMetaDataMPT, 0x30);

// What this game keeps with a model. The names of the fields are guesses.
class CModelCustomDataMPT : public IModelCustomData {
public:
  CModelCustomDataMPT(const rstl::vector< STriangleMetaDataMPT >& triangles);
  CModelCustomDataMPT(CInputStream& in);
  ~CModelCustomDataMPT() override;
  void PutTo(COutputStream& out) const override;

  rstl::rc_ptr< CModelSurfaceMetaDataMPT > GetModelSurfaceMetaData() const;
  static NModelCustomData::SLoader GetLoader();

private:
  enum { kF_SurfaceMetaData = 1 };

  CFourCC mMagic;
  uchar mFlags;
  rstl::rc_ptr< CModelSurfaceMetaDataMPT > mSurfaceMetaData;
};
CHECK_SIZEOF(CModelCustomDataMPT, 0x20);
