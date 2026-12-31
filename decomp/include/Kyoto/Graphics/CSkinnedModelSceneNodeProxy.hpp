#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Animation/CAnimRenderData.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CModelRenderState.hpp"
#include "Kyoto/Graphics/CModelSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/CRenderSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CSkinnedModelSceneNodeData.hpp"
#include "Kyoto/Graphics/ModelDataSourceInstanceCommands.hpp"
#include "Kyoto/Materials/NMaterialInstance.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/shared_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CRenderSkinnedModel;

// A model with bones in a scene.
class CSkinnedModelSceneNodeProxy : public CRenderSceneNodeProxy {
public:
  typedef rstl::enum_bit_field< NSkinnedModelSceneNode::EDataSourceDirtyFlag, uint, NSkinnedModelSceneNode::kDSDF_Last >
      TDataSourceDirtyFlags;
  enum ESkinningType { kST_Unknown0, kST_Unknown1 }; // 0: not in the shaders

  static CSkinnedModelSceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                            const CModelSceneNodeCreateData& createData, const CTransform4f& xf,
                                            bool active, ESkinningType skinning,
                                            NSkinnedModelSceneNode::ERenderBoundsSpace boundsSpace);
  CSkinnedModelSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                              const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                              const CModelSceneNodeCreateData& createData,
                              const rstl::ncrc_ptr< CSkinnedModelSceneNodeData >& data, const CTransform4f& xf,
                              TToken< CRenderSkinnedModel >&& model, bool active, ESkinningType skinning,
                              NSkinnedModelSceneNode::ERenderBoundsSpace boundsSpace);
  ~CSkinnedModelSceneNodeProxy() override;
  void PushTransferData() override;

  void SetCharRenderData(const CAnimRenderDataRef& data);
  void AddMaterialVariableData(const NMaterialInstance::CVariableData& data);
  const NMaterialInstance::CVariableDesc* GetMaterialVariableDesc(const NMaterialInstance::CVariableBindingKey& key) const;
  // Keeps the command, for whenever it is signaled. The answer is its bit, or none without a command.
  TDataSourceDirtyFlags AddDataSourceUpdate(rstl::strong_ptr< IModelDataSourceInstanceCommand >&& command);
  void SignalDataSourceUpdate(const TDataSourceDirtyFlags& flags);
  void SendDataSourceCommand(rstl::ncrc_ptr< IModelDataSourceInstanceCommand >&& command); // for once
  // The other one, of the same character, is to be drawn alike.
  void SyncProperties(CSkinnedModelSceneNodeProxy& other) const;

  // Makes a command, with only a weak pointer to it for who asks.
  template < typename T, typename... Args >
  const rstl::enum_bit_field< NSkinnedModelSceneNode::EDataSourceDirtyFlag, uint, NSkinnedModelSceneNode::kDSDF_Last >
  BuildDataSourceUpdate(rstl::weak_ptr< T >& result, Args&&... args) {
    rstl::strong_ptr< T > command = rstl::make_strong< T, T >(rstl::forward< Args >(args)...);
    result = command;
    return AddDataSourceUpdate(rstl::move(command));
  }

  // The game inlines it; the name is a guess.
  inline CModelRenderState& RenderState() {
    mDirty.Set(CModelSceneNodeData::kDF_State, true);
    return mState;
  }

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

private:
  CAnimRenderDataRef mCharRenderData;
  CModelSceneNodeData::TDirtyFlags mDirty;
  CModelRenderState mState;
  TDataSourceDirtyFlags mDirtyDataSources;
  rstl::vector< rstl::strong_ptr< IModelDataSourceInstanceCommand > > mCommands;
  rstl::vector< rstl::ncrc_ptr< IModelDataSourceInstanceCommand > > mSentCommands;
  NMaterialInstance::CVariableDataTransfer mMaterialVariables;
  TToken< CRenderSkinnedModel > mModel;
  NSkinnedModelSceneNode::ERenderBoundsSpace mBoundsSpace;
};
CHECK_SIZEOF(CSkinnedModelSceneNodeProxy, 0x138);
