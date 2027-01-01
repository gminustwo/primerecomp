#include "Kyoto/Terrain/NTerrainUtils.hpp"

#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector2i.hpp"

namespace NTerrainUtils {

// How many vertices of a row are drawn before the next row, so that they are still in the cache.
static const int skCacheVertices = 16;

[[gnu::always_inline]] static inline void StreamPoint(CGraphicsStreamBuilder& builder, int x, int y,
                                                      float z) {
  builder.StreamPosition(CVector3f(float(x), float(y), z));
}

[[gnu::always_inline]] static inline void StreamTriangle(CGraphicsStreamBuilder& builder, uint a,
                                                         uint b, uint c) {
  builder.StreamIndex(a);
  builder.StreamIndex(b);
  builder.StreamIndex(c);
}

[[gnu::always_inline]] static inline TMeshBuffers BuildBuffers(CGraphicsStreamBuilder& builder) {
  const CGraphicsStreamBuilder::TVertexBuffer vertices = builder.BuildVertexBuffer(EBufferType(0));
  const CGraphicsStreamBuilder::TIndexBuffer indices = builder.BuildIndexBuffer(EBufferType(0));
  return TMeshBuffers(vertices, indices);
}

[[gnu::always_inline]] static inline int GetStripEnd(int left) {
  return left < skCacheVertices ? left : skCacheVertices;
}

static const uint skOddIndices[] = {0, 1, 2, 2, 1, 3, 3, 1, 4};
static const uint skEvenIndices[] = {2, 0, 3, 3, 0, 1, 3, 1, 4};

CQuadTriangles::CQuadTriangles() : mOddRow(false), mVertices(5, CVector3f(0.0f, 0.0f, 0.0f)) {
  for (uint index : skOddIndices) {
    mOddIndices.push_back(index);
  }
  for (uint index : skEvenIndices) {
    mEvenIndices.push_back(index);
  }
}

int CQuadTriangles::GetTriangleCount() const { return 3; }

void CQuadTriangles::SetOddRow(bool odd) { mOddRow = odd; }

void CQuadTriangles::GetTriangleVertices(int triangle, CVector3f& a, CVector3f& b,
                                         CVector3f& c) const {
  const TIndices& indices = mOddRow ? mOddIndices : mEvenIndices;
  a = mVertices.data()[indices[triangle * 3]];
  b = mVertices.data()[indices[triangle * 3 + 1]];
  c = mVertices.data()[indices[triangle * 3 + 2]];
}

// Positive when the point is to the right of the line from the first vertex to the second.
static inline float GetSide(const CVector2f& point, const CVector3f& from, const CVector3f& to) {
  return (point.GetX() - from.GetX()) * (to.GetY() - from.GetY()) -
         (point.GetY() - from.GetY()) * (to.GetX() - from.GetX());
}

CPlane CQuadTriangles::GetTrianglePlane(const CVector2f& point) const {
  if (mOddRow) {
    if (point.GetX() > mVertices[1].GetX()) {
      if (GetSide(point, mVertices[1], mVertices[3]) > 0.0f) {
        return CPlane(mVertices[1], mVertices[4], mVertices[3]);
      }
      return CPlane(mVertices[1], mVertices[3], mVertices[2]);
    }
    if (GetSide(point, mVertices[1], mVertices[2]) > 0.0f) {
      return CPlane(mVertices[1], mVertices[3], mVertices[2]);
    }
    return CPlane(mVertices[1], mVertices[2], mVertices[0]);
  }
  if (point.GetX() > mVertices[3].GetX()) {
    if (GetSide(point, mVertices[3], mVertices[1]) > 0.0f) {
      return CPlane(mVertices[3], mVertices[0], mVertices[1]);
    }
    return CPlane(mVertices[3], mVertices[1], mVertices[4]);
  }
  if (GetSide(point, mVertices[3], mVertices[0]) > 0.0f) {
    return CPlane(mVertices[0], mVertices[3], mVertices[2]);
  }
  return CPlane(mVertices[0], mVertices[1], mVertices[3]);
}

const CQuadTriangles::TVertices& CQuadTriangles::GetVertices() { return mVertices; }

CQuadTriangles::TVertices& CQuadTriangles::Vertices() { return mVertices; }

int get_clip_level_vertex_dim() { return 259; }

int get_clip_level_half_vertex_dim() { return 129; }

int get_max_clip_level_count() { return 16; }

void issue_degenerate_triangles(CGraphicsStreamBuilder& builder, int first, int last, bool) {
  if (first >= last) {
    return;
  }
  for (int i = first; i < last; ++i) {
    StreamTriangle(builder, i, i + 1, i);
  }
  if ((last - first) & 1) {
    StreamTriangle(builder, last, last + 1, last);
  }
}

TMeshBuffers create_center_spacer(int width, int height) {
  CGraphicsStreamBuilder builder;
  for (int y = 0; y < height; ++y) {
    for (int x = 0; x < width; ++x) {
      StreamPoint(builder, x, y, float(y % 2));
    }
  }
  int first = 0;
  int left = width - 1;
  int last = GetStripEnd(left);
  while (left != 0) {
    for (int y = 0; y < height - 1; ++y) {
      for (int x = first; x < last; ++x) {
        const int near = y * width + x;
        const int far = near + width;
        if (y % 2 == 0) {
          StreamTriangle(builder, far + 1, far, near);
          StreamTriangle(builder, near + 1, far + 1, near);
        } else {
          StreamTriangle(builder, far, near, near + 1);
          StreamTriangle(builder, far + 1, far, near + 1);
        }
      }
    }
    left -= last - first;
    first = last;
    last += GetStripEnd(left);
  }
  return BuildBuffers(builder);
}

TMeshBuffers create_lattice_view_north(int width, int height, bool) {
  CGraphicsStreamBuilder builder;
  for (int y = 0; y < height; ++y) {
    for (int x = 0; x < width; ++x) {
      StreamPoint(builder, x, y, float(y % 2));
    }
  }
  int first = 0;
  int left = width - 1;
  int last = GetStripEnd(left);
  while (left != 0) {
    if (width > 8) {
      issue_degenerate_triangles(builder, first, last, true);
    }
    for (int y = 0; y < height - 1; ++y) {
      for (int x = first; x < last; ++x) {
        const int near = y * width + x;
        const int far = near + width;
        if (y % 2 == 0) {
          StreamTriangle(builder, far + 1, far, near);
          StreamTriangle(builder, near + 1, far + 1, near);
        } else {
          StreamTriangle(builder, far, near, near + 1);
          StreamTriangle(builder, far + 1, far, near + 1);
        }
      }
    }
    left -= last - first;
    first = last;
    last += GetStripEnd(left);
  }
  return BuildBuffers(builder);
}

TMeshBuffers create_lattice_view_south(int width, int height, bool) {
  CGraphicsStreamBuilder builder;
  for (int y = height - 1; y >= 0; --y) {
    for (int x = 0; x < width; ++x) {
      StreamPoint(builder, x, y, float(y % 2));
    }
  }
  int first = 0;
  int left = width - 1;
  int last = GetStripEnd(left);
  while (left != 0) {
    if (width > 8) {
      issue_degenerate_triangles(builder, first, last, true);
    }
    for (int y = 0; y < height - 1; ++y) {
      for (int x = first; x < last; ++x) {
        const int near = y * width + x;
        const int far = near + width;
        if (y % 2 == 0) {
          StreamTriangle(builder, near, far, far + 1);
          StreamTriangle(builder, near + 1, near, far + 1);
        } else {
          StreamTriangle(builder, near + 1, near, far);
          StreamTriangle(builder, far + 1, near + 1, far);
        }
      }
    }
    left -= last - first;
    first = last;
    last += GetStripEnd(left);
  }
  return BuildBuffers(builder);
}

TMeshBuffers create_lattice_view_east(int width, int height, bool) {
  CGraphicsStreamBuilder builder;
  for (int x = 0; x < width; ++x) {
    for (int y = 0; y < height; ++y) {
      StreamPoint(builder, x, y, float(y % 2));
    }
  }
  int first = 0;
  int left = height - 1;
  int last = GetStripEnd(left);
  while (left != 0) {
    issue_degenerate_triangles(builder, first, last, true);
    for (int x = 0; x < width - 1; ++x) {
      for (int y = first; y < last; ++y) {
        const int near = x * height + y;
        const int far = near + height;
        if (y % 2 == 0) {
          StreamTriangle(builder, far + 1, near + 1, near);
          StreamTriangle(builder, far, far + 1, near);
        } else {
          StreamTriangle(builder, near + 1, near, far);
          StreamTriangle(builder, far + 1, near + 1, far);
        }
      }
    }
    left -= last - first;
    first = last;
    last += GetStripEnd(left);
  }
  return BuildBuffers(builder);
}

TMeshBuffers create_lattice_view_west(int width, int height, bool) {
  CGraphicsStreamBuilder builder;
  for (int x = width - 1; x >= 0; --x) {
    for (int y = 0; y < height; ++y) {
      StreamPoint(builder, x, y, float(y % 2));
    }
  }
  int first = 0;
  int left = height - 1;
  int last = GetStripEnd(left);
  while (left != 0) {
    issue_degenerate_triangles(builder, first, last, true);
    for (int x = 0; x < width - 1; ++x) {
      for (int y = first; y < last; ++y) {
        const int near = x * height + y;
        const int far = near + height;
        if (y % 2 == 0) {
          StreamTriangle(builder, near + 1, far + 1, far);
          StreamTriangle(builder, near, near + 1, far);
        } else {
          StreamTriangle(builder, far + 1, far, near);
          StreamTriangle(builder, near + 1, far + 1, near);
        }
      }
    }
    left -= last - first;
    first = last;
    last += GetStripEnd(left);
  }
  return BuildBuffers(builder);
}

TMeshBuffers create_fill_view_north(int count, int extent) {
  CGraphicsStreamBuilder builder;
  StreamPoint(builder, -extent, 2 - extent, 0.0f);
  StreamPoint(builder, -extent - 1, 2 - extent, 0.0f);
  StreamPoint(builder, -extent, 1 - extent, 1.0f);
  StreamTriangle(builder, 1, 2, 0);
  StreamPoint(builder, -extent, -extent, 0.0f);
  StreamPoint(builder, -extent - 1, extent, 0.0f);
  StreamPoint(builder, -extent, extent + 2, 0.0f);
  StreamTriangle(builder, 1, 3, 2);

  int v = 6;
  int x = -extent;
  for (int i = 0; i < count; ++i) {
    StreamPoint(builder, x, extent, 0.0f);
    StreamPoint(builder, x + 1, -extent, 0.0f);
    StreamPoint(builder, x + 2, -extent, 0.0f);
    StreamPoint(builder, x + 1, extent, 0.0f);
    StreamPoint(builder, x + 2, extent + 2, 0.0f);
    StreamTriangle(builder, v, v + 3, v - 2);
    StreamTriangle(builder, v - 2, v + 3, v - 1);
    StreamTriangle(builder, v - 1, v + 3, v + 4);
    StreamTriangle(builder, v + 1, v - 3, v + 2);
    x += 2;
    v += 5;
  }

  StreamPoint(builder, extent + 1, 2 - extent, 0.0f);
  StreamPoint(builder, extent + 1, 1 - extent, 1.0f);
  StreamPoint(builder, extent + 2, 1 - extent, 1.0f);
  StreamPoint(builder, extent + 1, -extent, 0.0f);
  StreamPoint(builder, extent + 2, -extent, 0.0f);
  StreamTriangle(builder, v + 1, v + 2, v);
  StreamTriangle(builder, v + 1, v + 3, v + 2);
  StreamTriangle(builder, v + 2, v + 3, v + 4);
  StreamTriangle(builder, v + 2, v, v + 4);
  return BuildBuffers(builder);
}

TMeshBuffers create_fill_view_south(int count, int extent) {
  CGraphicsStreamBuilder builder;
  StreamPoint(builder, -extent, extent - 2, 0.0f);
  StreamPoint(builder, -extent, extent - 1, 1.0f);
  StreamPoint(builder, -extent - 1, extent - 2, 0.0f);
  StreamTriangle(builder, 1, 2, 0);
  StreamPoint(builder, -extent, extent, 0.0f);
  StreamPoint(builder, -extent - 1, -extent, 0.0f);
  StreamPoint(builder, -extent, -2 - extent, 0.0f);
  StreamTriangle(builder, 3, 2, 1);

  int v = 6;
  int x = -extent;
  for (int i = 0; i < count; ++i) {
    StreamPoint(builder, x, -extent, 0.0f);
    StreamPoint(builder, x + 1, extent, 0.0f);
    StreamPoint(builder, x + 2, extent, 0.0f);
    StreamPoint(builder, x + 1, -extent, 0.0f);
    StreamPoint(builder, x + 2, -2 - extent, 0.0f);
    StreamTriangle(builder, v, v - 2, v + 3);
    StreamTriangle(builder, v - 2, v - 1, v + 3);
    StreamTriangle(builder, v + 3, v - 1, v + 4);
    StreamTriangle(builder, v + 1, v + 2, v - 3);
    x += 2;
    v += 5;
  }

  StreamPoint(builder, extent + 1, extent - 2, 0.0f);
  StreamPoint(builder, extent + 2, extent - 1, 1.0f);
  StreamPoint(builder, extent + 1, extent - 1, 1.0f);
  StreamPoint(builder, extent + 1, extent, 0.0f);
  StreamPoint(builder, extent + 2, extent, 0.0f);
  StreamTriangle(builder, v + 2, v, v + 1);
  StreamTriangle(builder, v + 2, v + 1, v + 3);
  StreamTriangle(builder, v + 3, v + 1, v + 4);
  StreamTriangle(builder, v + 1, v + 4, v);
  return BuildBuffers(builder);
}

TMeshBuffers create_fill_view_east(int width, int height) {
  CGraphicsStreamBuilder builder;
  int y = -(height >> 1);
  StreamPoint(builder, 1, y - 2, 0.0f);
  StreamPoint(builder, 3, y - 2, 0.0f);
  StreamPoint(builder, -width, y, 0.0f);
  StreamPoint(builder, 1 - width, y, 0.0f);
  StreamPoint(builder, 0, y, 0.0f);
  StreamPoint(builder, 2, y, 0.0f);
  StreamTriangle(builder, 4, 0, 5);
  StreamTriangle(builder, 5, 0, 1);

  int v = 6;
  for (int i = 0; i < height >> 2; ++i) {
    StreamPoint(builder, 1 - width, y + 1, 1.0f);
    StreamPoint(builder, 0, y + 1, 1.0f);
    StreamPoint(builder, 1, y + 1, 1.0f);
    StreamPoint(builder, 1 - width, y + 2, 0.0f);
    StreamPoint(builder, 0, y + 2, 0.0f);
    StreamPoint(builder, 1, y + 2, 0.0f);
    StreamPoint(builder, 3, y + 2, 0.0f);
    StreamPoint(builder, 1 - width, y + 3, 1.0f);
    StreamPoint(builder, 0, y + 3, 1.0f);
    StreamPoint(builder, 1, y + 3, 1.0f);
    y += 4;
    StreamPoint(builder, -width, y, 0.0f);
    StreamPoint(builder, 1 - width, y, 0.0f);
    StreamPoint(builder, 0, y, 0.0f);
    StreamPoint(builder, 2, y, 0.0f);
    StreamTriangle(builder, v, v - 4, v - 3);
    StreamTriangle(builder, v + 3, v - 4, v);
    StreamTriangle(builder, v + 1, v - 2, v + 2);
    StreamTriangle(builder, v + 1, v + 2, v + 4);
    StreamTriangle(builder, v + 4, v + 2, v + 5);
    StreamTriangle(builder, v + 2, v - 2, v + 5);
    StreamTriangle(builder, v + 5, v - 2, v - 1);
    StreamTriangle(builder, v + 5, v - 1, v + 6);
    StreamTriangle(builder, v + 8, v + 4, v + 9);
    StreamTriangle(builder, v + 4, v + 5, v + 9);
    StreamTriangle(builder, v + 10, v + 7, v + 11);
    StreamTriangle(builder, v + 10, v + 3, v + 7);
    StreamTriangle(builder, v + 8, v + 9, v + 12);
    StreamTriangle(builder, v + 9, v + 5, v + 12);
    StreamTriangle(builder, v + 12, v + 5, v + 13);
    StreamTriangle(builder, v + 13, v + 5, v + 6);
    v += 14;
  }

  StreamPoint(builder, 1, y + 2, 0.0f);
  StreamPoint(builder, 3, y + 2, 0.0f);
  StreamTriangle(builder, v, v - 2, v - 1);
  StreamTriangle(builder, v, v - 1, v + 1);
  return BuildBuffers(builder);
}

TMeshBuffers create_fill_view_west(int width, int height) {
  CGraphicsStreamBuilder builder;
  int y = -(height >> 1);
  StreamPoint(builder, 1 - width, y - 1, 1.0f);
  StreamPoint(builder, -1 - width, y - 2, 0.0f);
  StreamPoint(builder, 1 - width, y - 2, 0.0f);
  StreamPoint(builder, -2 - width, y, 0.0f);
  StreamPoint(builder, -width, y, 0.0f);
  StreamPoint(builder, 1 - width, y, 0.0f);
  StreamPoint(builder, 0, y, 0.0f);
  StreamTriangle(builder, 4, 3, 1);
  StreamTriangle(builder, 2, 4, 1);
  StreamTriangle(builder, 2, 0, 4);

  int v = 7;
  for (int i = 0; i < height >> 2; ++i) {
    StreamPoint(builder, 1 - width, y + 1, 1.0f);
    StreamPoint(builder, 0, y + 1, 1.0f);
    StreamPoint(builder, 1, y + 1, 1.0f);
    StreamPoint(builder, -1 - width, y + 2, 0.0f);
    StreamPoint(builder, 1 - width, y + 2, 0.0f);
    StreamPoint(builder, 0, y + 2, 0.0f);
    StreamPoint(builder, 1, y + 2, 0.0f);
    StreamPoint(builder, 1 - width, y + 3, 1.0f);
    StreamPoint(builder, 0, y + 3, 1.0f);
    StreamPoint(builder, 1, y + 3, 1.0f);
    y += 4;
    StreamPoint(builder, -2 - width, y, 0.0f);
    StreamPoint(builder, -width, y, 0.0f);
    StreamPoint(builder, 1 - width, y, 0.0f);
    StreamPoint(builder, 0, y, 0.0f);
    StreamTriangle(builder, v, v - 3, v - 2);
    StreamTriangle(builder, v + 4, v - 3, v);
    StreamTriangle(builder, v + 3, v - 3, v + 4);
    StreamTriangle(builder, v + 3, v - 4, v - 3);
    StreamTriangle(builder, v + 1, v - 1, v + 2);
    StreamTriangle(builder, v + 1, v + 2, v + 5);
    StreamTriangle(builder, v + 5, v + 2, v + 6);
    StreamTriangle(builder, v + 2, v - 1, v + 6);
    StreamTriangle(builder, v + 11, v + 7, v + 12);
    StreamTriangle(builder, v + 11, v + 4, v + 7);
    StreamTriangle(builder, v + 3, v + 4, v + 11);
    StreamTriangle(builder, v + 10, v + 3, v + 11);
    StreamTriangle(builder, v + 8, v + 5, v + 9);
    StreamTriangle(builder, v + 5, v + 6, v + 9);
    StreamTriangle(builder, v + 13, v + 8, v + 9);
    StreamTriangle(builder, v + 9, v + 6, v + 13);
    v += 14;
  }

  StreamPoint(builder, -1 - width, y + 2, 0.0f);
  StreamPoint(builder, 1 - width, y + 2, 0.0f);
  StreamTriangle(builder, v, v - 4, v - 3);
  StreamTriangle(builder, v, v - 3, v + 1);
  StreamPoint(builder, 1 - width, y + 1, 1.0f);
  StreamTriangle(builder, v + 1, v - 3, v + 2);
  return BuildBuffers(builder);
}

int wrap_index(int index, int count) {
  if (index >= count) {
    return index % count;
  }
  if (index < 0) {
    return index % count + count;
  }
  return index;
}

TMeshBuffers create_regular_grid(int size) {
  CGraphicsStreamBuilder builder;
  for (int y = 0; y < size; ++y) {
    for (int x = 0; x < size; ++x) {
      StreamPoint(builder, x, y, 0.0f);
    }
  }
  for (int y = 0; y < size - 1; ++y) {
    for (int x = 0; x < size - 1; ++x) {
      const int near = y * size + x;
      const int far = near + size;
      StreamTriangle(builder, near + 1, far + 1, near);
      StreamTriangle(builder, far + 1, far, near);
    }
  }
  return BuildBuffers(builder);
}

CVector2i get_quad_vertex_index(EIsoQuadVertex vertex, const CVector2i& quad) {
  switch (vertex) {
  case kIQV_1:
    return quad + CVector2i(1, 0);
  case kIQV_2:
    return quad + CVector2i(0, 1);
  case kIQV_3:
    return quad + CVector2i(1, 1);
  case kIQV_4:
    if (quad.GetY() % 2 == 1) {
      return quad + CVector2i(2, 0);
    }
    return quad + CVector2i(2, 1);
  default:
    return quad;
  }
}

TMeshBuffers create_hexagon_grid(int size) {
  CGraphicsStreamBuilder builder;
  for (int y = 0; y < size - 1; ++y) {
    if (y % 2 == 0) {
      for (int x = 2; x < size; x += 3) {
        StreamPoint(builder, x, y, 0.0f);
        StreamPoint(builder, x + 1, y, 1.0f);
      }
      for (int x = 0; x < size; x += 3) {
        StreamPoint(builder, x, y, 0.0f);
        StreamPoint(builder, x + 1, y + 1, 1.0f);
        StreamPoint(builder, x + 2, y, 0.0f);
        StreamPoint(builder, x + 2, y + 1, 0.0f);
      }
    } else {
      for (int x = 1; x < size; x += 3) {
        StreamPoint(builder, x, y, 1.0f);
        StreamPoint(builder, x + 1, y, 1.0f);
      }
      for (int x = 1; x < size; x += 3) {
        StreamPoint(builder, x, y, 1.0f);
        StreamPoint(builder, x - 1, y + 1, 0.0f);
        StreamPoint(builder, x + 1, y, 1.0f);
        StreamPoint(builder, x + 2, y + 1, 0.0f);
      }
    }
  }
  return BuildBuffers(builder);
}

} // namespace NTerrainUtils
