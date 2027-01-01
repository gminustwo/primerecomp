#include "Kyoto/Graphics/CGraphicsStreamBuilder.hpp"

#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Graphics/CGraphicsTokenFactory.hpp"
#include "Kyoto/Math/CAABox2f.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CColor4i.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "rstl/algorithm.hpp"

namespace {

// Puts one index into a buffer.
class IIndexWriter {
public:
  virtual void Write(uchar*& out, uint index) const = 0;
};

class CIndexWriter16 : public IIndexWriter {
public:
  void Write(uchar*& out, uint index) const override {
    *reinterpret_cast< ushort* >(out) = ushort(index);
    out += sizeof(ushort);
  }
};

class CIndexWriter32 : public IIndexWriter {
public:
  void Write(uchar*& out, uint index) const override {
    *reinterpret_cast< uint* >(out) = index;
    out += sizeof(uint);
  }
};

const CIndexWriter16 skIndexWriter16;
const CIndexWriter32 skIndexWriter32;

} // namespace

static const EVertexComponent skColorComponents[] = {kVC_Color0, kVC_Color1};

// Room for one more, doubling what there is.
template < typename Vector >
static inline void ReserveOneMore(Vector& items) {
  const ulong count = ulong(long(items.size()) + 1);
  if (count > ulong(long(items.capacity()))) {
    ulong capacity = ulong(long(items.capacity() == 0 ? 1 : items.capacity() * 2));
    while (capacity < count) {
      capacity *= 2;
    }
    items.reserve(capacity);
  }
}

static inline void MoveBy(CVector3f& position, const CVector3f& offset) {
  position.SetX(position.GetX() + offset.GetX());
  position.SetY(position.GetY() + offset.GetY());
  position.SetZ(position.GetZ() + offset.GetZ());
}

template < typename T >
static inline void Append(uchar*& out, const T& item) {
  *reinterpret_cast< T* >(out) = item;
  out += sizeof(T);
}

CGraphicsStreamBuilder::CGraphicsStreamBuilder()
: mComponents(0)
, mCurrentComponents(0)
, mCurrent()
, mMaxIndex(0)
, mTexCoordFormat(EVertexDataFormat(-1))
, mCurrentTexCoordFormat(EVertexDataFormat(-1))
, mColorFormat(EVertexDataFormat(-1))
, mCurrentColorFormat(EVertexDataFormat(-1)) {}

void CGraphicsStreamBuilder::Reset() {
  mComponents = 0;
  mCurrentComponents = 0;
  mCurrent = SStreamVertex();
  mMaxIndex = 0;
  mVertices.clear();
  mIndices.clear();
  mTexCoordFormat = EVertexDataFormat(-1);
  mCurrentTexCoordFormat = EVertexDataFormat(-1);
  mColorFormat = EVertexDataFormat(-1);
  mCurrentColorFormat = EVertexDataFormat(-1);
}

void CGraphicsStreamBuilder::ReserveVertexBufferSpace(int count) {
  mVertices.reserve(ulong(long(count)));
}

void CGraphicsStreamBuilder::ReserveIndexBufferSpace(int count) {
  mIndices.reserve(ulong(long(count)));
}

void CGraphicsStreamBuilder::FlushCurrentVertex() {
  ReserveOneMore(mVertices);
  mVertices.push_back(mCurrent);
  mComponents = mCurrentComponents;
  mTexCoordFormat = mCurrentTexCoordFormat;
  mColorFormat = mCurrentColorFormat;
  mCurrent = SStreamVertex();
  mCurrentComponents = 0;
  mCurrentTexCoordFormat = EVertexDataFormat(-1);
  mCurrentColorFormat = EVertexDataFormat(-1);
}

void CGraphicsStreamBuilder::StreamPosition(const CVector3f& position) {
  if ((mCurrentComponents & (1 << kVC_Position)) != 0) {
    FlushCurrentVertex();
  }
  mCurrentComponents |= 1 << kVC_Position;
  mCurrent.mPosition = position;
}

void CGraphicsStreamBuilder::StreamNormal(const CVector3f& normal) {
  if ((mCurrentComponents & (1 << kVC_Normal)) != 0) {
    FlushCurrentVertex();
  }
  mCurrentComponents |= 1 << kVC_Normal;
  mCurrent.mNormal = normal;
}

void CGraphicsStreamBuilder::StreamTangent(const CVector4f& tangent) {
  if ((mCurrentComponents & (1 << kVC_Tangent)) != 0) {
    FlushCurrentVertex();
  }
  mCurrentComponents |= 1 << kVC_Tangent;
  mCurrent.mTangent = tangent;
}

void CGraphicsStreamBuilder::StreamTexCoord2f(ETexCoordSlot slot, const CVector2f& texCoord) {
  const uint bit = 1 << (kVC_TexCoord0 + slot);
  if ((mCurrentComponents & bit) != 0) {
    FlushCurrentVertex();
  }
  mCurrentComponents |= bit;
  mCurrentTexCoordFormat = kVDF_Float2;
  mCurrent.mTexCoords[slot] = CVector4f(texCoord.GetX(), texCoord.GetY(), 0.0f, 0.0f);
}

void CGraphicsStreamBuilder::StreamTexCoord4f(ETexCoordSlot slot, const CVector4f& texCoord) {
  const uint bit = 1 << (kVC_TexCoord0 + slot);
  if ((mCurrentComponents & bit) != 0) {
    FlushCurrentVertex();
  }
  mCurrentComponents |= bit;
  mCurrentTexCoordFormat = kVDF_Float4;
  mCurrent.mTexCoords[slot] = texCoord;
}

void CGraphicsStreamBuilder::StreamColor(const CColor4f& color) {
  if ((mCurrentComponents & (1 << kVC_Color0)) != 0) {
    FlushCurrentVertex();
  }
  mCurrentComponents |= 1 << kVC_Color0;
  mCurrentColorFormat = kVDF_Float4;
  mCurrent.mColors[0] =
      CVector4f(color.GetRed(), color.GetGreen(), color.GetBlue(), color.GetAlpha());
}

void CGraphicsStreamBuilder::StreamColor(EColorSlot slot, const CColor4f& color) {
  const uint bit = 1 << skColorComponents[slot];
  if ((mCurrentComponents & bit) != 0) {
    FlushCurrentVertex();
  }
  mCurrentComponents |= bit;
  mCurrentColorFormat = kVDF_Float4;
  mCurrent.mColors[slot] =
      CVector4f(color.GetRed(), color.GetGreen(), color.GetBlue(), color.GetAlpha());
}

void CGraphicsStreamBuilder::StreamColor(const CColor4i& color) {
  if ((mCurrentComponents & (1 << kVC_Color0)) != 0) {
    FlushCurrentVertex();
  }
  mCurrentComponents |= 1 << kVC_Color0;
  mCurrentColorFormat = kVDF_Unorm8x4;
  mCurrent.mPackedColors[0] = reinterpret_cast< const uint& >(color);
}

void CGraphicsStreamBuilder::StreamColor(EColorSlot slot, const CColor4i& color) {
  const uint bit = 1 << skColorComponents[slot];
  if ((mCurrentComponents & bit) != 0) {
    FlushCurrentVertex();
  }
  mCurrentComponents |= bit;
  mCurrentColorFormat = kVDF_Unorm8x4;
  mCurrent.mPackedColors[slot] = reinterpret_cast< const uint& >(color);
}

void CGraphicsStreamBuilder::StreamIndex(uint index) {
  ReserveOneMore(mIndices);
  mIndices.push_back(index);
  mMaxIndex = mMaxIndex > index ? mMaxIndex : index;
}

void CGraphicsStreamBuilder::OffsetVerts(const CVector3f& offset, int first, int count) {
  if (mCurrentComponents != 0) {
    FlushCurrentVertex();
  }
  for (int i = first; i < first + count; ++i) {
    SStreamVertex& vertex = mVertices[ulong(long(i))];
    if (vertex.mPosition.valid()) {
      MoveBy(*vertex.mPosition, offset);
    }
  }
}

void CGraphicsStreamBuilder::OffsetAllVerts(const CVector3f& offset) {
  if (mCurrentComponents != 0) {
    FlushCurrentVertex();
  }
  for (rstl::vector< SStreamVertex, TAllocator >::iterator it = mVertices.begin();
       it != mVertices.end(); ++it) {
    if ((*it).mPosition.valid()) {
      MoveBy(*(*it).mPosition, offset);
    }
  }
}

CGraphicsStreamBuilder::TVertexBuffer CGraphicsStreamBuilder::BuildVertexBuffer(EBufferType type) {
  if (mCurrentComponents != 0) {
    FlushCurrentVertex();
  }
  if (mComponents == 0) {
    return TVertexBuffer();
  }

  SBuildVertexBufferParams params;
  params.mComponents.reserve(CMath::CountBits(mComponents));
  uint stride = 0;
  if ((mComponents & (1 << kVC_Position)) != 0) {
    params.mComponents.push_back(SVertexDataComponent(0, 0, 0, kVDF_Float3, kVC_Position));
    stride = sizeof(CVector3f);
  }
  if ((mComponents & (1 << kVC_Normal)) != 0) {
    params.mComponents.push_back(SVertexDataComponent(0, stride, 0, kVDF_Float3, kVC_Normal));
    stride += sizeof(CVector3f);
  }
  if ((mComponents & (1 << kVC_Tangent)) != 0) {
    params.mComponents.push_back(SVertexDataComponent(0, stride, 0, kVDF_Float4, kVC_Tangent));
    stride += sizeof(CVector4f);
  }
  for (int i = kVC_TexCoord0; i <= kVC_TexCoord3; ++i) {
    if ((mComponents & (1 << i)) != 0) {
      const EVertexComponent component = EVertexComponent(i);
      if (mTexCoordFormat == kVDF_Float4) {
        params.mComponents.push_back(SVertexDataComponent(0, stride, 0, kVDF_Float4, component));
        stride += sizeof(CVector4f);
      } else {
        params.mComponents.push_back(SVertexDataComponent(0, stride, 0, kVDF_Float2, component));
        stride += sizeof(CVector2f);
      }
    }
  }
  for (EVertexComponent component : skColorComponents) {
    if ((mComponents & (1 << component)) != 0) {
      if (mColorFormat == kVDF_Unorm8x4) {
        params.mComponents.push_back(SVertexDataComponent(0, stride, 0, kVDF_Unorm8x4, component));
        stride += sizeof(CColor4i);
      } else {
        params.mComponents.push_back(SVertexDataComponent(0, stride, 0, kVDF_Float4, component));
        stride += sizeof(CColor4f);
      }
    }
  }
  for (SVertexDataComponent& component : params.mComponents) {
    component.mStride = stride;
  }

  const uint count = uint(mVertices.size());
  const uint size = count * stride;
  const rstl::auto_ptr< uchar > data(NEW uchar[size]);
  uchar* out = data.get();
  for (const SStreamVertex& vertex : mVertices) {
    if (vertex.mPosition.valid()) {
      Append(out, *vertex.mPosition);
    }
    if (vertex.mNormal.valid()) {
      Append(out, *vertex.mNormal);
    }
    if (vertex.mTangent.valid()) {
      Append(out, *vertex.mTangent);
    }
    for (const rstl::optional_object< CVector4f >& texCoord : vertex.mTexCoords) {
      if (texCoord.valid()) {
        if (mTexCoordFormat == kVDF_Float4) {
          Append(out, *texCoord);
        } else {
          Append(out, CVector2f(texCoord->GetX(), texCoord->GetY()));
        }
      }
    }
    for (int i = 0; i < 2; ++i) {
      if (vertex.mColors[i].valid()) {
        Append(out, *vertex.mColors[i]);
      } else if (vertex.mPackedColors[i].valid()) {
        Append(out, *vertex.mPackedColors[i]);
      }
    }
  }

  params.mVertexCount = count;
  params.mBuffers.reserve(1);
  params.mBuffers.push_back(SVertexDataBuffer(0, type, data, size));
  TVertexBuffer buffer = CGraphicsTokenFactory::BuildVertexBufferToken();
  if (!CGraphicsServerDevice::BuildVertexBufferResource(*buffer, params)) {
    return TVertexBuffer();
  }
  return buffer;
}

CGraphicsStreamBuilder::TIndexBuffer CGraphicsStreamBuilder::BuildIndexBuffer(EBufferType type) {
  if (mIndices.empty()) {
    return TIndexBuffer();
  }

  const bool wide = mMaxIndex >= 0x10000;
  const IIndexWriter& writer = wide ? static_cast< const IIndexWriter& >(skIndexWriter32)
                                    : static_cast< const IIndexWriter& >(skIndexWriter16);
  const uint size = uint(wide ? sizeof(uint) : sizeof(ushort)) * uint(mIndices.size());
  const rstl::auto_ptr< uchar > data(NEW uchar[size]);
  uchar* out = data.get();
  for (int i = 0; i < mIndices.size(); ++i) {
    writer.Write(out, mIndices[ulong(long(i))]);
  }

  SBuildIndexBufferParams params;
  params.mDataType = uchar(wide ? CGraphicsIndexBufferToken::kDT_Uint32
                                : CGraphicsIndexBufferToken::kDT_Uint16);
  params.mData = data;
  params.mSize = size;
  params.mType = type;
  TIndexBuffer buffer = CGraphicsTokenFactory::BuildIndexBufferToken();
  if (!CGraphicsServerDevice::BuildIndexBufferResource(*buffer, params)) {
    return TIndexBuffer();
  }
  return buffer;
}

rstl::pair< CGraphicsStreamBuilder::TVertexBuffer, CGraphicsStreamBuilder::TIndexBuffer >
CGraphicsStreamBuilder::BuildTexturedQuad(EBufferType type, const CAABox2f& bounds, float z,
                                          const CAABox2f& texCoords, EQuadOrientation orientation) {
  const CVector2f& first = orientation == kQO_Back ? bounds.GetMaxPoint() : bounds.GetMinPoint();
  const CVector2f& last = orientation == kQO_Back ? bounds.GetMinPoint() : bounds.GetMaxPoint();
  const CVector2f& texMin = texCoords.GetMinPoint();
  const CVector2f& texMax = texCoords.GetMaxPoint();

  CGraphicsStreamBuilder builder;
  builder.StreamPosition(CVector3f(first.GetX(), bounds.GetMinPoint().GetY(), z));
  builder.StreamTexCoord2f(kTCS_0, CVector2f(texMin.GetX(), texMin.GetY()));
  builder.StreamPosition(CVector3f(first.GetX(), bounds.GetMaxPoint().GetY(), z));
  builder.StreamTexCoord2f(kTCS_0, CVector2f(texMin.GetX(), texMax.GetY()));
  builder.StreamPosition(CVector3f(last.GetX(), bounds.GetMinPoint().GetY(), z));
  builder.StreamTexCoord2f(kTCS_0, CVector2f(texMax.GetX(), texMin.GetY()));
  builder.StreamPosition(CVector3f(last.GetX(), bounds.GetMaxPoint().GetY(), z));
  builder.StreamTexCoord2f(kTCS_0, CVector2f(texMax.GetX(), texMax.GetY()));
  builder.StreamIndex(0);
  builder.StreamIndex(orientation == kQO_Back ? 1 : 2);
  builder.StreamIndex(orientation == kQO_Back ? 2 : 1);
  builder.StreamIndex(3);

  const TVertexBuffer vertices = builder.BuildVertexBuffer(type);
  const TIndexBuffer indices = builder.BuildIndexBuffer(type);
  return rstl::pair< TVertexBuffer, TIndexBuffer >(vertices, indices);
}

rstl::pair< CGraphicsStreamBuilder::TVertexBuffer, CGraphicsStreamBuilder::TIndexBuffer >
CGraphicsStreamBuilder::BuildUniformTexturedQuad(EBufferType type, float z,
                                                 EQuadOrientation orientation) {
  return BuildTexturedQuad(type, CAABox2f(-1.0f, -1.0f, 1.0f, 1.0f), z,
                           CAABox2f(0.0f, 0.0f, 1.0f, 1.0f), orientation);
}
