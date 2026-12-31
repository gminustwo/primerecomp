#pragma once

#include "Kyoto/Graphics/CModelRenderState.hpp"
#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "Kyoto/Graphics/ModelDataSourceInstanceCommands.hpp"
#include "Kyoto/Materials/NMaterialInstance.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// What the game's side leaves for a model's node. The names of the fields are guesses.
class CModelSceneNodeData : public CRenderSceneNodeData {
public:
  enum EDirtyFlag { kDF_State, kDF_DataSources, kDF_Commands, kDF_Last = 8 }; // the names are guesses
  enum EDataSourceDirtyFlag { kDSDF_Last = 32 };
  typedef rstl::enum_bit_field< EDirtyFlag, uchar, kDF_Last > TDirtyFlags;
  typedef rstl::enum_bit_field< EDataSourceDirtyFlag, uint, kDSDF_Last > TDataSourceDirtyFlags;
  typedef rstl::vector< rstl::ncrc_ptr< IModelDataSourceInstanceCommand > > TCommands;

  CModelSceneNodeData();
  ~CModelSceneNodeData() override;

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }

  TDirtyFlags mDirty;
  CModelRenderState mState;
  TDataSourceDirtyFlags mDirtyDataSources; // which of the kept commands
  TCommands mCommands;
  TCommands mNewCommands; // for once
  NMaterialInstance::CVariableDataTransfer mMaterialVariables;
};
CHECK_SIZEOF(CModelSceneNodeData, 0xc0);
CHECK_OFFSETOF(CModelSceneNodeData, mDirty, 0x3e);
CHECK_OFFSETOF(CModelSceneNodeData, mCommands, 0x90);
