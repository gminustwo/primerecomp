#include "Kyoto/Graphics/CSkinnedModelSceneNodeProxy.hpp"

#include "Kyoto/Graphics/CRenderSkinnedModel.hpp"
#include "Kyoto/Graphics/CSkinnedModelSceneNode.hpp"
#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "Kyoto/Graphics/NModelFormat.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/reserve_more.hpp"

CSkinnedModelSceneNodeProxy* CSkinnedModelSceneNodeProxy::Build(const rstl::ncrc_ptr< CSceneProxy >& scene, const CModelSceneNodeCreateData& createData,
    const CTransform4f& xf, bool active, ESkinningType skinning,
    NSkinnedModelSceneNode::ERenderBoundsSpace boundsSpace) {
  typedef CTemplatedRenderSceneNodeBuilder< CSkinnedModelSceneNode, CModelSceneNodeCreateData, CSkinnedModelSceneNodeData > TBuilder;
  rstl::ncrc_ptr< CSkinnedModelSceneNodeData > data = rstl::make_ncrc_ptr< CSkinnedModelSceneNodeData >();
  rstl::auto_ptr< ISceneNodeBuilder > builder(new TBuilder(createData, data));
  TToken< CRenderSkinnedModel > model(createData.mStore->GetObj(NModelFormat::build_skinned_model_tag(createData.mModel, createData.mArea)));
  return new CSkinnedModelSceneNodeProxy(scene, builder, createData, data, xf, rstl::move(model), active, skinning, boundsSpace);
}

CSkinnedModelSceneNodeProxy::~CSkinnedModelSceneNodeProxy() {}

CSkinnedModelSceneNodeProxy::CSkinnedModelSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene, const rstl::auto_ptr< ISceneNodeBuilder >& builder,
    const CModelSceneNodeCreateData&, const rstl::ncrc_ptr< CSkinnedModelSceneNodeData >& data, const CTransform4f& xf,
    TToken< CRenderSkinnedModel >&& model, bool active, ESkinningType skinning,
    NSkinnedModelSceneNode::ERenderBoundsSpace boundsSpace)
: CRenderSceneNodeProxy(scene, builder, data, xf, active), mModel(rstl::move(model)), mBoundsSpace(boundsSpace) {
  mModel.Lock();
  if (skinning == kST_Unknown0) {
    mState.mOverrides |= CModelRenderState::kOM_SkinOnCpu;
    static_cast< CSkinnedModelSceneNodeData* >(GetSharedData())->mState = mState;
  }
}

void CSkinnedModelSceneNodeProxy::PushTransferData() {
  CRenderSceneNodeProxy::PushTransferData();
  CSkinnedModelSceneNodeData& data = static_cast< CSkinnedModelSceneNodeData& >(*GetSharedData());
  data.mCharRenderData = mCharRenderData;
  data.mBoundsSpace = mBoundsSpace;
  if (!IsActive()) {
    return;
  }
  if (mDirty.GetBits() != 0) {
    data.mDirty = mDirty;
    if (mDirty.Has(CModelSceneNodeData::kDF_State)) {
      data.mState = mState;
    }
    if (mDirty.Has(CModelSceneNodeData::kDF_DataSources)) {
      NModelDataSourceInstanceCommandUtil::sync_commands_to_clones(mCommands, data.mCommands);
      for (int i = 0; i < mCommands.size(); ++i) {
        if (mDirtyDataSources.Has(NSkinnedModelSceneNode::EDataSourceDirtyFlag(i))) {
          mCommands[i]->CopyToClone(*data.mCommands[i]);
        }
      }
      data.mDirtyDataSources = mDirtyDataSources;
      mDirtyDataSources = TDataSourceDirtyFlags();
    }
    if (mDirty.Has(CModelSceneNodeData::kDF_Commands)) {
      if (data.mNewCommands.empty()) {
        data.mNewCommands = rstl::move(mSentCommands);
      } else {
        data.mNewCommands.insert_into(data.mNewCommands.end(), ulong(mSentCommands.end() - mSentCommands.begin()),
                                      mSentCommands.begin());
        mSentCommands.clear();
      }
    }
    mDirty = CModelSceneNodeData::TDirtyFlags();
  }
  mMaterialVariables.TransferTo(data.mMaterialVariables);
}

void CSkinnedModelSceneNodeProxy::AddMaterialVariableData(const NMaterialInstance::CVariableData& data) { mMaterialVariables.Add(data); }

const NMaterialInstance::CVariableDesc*
CSkinnedModelSceneNodeProxy::GetMaterialVariableDesc(const NMaterialInstance::CVariableBindingKey& key) const {
  if (mModel.HasLoaded()) {
    const TLockedToken< CRenderSkinnedModel > model(mModel);
    return model->GetMaterialCache().GetMaterialExternalVariableDesc(key);
  }
  return nullptr;
}

void CSkinnedModelSceneNodeProxy::SetCharRenderData(const CAnimRenderDataRef& data) { mCharRenderData = data; }

void CSkinnedModelSceneNodeProxy::SyncProperties(CSkinnedModelSceneNodeProxy& other) const {
  CopyDrawFlagsTo(other);
  other.mDirty = CModelSceneNodeData::TDirtyFlags(0xff);
  other.mState = mState;
  other.mDirtyDataSources = TDataSourceDirtyFlags(0xffffffff);
  for (const rstl::strong_ptr< IModelDataSourceInstanceCommand >& command : other.mCommands) {
    for (const rstl::strong_ptr< IModelDataSourceInstanceCommand >& mine : mCommands) {
      if (mine->GetDestination() == command->GetDestination() && mine->GetCommandType() == command->GetCommandType()) {
        mine->CopyToClone(*command);
        break;
      }
    }
  }
}

CSkinnedModelSceneNodeProxy::TDataSourceDirtyFlags
CSkinnedModelSceneNodeProxy::AddDataSourceUpdate(rstl::strong_ptr< IModelDataSourceInstanceCommand >&& command) {
  if (command.get() == nullptr) {
    return TDataSourceDirtyFlags();
  }
  const TDataSourceDirtyFlags flag(uint(1ul << mCommands.size()));
  SignalDataSourceUpdate(flag);
  rstl::reserve_more(mCommands, 1);
  mCommands.push_back(rstl::move(command));
  return flag;
}

void CSkinnedModelSceneNodeProxy::SignalDataSourceUpdate(const TDataSourceDirtyFlags& flags) {
  mDirty.Set(CModelSceneNodeData::kDF_DataSources, true);
  mDirtyDataSources = TDataSourceDirtyFlags(mDirtyDataSources.GetBits() | flags.GetBits());
}

void CSkinnedModelSceneNodeProxy::SendDataSourceCommand(rstl::ncrc_ptr< IModelDataSourceInstanceCommand >&& command) {
  if (command.get() == nullptr) {
    return;
  }
  mDirty.Set(CModelSceneNodeData::kDF_Commands, true);
  rstl::reserve_more(mSentCommands, 1);
  mSentCommands.push_back(rstl::move(command));
}

// The functions of its templates that the game has.
template const rstl::enum_bit_field< NSkinnedModelSceneNode::EDataSourceDirtyFlag, uint,
                                     NSkinnedModelSceneNode::kDSDF_Last >
CSkinnedModelSceneNodeProxy::BuildDataSourceUpdate(
    rstl::weak_ptr< NModelAnimUvDataSourceInstanceCommands::CSetAnimUvRateCommand >&);
template const rstl::enum_bit_field< NSkinnedModelSceneNode::EDataSourceDirtyFlag, uint,
                                     NSkinnedModelSceneNode::kDSDF_Last >
CSkinnedModelSceneNodeProxy::BuildDataSourceUpdate(
    rstl::weak_ptr< NModelAnimUvDataSourceInstanceCommands::CSetAnimUvPhaseCommand >&);

template class rstl::rc_ptr_private::rc_ptr_custom_delete_control_block<
    CSkinnedModelSceneNodeProxy, rstl_pool::TPooledThreadAllocator< IAllocator::ECategory(6) >,
    void (*)(CSceneNodeProxy*), &NSceneNodeProxy::move_scene_node_proxy_to_graveyard >;
