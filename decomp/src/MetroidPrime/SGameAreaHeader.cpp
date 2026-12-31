#include "MetroidPrime/SGameAreaHeader.hpp"

#include "Kyoto/Streams/CInputStream.hpp"
#include "MetroidPrime/ScriptLoader/CScriptLoadContext.hpp"

namespace NGameArea {

SGameAreaHeader::SGameAreaHeader()
: mParentAssetId(CObjectId::Invalid())
, mRoomType(kRT_Room)
, x14_(1)
, mHasOcclusion(false)
, mOcclusionId(CObjectId::Invalid())
, mBlendPaletteIds{CObjectId::Invalid(), CObjectId::Invalid(), CObjectId::Invalid()}
, mLegacyPathfindingId(CObjectId::Invalid()) {}

SGameAreaHeader::SGameAreaHeader(CInputStream& in)
: mParentAssetId(in)
, mRoomType(ERoomType(in.ReadUint16()))
, x14_(in.ReadUint16())
, mHasOcclusion(in.ReadBool())
, mOcclusionId(in)
, mBlendPaletteIds{CObjectId(in), CObjectId(in), CObjectId(in)}
, mLegacyPathfindingId(in) {
  CScriptLoadContext context(nullptr, nullptr);
  SLdrProductionWorkStages::Load(mWorkStages, in, context);
}

SGameAreaHeader::SGameAreaHeader(const SGameAreaHeader& other)
: mParentAssetId(other.mParentAssetId)
, mRoomType(other.mRoomType)
, x14_(other.x14_)
, mHasOcclusion(other.mHasOcclusion)
, mOcclusionId(other.mOcclusionId)
, mBlendPaletteIds{other.mBlendPaletteIds[0], other.mBlendPaletteIds[1], other.mBlendPaletteIds[2]}
, mLegacyPathfindingId(other.mLegacyPathfindingId)
, mWorkStages(SLdrProductionWorkStages::MakeCopy(other.mWorkStages)) {}

SGameAreaHeader& SGameAreaHeader::operator=(const SGameAreaHeader& other) {
  if (this != &other) {
    mParentAssetId = other.mParentAssetId;
    mRoomType = other.mRoomType;
    x14_ = other.x14_;
    mHasOcclusion = other.mHasOcclusion;
    mOcclusionId = other.mOcclusionId;
    mBlendPaletteIds[0] = other.mBlendPaletteIds[0];
    mBlendPaletteIds[1] = other.mBlendPaletteIds[1];
    mBlendPaletteIds[2] = other.mBlendPaletteIds[2];
    mLegacyPathfindingId = other.mLegacyPathfindingId;
    mWorkStages = SLdrProductionWorkStages::MakeCopy(other.mWorkStages);
  }
  return *this;
}

} // namespace NGameArea
