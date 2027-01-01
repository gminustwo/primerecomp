#pragma once

#include "Kyoto/Graphics/CGraphicsStreamBuilder.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "rstl/pair.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CVector2f;
class CVector2i;

// The meshes that terrain is drawn with: rows of triangles where every other row is shifted by half
// a triangle. A vertex's Z is 1 in the shifted rows.
namespace NTerrainUtils {

// The four corners of a quad and the first one of the next, in the order of get_quad_vertex_index.
enum EIsoQuadVertex { kIQV_0, kIQV_1, kIQV_2, kIQV_3, kIQV_4 };

// The names of most are guesses.
enum ERenderFlag {
  kRF_SplitByBlendRange, // off: everything is drawn in one way
  kRF_Center,
  kRF_Major,
  kRF_Spacers,
  kRF_Flag4,
  kRF_FillNorth,
  kRF_FillEast,
  kRF_FillSouth,
  kRF_FillWest,
  kRF_Flag9,
  kRF_Flag10,
  kRF_Max
};

typedef rstl::pair< CGraphicsStreamBuilder::TVertexBuffer, CGraphicsStreamBuilder::TIndexBuffer >
    TMeshBuffers;

// Three triangles on the five vertices of a quad.
class CQuadTriangles {
public:
  typedef rstl::reserved_vector< CVector3f, 5 > TVertices;

  CQuadTriangles();

  int GetTriangleCount() const;
  void SetOddRow(bool odd);
  void GetTriangleVertices(int triangle, CVector3f& a, CVector3f& b, CVector3f& c) const;
  CPlane GetTrianglePlane(const CVector2f& point) const;
  const TVertices& GetVertices();
  TVertices& Vertices();

private:
  typedef rstl::reserved_vector< uint, 9 > TIndices;

  bool mOddRow;
  TVertices mVertices;
  TIndices mOddIndices;
  TIndices mEvenIndices;
};
CHECK_SIZEOF(CQuadTriangles, 0x94);

// What is new about a level. The names of the fields are guesses.
struct SLODRenderUpdate {
  inline SLODRenderUpdate(int level, uint channels, const CVector4f& uvOffset)
  : mLevel(level), mChannels(channels), mUVOffset(uvOffset) {}

  int mLevel;
  uint mChannels; // whose data has changed, one bit each
  CVector4f mUVOffset;
};
CHECK_SIZEOF(SLODRenderUpdate, 0x18);

int get_clip_level_vertex_dim();
int get_clip_level_half_vertex_dim();
int get_max_clip_level_count();

// Makes the graphics card load the vertices of a row before they are used.
void issue_degenerate_triangles(CGraphicsStreamBuilder& builder, int first, int last, bool);

TMeshBuffers create_center_spacer(int width, int height);
// Their triangles come in the order from near to far when looking that way.
TMeshBuffers create_lattice_view_north(int width, int height, bool);
TMeshBuffers create_lattice_view_south(int width, int height, bool);
TMeshBuffers create_lattice_view_east(int width, int height, bool);
TMeshBuffers create_lattice_view_west(int width, int height, bool);
// The seams between one level and the next.
TMeshBuffers create_fill_view_north(int count, int extent);
TMeshBuffers create_fill_view_south(int count, int extent);
TMeshBuffers create_fill_view_east(int width, int height);
TMeshBuffers create_fill_view_west(int width, int height);

int wrap_index(int index, int count);

TMeshBuffers create_regular_grid(int size);
CVector2i get_quad_vertex_index(EIsoQuadVertex vertex, const CVector2i& quad);
TMeshBuffers create_hexagon_grid(int size);

} // namespace NTerrainUtils
