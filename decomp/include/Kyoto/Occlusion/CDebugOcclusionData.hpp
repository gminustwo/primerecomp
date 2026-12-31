#pragma once

#include "Kyoto/Occlusion/NOcclusion.hpp"

namespace NOcclusion {

// Why something is always visible, and what it costs: the names are guesses.
enum EVisibilityMode { kVM_Unknown0, kVM_Unknown1, kVM_Unknown2, kVM_Unknown3, kVM_Unknown4, kVM_Cost };
enum EVisibilityCost { kVC_None, kVC_Medium, kVC_High };

// A byte of flags for each thing, for the people who built the rooms.
class CDebugOcclusionData {
public:
  typedef rstl::vector< uchar, TAllocator > TFlags; // the name is a guess

  CDebugOcclusionData();
  explicit CDebugOcclusionData(CInputStream& in);

  void PutTo(COutputStream& out) const;
  void Initialize(uint sceneCount, uint gameCount);
  const TFlags& GetSceneDebugData(ESceneQueryUsage usage);
  TFlags& SceneDebugData(ESceneQueryUsage usage);
  void SetDebugFlag(ESceneQueryUsage usage, ushort item, EVisibilityMode mode, EVisibilityCost cost);
  bool HasDebugFlag(ESceneQueryUsage usage, ushort item, EVisibilityMode mode);

private:
  rstl::reserved_vector< TFlags, kSQU_Count > mFlags;
};
CHECK_SIZEOF(CDebugOcclusionData, 0x28);

} // namespace NOcclusion
