#include "Kyoto/Occlusion/CDebugOcclusionData.hpp"

namespace NOcclusion {

static const uchar skModeFlags[] = {1, 2, 4, 8, 0x10, 0xc0};
static const uchar skCostFlags[] = {0, 0x40, 0x80};

CDebugOcclusionData::CDebugOcclusionData() : mFlags(kSQU_Count) {}

CDebugOcclusionData::CDebugOcclusionData(CInputStream& in) : mFlags(in) {}

void CDebugOcclusionData::PutTo(COutputStream& out) const { mFlags.PutTo(out); }

void CDebugOcclusionData::Initialize(uint sceneCount, uint gameCount) {
  if (sceneCount != 0) {
    mFlags[kSQU_Scene].resize(sceneCount);
  }
  if (gameCount != 0) {
    mFlags[kSQU_Game].resize(gameCount);
  }
}

const CDebugOcclusionData::TFlags& CDebugOcclusionData::GetSceneDebugData(ESceneQueryUsage usage) {
  return mFlags[usage];
}

CDebugOcclusionData::TFlags& CDebugOcclusionData::SceneDebugData(ESceneQueryUsage usage) { return mFlags[usage]; }

void CDebugOcclusionData::SetDebugFlag(ESceneQueryUsage usage, ushort item, EVisibilityMode mode,
                                       EVisibilityCost cost) {
  mFlags[usage][item] |= mode == kVM_Cost ? skCostFlags[cost] : skModeFlags[mode];
}

bool CDebugOcclusionData::HasDebugFlag(ESceneQueryUsage usage, ushort item, EVisibilityMode mode) {
  return (mFlags[usage][item] & skModeFlags[mode]) != 0;
}

} // namespace NOcclusion
