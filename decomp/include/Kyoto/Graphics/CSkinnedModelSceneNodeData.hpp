#pragma once

#include "Kyoto/Animation/CAnimRenderData.hpp"
#include "Kyoto/Graphics/CModelRenderState.hpp"
#include "Kyoto/Graphics/CModelSceneNodeData.hpp"
#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "Kyoto/Graphics/ModelDataSourceInstanceCommands.hpp"
#include "Kyoto/Materials/NMaterialInstance.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

namespace NSkinnedModelSceneNode {
enum EDataSourceDirtyFlag { kDSDF_Last = 32 };
enum ERenderBoundsSpace : uchar { kRBS_Unknown0, kRBS_Unknown1 }; // relative to the model; or not
}

// The same for a model with bones.
class CSkinnedModelSceneNodeData : public CRenderSceneNodeData {
public:
  typedef rstl::enum_bit_field< NSkinnedModelSceneNode::EDataSourceDirtyFlag, uint, NSkinnedModelSceneNode::kDSDF_Last >
      TDataSourceDirtyFlags;

  CSkinnedModelSceneNodeData();
  ~CSkinnedModelSceneNodeData() override;

  CModelSceneNodeData::TDirtyFlags mDirty;
  CModelRenderState mState;
  CAnimRenderDataRef mCharRenderData;
  TDataSourceDirtyFlags mDirtyDataSources;
  CModelSceneNodeData::TCommands mCommands;
  CModelSceneNodeData::TCommands mNewCommands;
  NMaterialInstance::CVariableDataTransfer mMaterialVariables;
  NSkinnedModelSceneNode::ERenderBoundsSpace mBoundsSpace; // of the character's bounds; never set by the constructor
};
CHECK_SIZEOF(CSkinnedModelSceneNodeData, 0xd0);
