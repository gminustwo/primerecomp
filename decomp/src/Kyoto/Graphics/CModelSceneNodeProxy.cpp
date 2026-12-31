#include "Kyoto/Graphics/CModelSceneNodeProxy.hpp"

#include "Kyoto/Graphics/CModelSceneNode.hpp"
#include "Kyoto/Graphics/CRenderModel.hpp"
#include "Kyoto/Graphics/CSceneNodeMsg.hpp"
#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "Kyoto/Graphics/NModelFormat.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "rstl/auto_ptr.hpp"

CModelSceneNodeProxy* CModelSceneNodeProxy::Build(const rstl::ncrc_ptr< CSceneProxy >& scene, const CModelSceneNodeCreateData& createData,
    const CTransform4f& xf, bool active) {
  typedef CTemplatedRenderSceneNodeBuilder< CModelSceneNode, CModelSceneNodeCreateData, CModelSceneNodeData > TBuilder;
  rstl::ncrc_ptr< CModelSceneNodeData > data(new CModelSceneNodeData);
  rstl::auto_ptr< ISceneNodeBuilder > builder(new TBuilder(createData, data));
  TToken< CRenderModel > model(createData.mStore->GetObj(NModelFormat::build_model_tag(createData.mModel, createData.mArea)));
  return new CModelSceneNodeProxy(scene, builder, createData, data, xf, rstl::move(model), active);
}

CModelSceneNodeProxy::~CModelSceneNodeProxy() {}

CModelSceneNodeProxy::CModelSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene, const rstl::auto_ptr< ISceneNodeBuilder >& builder,
    const CModelSceneNodeCreateData&, const rstl::ncrc_ptr< CModelSceneNodeData >& data, const CTransform4f& xf,
    TToken< CRenderModel >&& model, bool active)
: CRenderSceneNodeProxy(scene, builder, data, xf, active), mModel(rstl::move(model)) {
  mModel.Lock();
}

void CModelSceneNodeProxy::PushTransferData() {
  CRenderSceneNodeProxy::PushTransferData();
  if (!IsActive()) {
    return;
  }
  CModelSceneNodeData& data = static_cast< CModelSceneNodeData& >(*GetSharedData());
  if (mDirty.GetBits() != 0) {
    data.mDirty = mDirty;
    if (mDirty.Has(CModelSceneNodeData::kDF_State)) {
      data.mState = mState;
    }
    if (mDirty.Has(CModelSceneNodeData::kDF_DataSources)) {
      NModelDataSourceInstanceCommandUtil::sync_commands_to_clones(mCommands, data.mCommands);
      for (int i = 0; i < mCommands.size(); ++i) {
        if (mDirtyDataSources.Has(CModelSceneNodeData::EDataSourceDirtyFlag(i))) {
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

void CModelSceneNodeProxy::AddMaterialVariableData(const NMaterialInstance::CVariableData& data) { mMaterialVariables.Add(data); }

const NMaterialInstance::CVariableDesc*
CModelSceneNodeProxy::GetMaterialVariableDesc(const NMaterialInstance::CVariableBindingKey& key) const {
  if (mModel.HasLoaded()) {
    const TLockedToken< CRenderModel > model(mModel);
    return model->GetMaterialCache().GetMaterialExternalVariableDesc(key);
  }
  return nullptr;
}

void CModelSceneNodeProxy::UpdateBakedLightingAtlasLookup(const NBakedLighting::SAtlasLookup& lookup) {
  SendMsg(CModelSceneNode::BuildUpdateBakedLightingAtlasLookupMsg(lookup));
}

// The functions of its templates that the game has.
template const rstl::enum_bit_field< CModelSceneNodeData::EDataSourceDirtyFlag, uint, CModelSceneNodeData::kDSDF_Last >
CModelSceneNodeProxy::BuildDataSourceUpdate(
    rstl::weak_ptr< NModelAnimUvDataSourceInstanceCommands::CSetAnimUvRateCommand >&);
template const rstl::enum_bit_field< CModelSceneNodeData::EDataSourceDirtyFlag, uint, CModelSceneNodeData::kDSDF_Last >
CModelSceneNodeProxy::BuildDataSourceUpdate(
    rstl::weak_ptr< NModelAnimUvDataSourceInstanceCommands::CSetAnimUvPhaseCommand >&);
template const rstl::enum_bit_field< CModelSceneNodeData::EDataSourceDirtyFlag, uint, CModelSceneNodeData::kDSDF_Last >
CModelSceneNodeProxy::BuildDataSourceUpdate(
    rstl::weak_ptr< NModelAnimUvDataSourceInstanceCommands::CSetAnimUvTimeCommand >&);
template const rstl::enum_bit_field< CModelSceneNodeData::EDataSourceDirtyFlag, uint, CModelSceneNodeData::kDSDF_Last >
CModelSceneNodeProxy::BuildDataSourceUpdate(
    rstl::weak_ptr< NVertAnimModelDataSourceInstanceCommands::CSetCoordCommand >&);

template class rstl::rc_ptr_private::rc_ptr_custom_delete_control_block<
    CModelSceneNodeProxy, rstl_pool::TPooledThreadAllocator< IAllocator::ECategory(6) >, void (*)(CSceneNodeProxy*),
    &NSceneNodeProxy::move_scene_node_proxy_to_graveyard >;
