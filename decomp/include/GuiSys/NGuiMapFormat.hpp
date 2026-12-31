#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Graphics/CGraphicsIndexBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CAABox2i.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "rstl/key_value_vector.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;
class COutputStream;

// The map's data: its surfaces and outlines, the doors and icons on it, and how it is shown.
namespace NGuiMapFormat {

typedef rstl::tracked_allocator< IAllocator::ECategory(6), IAllocator::EHint(0), 8 > TMapAllocator;

struct SObjectRenderRange {
  SObjectRenderRange();
  SObjectRenderRange(CInputStream& in);
  SObjectRenderRange& Init(uint first, uint count); // what it returns is a guess
  void PutTo(COutputStream& out) const;

  uint mFirst;
  uint mCount;
};
CHECK_SIZEOF(SObjectRenderRange, 0x8);

struct SDoorInstance {
  CTransform4f mTransform;
  CColor4f mColor;
};
CHECK_SIZEOF(SDoorInstance, 0x40);

struct SIconInstance {
  CVector3f mPosition;
  int mIcon;
  int mAreaIndex;
};
CHECK_SIZEOF(SIconInstance, 0x14);

// The doors and icons of all rooms.
class CMappableObjectData {
public:
  typedef rstl::vector< SDoorInstance, TMapAllocator > TDoors;
  typedef rstl::vector< SIconInstance, TMapAllocator > TIcons;
  // By room: the doors, the icons, and what is neither.
  typedef rstl::reserved_vector< SObjectRenderRange, 3 > TRanges;
  typedef rstl::key_value_vector< int, TRanges, rstl::less< int >, TMapAllocator > TRangesTable;

  CMappableObjectData(const TDoors& doors, const TIcons& icons, const TRangesTable& ranges);

  TDoors& ReleaseDoorInstanceData();
  TIcons& ReleaseIconInstanceData();
  TRangesTable& ReleaseObjectRangesTable();

private:
  TDoors mDoors;
  TIcons mIcons;
  TRangesTable mRanges;
};
CHECK_SIZEOF(CMappableObjectData, 0x48);

// The values' names of these five are guesses.
enum EViewDirection { kVD_0, kVD_1, kVD_2, kVD_3, kVD_Max };
enum ESurfaceRenderType { kSRT_0, kSRT_1, kSRT_Max };
enum EOutlineRenderType { kORT_0, kORT_1, kORT_Max };
enum EObjectRenderType { kOBT_Door, kOBT_Icon, kOBT_Other, kOBT_Max };
enum EUniverseRenderType { kURT_0, kURT_1, kURT_Max };

struct SIndexRenderRange {
  SIndexRenderRange();
  SIndexRenderRange(CInputStream& in);
  SIndexRenderRange& Init(ushort first, ushort count); // what it returns is a guess
  void PutTo(COutputStream& out) const;

  ushort mFirst;
  ushort mCount;
};
CHECK_SIZEOF(SIndexRenderRange, 0x4);

typedef rstl::vector< ushort > TIndices;
typedef rstl::reserved_vector< SIndexRenderRange, 2 > TIndexRanges;
typedef rstl::ncrc_ptr< CGraphicsIndexBufferToken > TIndexBuffer;

class COutlineIndexData {
public:
  COutlineIndexData();
  COutlineIndexData(CInputStream& in);
  ~COutlineIndexData();
  void PutTo(COutputStream& out) const;

  TIndices& IndexBuffer(EOutlineRenderType type);
  const TIndices& GetIndexBuffer(EOutlineRenderType type) const;
  void Init(const TIndexRanges& ranges);

private:
  rstl::reserved_vector< TIndices, 2 > mIndices;
};
CHECK_SIZEOF(COutlineIndexData, 0x28);

class CSurfaceIndexData {
public:
  CSurfaceIndexData();
  CSurfaceIndexData(CInputStream& in);
  // From end to end, as the game copies such lists: a count below 0 would not be an empty one.
  inline CSurfaceIndexData(const CSurfaceIndexData& other) : mIndices(other.mIndices.begin(), other.mIndices.end()) {}
  ~CSurfaceIndexData();

  TIndices& IndexBuffer(ESurfaceRenderType type);
  const TIndices& GetIndexBuffer(ESurfaceRenderType type) const;
  void Init(const TIndexRanges& ranges);
  void PutTo(COutputStream& out) const;

private:
  rstl::reserved_vector< TIndices, 2 > mIndices;
};
CHECK_SIZEOF(CSurfaceIndexData, 0x28);

class COutlineIndexBuffers {
public:
  COutlineIndexBuffers();

  TIndexBuffer& IndexBuffer(EOutlineRenderType type);
  const TIndexBuffer& GetIndexBuffer(EOutlineRenderType type) const;

private:
  rstl::reserved_vector< TIndexBuffer, 2 > mBuffers;
};
CHECK_SIZEOF(COutlineIndexBuffers, 0x28);

class CSurfaceIndexBuffers {
public:
  CSurfaceIndexBuffers();

  TIndexBuffer& IndexBuffer(ESurfaceRenderType type);
  const TIndexBuffer& GetIndexBuffer(ESurfaceRenderType type) const;

private:
  rstl::reserved_vector< TIndexBuffer, 2 > mBuffers;
};
CHECK_SIZEOF(CSurfaceIndexBuffers, 0x28);

// Which part of the buffers a room is.
class CAreaRenderData {
public:
  CAreaRenderData();
  CAreaRenderData(int renderIndex, const CAABox& bounds, uint vertexOffset);
  CAreaRenderData(CInputStream& in);
  ~CAreaRenderData();
  void PutTo(COutputStream& out) const;

  bool IsValid() const;
  void SetSurfaceRange(EViewDirection direction, ESurfaceRenderType type, ushort first, ushort count);
  void SetOutlineRange(EOutlineRenderType type, ushort first, ushort count);
  void SetViewDepth(EViewDirection direction, float depth);
  int GetRenderIndex() const;
  uint GetVertexOffset() const;
  const SIndexRenderRange& GetRenderRange(EViewDirection direction, ESurfaceRenderType type) const;
  const SIndexRenderRange& GetRenderRange(EOutlineRenderType type) const;

  inline const CAABox& GetBounds() const { return mBounds; }
  inline float GetViewDepth(EViewDirection direction) const { return mViewDepths[direction]; }

private:
  int mRenderIndex; // 0xffff: none
  CAABox mBounds;
  uint mVertexOffset;
  rstl::reserved_vector< TIndexRanges, 4 > mSurfaceRanges;
  TIndexRanges mOutlineRanges;
  rstl::reserved_vector< float, 4 > mViewDepths;
};
CHECK_SIZEOF(CAreaRenderData, 0x74);

// The map of a level as it is in the files.
class CGuiMapResourceData {
public:
  typedef rstl::vector< CAreaRenderData > TAreas;
  typedef rstl::vector< CVector3f > TVertices;
  typedef rstl::reserved_vector< CSurfaceIndexData, 4 > TSurfaces;

  CGuiMapResourceData();
  CGuiMapResourceData(CInputStream& in);
  CGuiMapResourceData(const CGuiMapResourceData& other) = default;
  CGuiMapResourceData(CGuiMapResourceData&& other) = default;

  TAreas& ReleaseAreaRenderDataVector();
  TVertices& ReleaseVertexData();
  COutlineIndexData& ReleaseOutlineData();
  TSurfaces& ReleaseSurfaceData();

  inline const CObjectId& GetWorldAssetId() const { return mWorldAssetId; }
  inline const CAABox& GetBounds() const { return mBounds; }

private:
  CObjectId mWorldAssetId;
  CAABox mBounds;
  TAreas mAreas;
  TVertices mVertices;
  COutlineIndexData mOutlines;
  TSurfaces mSurfaces; // by direction
};
CHECK_SIZEOF(CGuiMapResourceData, 0x118);

// The same, in the graphics card's memory.
class CGuiMapRenderData {
public:
  CGuiMapRenderData();
  ~CGuiMapRenderData();

  bool IsValid() const;
  void Init(CGuiMapResourceData& data, CMappableObjectData& objects);
  int GetAreaCount() const;
  const CObjectId& GetWorldAssetId() const;
  const rstl::ncrc_ptr< CGraphicsVertexBufferToken >& GetVertexBuffer() const;
  const TIndexBuffer& GetIndexBuffer(EViewDirection direction, ESurfaceRenderType type) const;
  const TIndexBuffer& GetIndexBuffer(EOutlineRenderType type) const;
  const CAreaRenderData& GetAreaRenderRanges(int area) const;
  const rstl::vector< CAreaRenderData >& GetAreaRenderDataVector() const;
  int GetDoorCount() const;
  int GetIconCount() const;
  const SDoorInstance& GetDoorInstance(int door) const;
  const SIconInstance& GetIconInstance(int icon) const;
  const SObjectRenderRange& GetObjectRenderRange(int area, EObjectRenderType type) const;

private:
  bool mValid;
  CObjectId mWorldAssetId;
  CAABox mBounds;
  rstl::vector< CAreaRenderData > mAreas;
  CAreaRenderData mNoArea; // guess
  rstl::ncrc_ptr< CGraphicsVertexBufferToken > mVertexBuffer;
  COutlineIndexBuffers mOutlines;
  rstl::reserved_vector< CSurfaceIndexBuffers, 4 > mSurfaces;
  CMappableObjectData::TDoors mDoors;
  CMappableObjectData::TIcons mIcons;
  CMappableObjectData::TRangesTable mObjectRanges;
};
CHECK_SIZEOF(CGuiMapRenderData, 0x1e0);

struct SUniverseRenderColors {
  inline SUniverseRenderColors() : mSurface(1.f, 1.f, 1.f, 1.f), mOutline(1.f, 1.f, 1.f, 1.f) {}

  CColor4f mSurface; // the names are guesses
  CColor4f mOutline;
};
typedef rstl::reserved_vector< SUniverseRenderColors, 2 > TUniverseRenderColors;

// A world on the map of all worlds.
class CUniverseWorldResourceData {
public:
  typedef rstl::vector< CVector4f, TMapAllocator > THexInstances;

  CUniverseWorldResourceData(const CObjectId& world,
                             const rstl::vector< rstl::single_ptr< CTransform4f > >& areaTransforms,
                             const TUniverseRenderColors& colors);
  ~CUniverseWorldResourceData();

  bool IsValid() const;
  const CObjectId& GetWorldAssetId() const;
  const THexInstances& GetHexInstanceData() const;
  const CTransform4f& GetWorldTransform() const;
  const SUniverseRenderColors& GetRenderColors(EUniverseRenderType type) const;

private:
  CObjectId mWorldAssetId;
  THexInstances mHexInstances;
  CTransform4f mTransform;
  TUniverseRenderColors mColors;
};
CHECK_SIZEOF(CUniverseWorldResourceData, 0x98);

enum EState { kS_MiniMap, kS_WorldMap, kS_Universe }; // the names are guesses

// The time from one state to the next.
class CInterpolator {
public:
  CInterpolator();

  void Start(float duration);
  float Update(float dt);
  float GetLerpValue() const;
  bool IsInterpolating() const;

private:
  float mDuration;
  float mTime;
};
CHECK_SIZEOF(CInterpolator, 0x8);

// What the GameCube game's CAutoMapper::SAutoMapperRenderState was. Most names are from there or guesses.
class CMapRenderState {
public:
  enum EInterpolation { kI_None, kI_Linear, kI_Out, kI_In, kI_InOut, kI_Max };

  CMapRenderState();

  void Update(const CMapRenderState& from, float t, CMapRenderState& out);
  void ClearInterpolationTypes();

  CAABox2i mViewport;
  CQuaternion x10_;
  CVector3f x20_;
  CVector2f x2c_;
  float x34_;
  float x38_;
  CVector4f x3c_;
  CVector4f x4c_;
  CQuaternion mCameraOrientation;
  float mCameraDistance;
  float mCameraAngle;
  CVector3f mAreaPoint;
  float mDrawDepth1;
  float mDrawDepth2;
  float mAlphaSurfaceVisited;
  float mAlphaOutlineVisited;
  float mAlphaSurfaceUnvisited;
  float mAlphaOutlineUnvisited;
  EInterpolation x98_; // of x10_ and x20_
  EInterpolation x9c_; // of x2c_ and x34_
  EInterpolation xa0_; // of x38_
  EInterpolation mCameraInterpolation;
  EInterpolation mPointInterpolation;
  EInterpolation mDepthInterpolation;
  EInterpolation mAlphaInterpolation;
  int mPlayerAreaIndex;
  int xb8_[5]; // the first is guessed to be the selected area
  // How much is seen of the map, the map of all worlds, the player's icon and the place of a hint. Guesses.
  float mMapAlpha;
  float mUniverseAlpha;
  float mSamusAlpha;
  float mBeaconAlpha;
};
CHECK_SIZEOF(CMapRenderState, 0xdc);

} // namespace NGuiMapFormat
