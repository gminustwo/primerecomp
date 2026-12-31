#include "GuiSys/NGuiMapFormat.hpp"

#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Graphics/CGraphicsUtil.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

namespace NGuiMapFormat {

CMapRenderState::CMapRenderState()
: mViewport(0, 0, 0, 0)
, x10_(CQuaternion::FromMatrix(CTransform4f::skIdentity))
, x20_(CVector3f::skZeroVector)
, x2c_(CVector2f::skOneVector)
, x34_(1.f)
, x38_(1.f)
, x3c_(CVector4f::skZeroVector)
, x4c_(CVector4f::skZeroVector)
, mCameraOrientation(CQuaternion::FromMatrix(CTransform4f::skIdentity))
, mCameraDistance(1.f)
, mCameraAngle(45.f)
, mAreaPoint(CVector3f::skZeroVector)
, mDrawDepth1(1.f)
, mDrawDepth2(1.f)
, mAlphaSurfaceVisited(0.f)
, mAlphaOutlineVisited(0.f)
, mAlphaSurfaceUnvisited(0.f)
, mAlphaOutlineUnvisited(0.f)
, x98_(kI_Linear)
, x9c_(kI_Linear)
, xa0_(kI_Linear)
, mCameraInterpolation(kI_Linear)
, mPointInterpolation(kI_Linear)
, mDepthInterpolation(kI_Linear)
, mAlphaInterpolation(kI_Linear)
, mPlayerAreaIndex(-1)
, xb8_{-1, -1, -1, -1, -1}
, mMapAlpha(0.f)
, mUniverseAlpha(0.f)
, mSamusAlpha(0.f)
, mBeaconAlpha(0.f) {}

void CMapRenderState::Update(const CMapRenderState& from, float t, CMapRenderState& out) {
  t = CMath::Clamp(0.f, t, 1.f);
  const float easeIn = CMath::Clamp(0.f, t * (t * t), 1.f);
  const float rest = 1.f - t;
  const float easeOut = CMath::Clamp(0.f, 1.f - rest * (rest * rest), 1.f);
  float easeInOut = 0.5f;
  if (!(__builtin_fabsf(t - 0.5f) < 1e-5f)) {
    if (t >= 0.5f) {
      easeInOut = CMath::SqrtF(t + t - 1.f) * 0.5f + 0.5f;
    } else {
      easeInOut = 1.f - (CMath::SqrtF(rest + rest - 1.f) * 0.5f + 0.5f);
    }
    easeInOut = CMath::Clamp(0.f, easeInOut, 1.f);
  }
  const float eases[kI_Max] = {0.f, t, easeOut, easeIn, easeInOut};
  if (xa0_ != kI_None) {
    out.x38_ = from.x38_ + eases[xa0_] * (x38_ - from.x38_);
  }
  if (mCameraInterpolation != kI_None) {
    const float ease = eases[mCameraInterpolation];
    out.mCameraOrientation = CQuaternion::Slerp(from.mCameraOrientation, mCameraOrientation, ease);
    out.mCameraDistance = rest * from.mCameraDistance + ease * mCameraDistance;
    out.mCameraAngle = rest * from.mCameraAngle + ease * mCameraAngle;
  }
  if (mPointInterpolation != kI_None) {
    out.mAreaPoint = CVector3f::Lerp(from.mAreaPoint, mAreaPoint, eases[mPointInterpolation]);
  }
  if (mDepthInterpolation != kI_None) {
    const float ease = eases[mDepthInterpolation];
    out.mDrawDepth1 = rest * from.mDrawDepth1 + ease * mDrawDepth1;
    out.mDrawDepth2 = rest * from.mDrawDepth2 + ease * mDrawDepth2;
  }
  if (mAlphaInterpolation != kI_None) {
    const float ease = eases[mAlphaInterpolation];
    out.mAlphaSurfaceVisited = rest * from.mAlphaSurfaceVisited + ease * mAlphaSurfaceVisited;
    out.mAlphaOutlineVisited = rest * from.mAlphaOutlineVisited + ease * mAlphaOutlineVisited;
    out.mAlphaSurfaceUnvisited = rest * from.mAlphaSurfaceUnvisited + ease * mAlphaSurfaceUnvisited;
    out.mAlphaOutlineUnvisited = rest * from.mAlphaOutlineUnvisited + ease * mAlphaOutlineUnvisited;
  }
  if (x98_ != kI_None) {
    const float ease = eases[x98_];
    out.x10_ = CQuaternion::Slerp(from.x10_, x10_, ease);
    out.x20_ = CVector3f::Lerp(from.x20_, x20_, ease);
  }
  if (x9c_ != kI_None) {
    const float ease = eases[x9c_];
    const float left = 1.f - ease;
    out.x2c_ = CVector2f(left * from.x2c_.GetX() + ease * x2c_.GetX(), left * from.x2c_.GetY() + ease * x2c_.GetY());
    out.x34_ = rest * from.x34_ + ease * x34_;
  }
}

void CMapRenderState::ClearInterpolationTypes() {
  x98_ = kI_None;
  x9c_ = kI_None;
  xa0_ = kI_None;
  mCameraInterpolation = kI_None;
  mPointInterpolation = kI_None;
  mDepthInterpolation = kI_None;
  mAlphaInterpolation = kI_None;
}

CInterpolator::CInterpolator() : mDuration(0.f), mTime(0.f) {}

void CInterpolator::Start(float duration) {
  mDuration = CMath::FastMax(0.f, duration);
  mTime = 0.f;
}

float CInterpolator::Update(float dt) {
  if (mTime < mDuration) {
    mTime = CMath::FastMin(mDuration, mTime + dt);
  }
  return GetLerpValue();
}

float CInterpolator::GetLerpValue() const { return mDuration > 0.f ? mTime / mDuration : 1.f; }

bool CInterpolator::IsInterpolating() const { return mDuration > 0.f && mTime < mDuration; }

SObjectRenderRange::SObjectRenderRange() : mFirst(0), mCount(0) {}

SObjectRenderRange::SObjectRenderRange(CInputStream& in) : mFirst(in.Get< uint >()), mCount(in.Get< uint >()) {}

SObjectRenderRange& SObjectRenderRange::Init(uint first, uint count) {
  mFirst = first;
  mCount = count;
  return *this;
}

void SObjectRenderRange::PutTo(COutputStream& out) const {
  out.WriteUint32(mFirst);
  out.WriteUint32(mCount);
}

SIndexRenderRange::SIndexRenderRange() : mFirst(0), mCount(0) {}

SIndexRenderRange::SIndexRenderRange(CInputStream& in) : mFirst(in.Get< ushort >()), mCount(in.Get< ushort >()) {}

SIndexRenderRange& SIndexRenderRange::Init(ushort first, ushort count) {
  mFirst = first;
  mCount = count;
  return *this;
}

void SIndexRenderRange::PutTo(COutputStream& out) const {
  out.WriteUint16(mFirst);
  out.WriteUint16(mCount);
}

COutlineIndexData::COutlineIndexData() : mIndices(2) {}

COutlineIndexData::COutlineIndexData(CInputStream& in) : mIndices(in) {}

COutlineIndexData::~COutlineIndexData() {}

void COutlineIndexData::PutTo(COutputStream& out) const { mIndices.PutTo(out); }

TIndices& COutlineIndexData::IndexBuffer(EOutlineRenderType type) { return mIndices[type]; }

const TIndices& COutlineIndexData::GetIndexBuffer(EOutlineRenderType type) const { return mIndices[type]; }

void COutlineIndexData::Init(const TIndexRanges& ranges) {
  for (int i = 0; i < 2; ++i) {
    mIndices[i].reserve(ranges[i].mCount);
  }
}

CSurfaceIndexData::CSurfaceIndexData() : mIndices(2) {}

CSurfaceIndexData::CSurfaceIndexData(CInputStream& in) : mIndices(in) {}

CSurfaceIndexData::~CSurfaceIndexData() {}

TIndices& CSurfaceIndexData::IndexBuffer(ESurfaceRenderType type) { return mIndices[type]; }

const TIndices& CSurfaceIndexData::GetIndexBuffer(ESurfaceRenderType type) const { return mIndices[type]; }

void CSurfaceIndexData::Init(const TIndexRanges& ranges) {
  for (int i = 0; i < 2; ++i) {
    mIndices[i].reserve(ranges[i].mCount);
  }
}

void CSurfaceIndexData::PutTo(COutputStream& out) const { mIndices.PutTo(out); }

COutlineIndexBuffers::COutlineIndexBuffers() : mBuffers(2) {}

TIndexBuffer& COutlineIndexBuffers::IndexBuffer(EOutlineRenderType type) { return mBuffers[type]; }

const TIndexBuffer& COutlineIndexBuffers::GetIndexBuffer(EOutlineRenderType type) const { return mBuffers[type]; }

CSurfaceIndexBuffers::CSurfaceIndexBuffers() : mBuffers(2) {}

TIndexBuffer& CSurfaceIndexBuffers::IndexBuffer(ESurfaceRenderType type) { return mBuffers[type]; }

const TIndexBuffer& CSurfaceIndexBuffers::GetIndexBuffer(ESurfaceRenderType type) const { return mBuffers[type]; }

CAreaRenderData::CAreaRenderData()
: mRenderIndex(-1)
, mBounds(CAABox::skInvertedBox)
, mVertexOffset(0)
, mSurfaceRanges(4, TIndexRanges(2))
, mOutlineRanges(2) {
  mViewDepths.resize_uninitialized(4);
}

CAreaRenderData::CAreaRenderData(int renderIndex, const CAABox& bounds, uint vertexOffset)
: mRenderIndex(renderIndex)
, mBounds(bounds)
, mVertexOffset(vertexOffset)
, mSurfaceRanges(4, TIndexRanges(2))
, mOutlineRanges(2) {
  mViewDepths.resize_uninitialized(4);
}

CAreaRenderData::CAreaRenderData(CInputStream& in)
: mRenderIndex(in.Get< int >())
, mBounds(in)
, mVertexOffset(in.Get< uint >())
, mSurfaceRanges(in)
, mOutlineRanges(in)
, mViewDepths(in) {}

CAreaRenderData::~CAreaRenderData() {}

void CAreaRenderData::PutTo(COutputStream& out) const {
  out.WriteInt32(mRenderIndex);
  mBounds.PutTo(out);
  out.WriteUint32(mVertexOffset);
  mSurfaceRanges.PutTo(out);
  mOutlineRanges.PutTo(out);
  mViewDepths.PutTo(out);
}

bool CAreaRenderData::IsValid() const { return mRenderIndex != 0xffff; }

void CAreaRenderData::SetSurfaceRange(EViewDirection direction, ESurfaceRenderType type, ushort first, ushort count) {
  mSurfaceRanges[direction][type].Init(first, count);
}

void CAreaRenderData::SetOutlineRange(EOutlineRenderType type, ushort first, ushort count) {
  mOutlineRanges[type].Init(first, count);
}

void CAreaRenderData::SetViewDepth(EViewDirection direction, float depth) { mViewDepths[direction] = depth; }

int CAreaRenderData::GetRenderIndex() const { return mRenderIndex; }

uint CAreaRenderData::GetVertexOffset() const { return mVertexOffset; }

const SIndexRenderRange& CAreaRenderData::GetRenderRange(EViewDirection direction, ESurfaceRenderType type) const {
  return mSurfaceRanges[direction][type];
}

const SIndexRenderRange& CAreaRenderData::GetRenderRange(EOutlineRenderType type) const {
  return mOutlineRanges[type];
}

CGuiMapResourceData::CGuiMapResourceData()
: mWorldAssetId(CObjectId::Invalid()), mBounds(CAABox::skInvertedBox) {}

CGuiMapResourceData::CGuiMapResourceData(CInputStream& in)
: mWorldAssetId(in), mBounds(in), mAreas(in), mVertices(in), mOutlines(in), mSurfaces(in) {}

CGuiMapResourceData::TAreas& CGuiMapResourceData::ReleaseAreaRenderDataVector() { return mAreas; }

CGuiMapResourceData::TVertices& CGuiMapResourceData::ReleaseVertexData() { return mVertices; }

COutlineIndexData& CGuiMapResourceData::ReleaseOutlineData() { return mOutlines; }

CGuiMapResourceData::TSurfaces& CGuiMapResourceData::ReleaseSurfaceData() { return mSurfaces; }

CMappableObjectData::CMappableObjectData(const TDoors& doors, const TIcons& icons, const TRangesTable& ranges)
: mDoors(doors), mIcons(icons), mRanges(ranges) {}

CMappableObjectData::TDoors& CMappableObjectData::ReleaseDoorInstanceData() { return mDoors; }

CMappableObjectData::TIcons& CMappableObjectData::ReleaseIconInstanceData() { return mIcons; }

CMappableObjectData::TRangesTable& CMappableObjectData::ReleaseObjectRangesTable() { return mRanges; }

static TIndexBuffer build_index_buffer(const TIndices& indices) {
  if (indices.size() < 1) {
    return TIndexBuffer();
  }
  const uint size = uint(indices.size()) * sizeof(ushort);
  rstl::auto_ptr< uchar > data(NEW uchar[size]);
  CBasics::FastMemCopy(data.get(), indices.data(), size);
  return CGraphicsUtil::BuildIndexBuffer(EBufferType(0), CGraphicsIndexBufferToken::kDT_Uint16, data, size);
}

static rstl::ncrc_ptr< CGraphicsVertexBufferToken >
build_vertex_buffer(const CGuiMapResourceData::TVertices& vertices) {
  const uint size = uint(vertices.size()) * sizeof(CVector3f);
  TVertexDataComponents components;
  components.reserve(1);
  components.emplace_back(0u, 0u, uint(sizeof(CVector3f)), kVDF_Float3, kVC_Position);
  rstl::auto_ptr< uchar > data(NEW uchar[size]);
  CBasics::FastMemCopy(data.get(), vertices.data(), size);
  return CGraphicsUtil::BuildVertexBuffer(components, data, vertices.size(), sizeof(CVector3f));
}

CGuiMapRenderData::CGuiMapRenderData()
: mValid(false), mWorldAssetId(CObjectId::Invalid()), mBounds(CAABox::skInvertedBox), mNoArea(0xffff, CAABox::skInvertedBox, 0), mSurfaces(4) {}

CGuiMapRenderData::~CGuiMapRenderData() {}

bool CGuiMapRenderData::IsValid() const { return mValid; }

void CGuiMapRenderData::Init(CGuiMapResourceData& data, CMappableObjectData& objects) {
  mWorldAssetId = data.GetWorldAssetId();
  mBounds = data.GetBounds();
  mAreas = rstl::move(data.ReleaseAreaRenderDataVector());
  mDoors = rstl::move(objects.ReleaseDoorInstanceData());
  mIcons = rstl::move(objects.ReleaseIconInstanceData());
  mObjectRanges = rstl::move(objects.ReleaseObjectRangesTable());
  CGuiMapResourceData::TVertices vertices(rstl::move(data.ReleaseVertexData()));
  mVertexBuffer = build_vertex_buffer(vertices);
  if (mVertexBuffer->GetVertexCount() == 0) {
    mValid = false;
  } else {
    mValid = mAreas.size() > 0;
    if (mValid) {
      const COutlineIndexData outlines(data.ReleaseOutlineData());
      for (int type = 0; type < kORT_Max; ++type) {
        const TIndexBuffer buffer = build_index_buffer(outlines.GetIndexBuffer(EOutlineRenderType(type)));
        mValid &= buffer.get() != nullptr && buffer->GetIndexCount() != 0;
        mOutlines.IndexBuffer(EOutlineRenderType(type)) = buffer;
      }
      const CGuiMapResourceData::TSurfaces surfaces(rstl::move(data.ReleaseSurfaceData()));
      for (int direction = 0; direction < kVD_Max; ++direction) {
        for (int type = 0; type < kSRT_Max; ++type) {
          const TIndexBuffer buffer =
              build_index_buffer(surfaces[direction].GetIndexBuffer(ESurfaceRenderType(type)));
          mValid &= buffer.get() != nullptr && buffer->GetIndexCount() != 0;
          mSurfaces[direction].IndexBuffer(ESurfaceRenderType(type)) = buffer;
        }
      }
    }
  }
}

int CGuiMapRenderData::GetAreaCount() const { return mAreas.size(); }

const CObjectId& CGuiMapRenderData::GetWorldAssetId() const { return mWorldAssetId; }

const rstl::ncrc_ptr< CGraphicsVertexBufferToken >& CGuiMapRenderData::GetVertexBuffer() const {
  return mVertexBuffer;
}

const TIndexBuffer& CGuiMapRenderData::GetIndexBuffer(EViewDirection direction, ESurfaceRenderType type) const {
  return mSurfaces[direction].GetIndexBuffer(type);
}

const TIndexBuffer& CGuiMapRenderData::GetIndexBuffer(EOutlineRenderType type) const {
  return mOutlines.GetIndexBuffer(type);
}

const CAreaRenderData& CGuiMapRenderData::GetAreaRenderRanges(int area) const { return mAreas[area]; }

const rstl::vector< CAreaRenderData >& CGuiMapRenderData::GetAreaRenderDataVector() const { return mAreas; }

int CGuiMapRenderData::GetDoorCount() const { return mDoors.size(); }

int CGuiMapRenderData::GetIconCount() const { return mIcons.size(); }

const SDoorInstance& CGuiMapRenderData::GetDoorInstance(int door) const { return mDoors[door]; }

const SIconInstance& CGuiMapRenderData::GetIconInstance(int icon) const { return mIcons[icon]; }

const SObjectRenderRange& CGuiMapRenderData::GetObjectRenderRange(int area, EObjectRenderType type) const {
  const CMappableObjectData::TRanges* ranges = mObjectRanges.find_sorted(area);
  if (ranges != nullptr) {
    return (*ranges)[type];
  }
  static const SObjectRenderRange skNone;
  return skNone;
}

CUniverseWorldResourceData::CUniverseWorldResourceData(
    const CObjectId& world, const rstl::vector< rstl::single_ptr< CTransform4f > >& areaTransforms,
    const TUniverseRenderColors& colors)
: mWorldAssetId(world), mTransform(1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f), mColors(colors) {
  mHexInstances.reserve(areaTransforms.size());
  for (rstl::vector< rstl::single_ptr< CTransform4f > >::const_iterator it = areaTransforms.begin();
       it != areaTransforms.end(); ++it) {
    const CTransform4f& transform = **it;
    mHexInstances.push_back(
        CVector4f(transform.Get(0, 3), transform.Get(1, 3), transform.Get(2, 3), transform.Get(2, 2)));
  }
}

CUniverseWorldResourceData::~CUniverseWorldResourceData() {}

bool CUniverseWorldResourceData::IsValid() const { return !mHexInstances.empty(); }

const CObjectId& CUniverseWorldResourceData::GetWorldAssetId() const { return mWorldAssetId; }

const CUniverseWorldResourceData::THexInstances& CUniverseWorldResourceData::GetHexInstanceData() const {
  return mHexInstances;
}

const CTransform4f& CUniverseWorldResourceData::GetWorldTransform() const { return mTransform; }

const SUniverseRenderColors& CUniverseWorldResourceData::GetRenderColors(EUniverseRenderType type) const {
  return mColors[type];
}

} // namespace NGuiMapFormat
