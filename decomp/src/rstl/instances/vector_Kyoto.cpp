// Written by tools/instances.py: the game has these wherever they were first used.
#include "Kyoto/Alloc/IAllocator.hpp"
#include "Kyoto/Alloc/TPooledThreadAllocator.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CEvalId.hpp"
#include "Kyoto/Animation/CharacterCommon.hpp"
#include "Kyoto/Audio/CAudioEmitterData.hpp"
#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/Audio/CAudioMIDI.hpp"
#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Audio/CAudioSampleBankEntry.hpp"
#include "Kyoto/Audio/CAudioSamplerVoice.hpp"
#include "Kyoto/Audio/CAudioSoundEffect.hpp"
#include "Kyoto/Audio/CSamplerVoiceBank.hpp"
#include "Kyoto/Audio/ISampleBankResource.hpp"
#include "Kyoto/Audio/NAxalAcoustics.hpp"
#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CGuid.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CBakedLightingProbeBin.hpp"
#include "Kyoto/Graphics/CContextSceneNode.hpp"
#include "Kyoto/Graphics/CGraphicsPoolAllocator.hpp"
#include "Kyoto/Graphics/CGraphicsTextureBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Graphics/CLightSceneNode.hpp"
#include "Kyoto/Graphics/CModelSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/CRenderMesh.hpp"
#include "Kyoto/Graphics/CRenderModel.hpp"
#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "Kyoto/Graphics/CScalableRenderTargetTexture.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSceneNodeHandle.hpp"
#include "Kyoto/Graphics/CShader.hpp"
#include "Kyoto/Graphics/CSkinnedModelSceneNode.hpp"
#include "Kyoto/Graphics/ModelDataSourceInstanceCommands.hpp"
#include "Kyoto/Graphics/NHardwareOcclusion.hpp"
#include "Kyoto/Graphics/NRenderMemory.hpp"
#include "Kyoto/Graphics/NTextureStreaming.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/Graphics/SRenderPass_Deferred_LightTile.hpp"
#include "Kyoto/Input/CVibration.hpp"
#include "Kyoto/Materials/CCompositeFeatureInstance.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/CShaderVariable.hpp"
#include "Kyoto/Materials/CShadowMaterialData.hpp"
#include "Kyoto/Materials/NMaterialFormat.hpp"
#include "Kyoto/Materials/NMaterialInstance.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CVector4i.hpp"
#include "Kyoto/Particles/CBuildContext.hpp"
#include "Kyoto/Particles/CDecalDescription.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleEventKeyframeData.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "Kyoto/Particles/SElectric2RenderData.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "Kyoto/Terrain/CClipMapAlignment.hpp"
#include "Kyoto/Text/CMessageTableManager.hpp"
#include "Kyoto/Text/CStringTableMPT.hpp"
#include "Kyoto/Text/NMessageTableManager.hpp"
#include "Kyoto/Threads/CJob.hpp"
#include "MetroidPrime/BodyState/CAdditiveBodyStateMP1.hpp"
#include "MetroidPrime/CGameAreaDockManager.hpp"
#include "MetroidPrime/CGuiRenderCommand.hpp"
#include "MetroidPrime/CMapUniverseMP1.hpp"
#include "MetroidPrime/Factories/CScannableObjectInfoMP1.hpp"
#include "MetroidPrime/PathFinding/CPFRegion.hpp"
#include "MetroidPrime/SGameAreaHeader.hpp"
#include "MetroidPrime/Typedefs/DynamicControl/IDynamicControl.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/construct.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/iterator.hpp"
#include "rstl/key_value_vector.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/owned_memory.hpp"
#include "rstl/pair.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/reference_allocator.hpp"
#include "rstl/rmemory_allocator.hpp"
#include "rstl/shared_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/stack_paged_allocator.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"

// Only their names matter here.

template rstl::vector<CAudioSoundEffect::CGobData, rstl::rmemory_allocator>::~vector();
template rstl::vector<CBakedLightingProbeHandle*, rstl::reference_allocator<rstl::stack_paged_allocator<NRenderMemory::render_paged_allocator, 8ul> > >::vector(rstl::vector<CBakedLightingProbeHandle*, rstl::reference_allocator<rstl::stack_paged_allocator<NRenderMemory::render_paged_allocator, 8ul> > > const&);
template rstl::vector<CClipMapAlignmentLOD, rstl::rmemory_allocator>& rstl::vector<CClipMapAlignmentLOD, rstl::rmemory_allocator>::operator=(rstl::vector<CClipMapAlignmentLOD, rstl::rmemory_allocator> const&);
template rstl::vector<CDataEnumValue, rstl::rmemory_allocator>& rstl::vector<CDataEnumValue, rstl::rmemory_allocator>::operator=(rstl::vector<CDataEnumValue, rstl::rmemory_allocator> const&);
template rstl::vector<CDataEnumValue, rstl::rmemory_allocator>::~vector();
template rstl::vector<CDataEnumValue, rstl::shared_owned_memory_allocator<rstl::rmemory_allocator> >::vector(rstl::vector<CDataEnumValue, rstl::shared_owned_memory_allocator<rstl::rmemory_allocator> > const&);
template rstl::vector<NTextureStreaming::THandle, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >::vector();
template rstl::vector<NTextureStreaming::THandle, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >::~vector();
template rstl::vector<rstl::ncrc_ptr<NMessageTableManager::ITextElement>, rstl::rmemory_allocator>& rstl::vector<rstl::ncrc_ptr<NMessageTableManager::ITextElement>, rstl::rmemory_allocator>::operator=(rstl::vector<rstl::ncrc_ptr<NMessageTableManager::ITextElement>, rstl::rmemory_allocator> const&);
template rstl::vector<rstl::rc_ptr<ISceneNodeHandle>, rstl::rmemory_allocator>& rstl::vector<rstl::rc_ptr<ISceneNodeHandle>, rstl::rmemory_allocator>::operator=(rstl::vector<rstl::rc_ptr<ISceneNodeHandle>, rstl::rmemory_allocator> const&);
template rstl::vector<rstl::single_ptr<CParticleEventKeyframeData, rstl::single_ptr_details::default_traits>, rstl::rmemory_allocator>::~vector();
template rstl::vector<rstl::vector<CDataEnumValue, rstl::shared_owned_memory_allocator<rstl::rmemory_allocator> >, rstl::rmemory_allocator>::~vector();
template rstl::vector<rstl::vector<CVector3f, rstl::rmemory_allocator>, rstl::rmemory_allocator>::vector(rstl::vector<rstl::vector<CVector3f, rstl::rmemory_allocator>, rstl::rmemory_allocator> const&);
template rstl::vector<rstl::vector<rstl::vector<CVector3f, rstl::rmemory_allocator>, rstl::rmemory_allocator>, rstl::rmemory_allocator>& rstl::vector<rstl::vector<rstl::vector<CVector3f, rstl::rmemory_allocator>, rstl::rmemory_allocator>, rstl::rmemory_allocator>::operator=(rstl::vector<rstl::vector<rstl::vector<CVector3f, rstl::rmemory_allocator>, rstl::rmemory_allocator>, rstl::rmemory_allocator> const&);
template typename rstl::vector<CAudioManager::SSubtitleData, rstl::rmemory_allocator>::iterator rstl::vector<CAudioManager::SSubtitleData, rstl::rmemory_allocator>::erase(rstl::pointer_iterator<CAudioManager::SSubtitleData, rstl::vector<CAudioManager::SSubtitleData, rstl::rmemory_allocator>, rstl::rmemory_allocator>, rstl::pointer_iterator<CAudioManager::SSubtitleData, rstl::vector<CAudioManager::SSubtitleData, rstl::rmemory_allocator>, rstl::rmemory_allocator>);
template typename rstl::vector<CMessageTableManager::SStringEntry, rstl::rmemory_allocator>::iterator rstl::vector<CMessageTableManager::SStringEntry, rstl::rmemory_allocator>::erase(rstl::pointer_iterator<CMessageTableManager::SStringEntry, rstl::vector<CMessageTableManager::SStringEntry, rstl::rmemory_allocator>, rstl::rmemory_allocator>, rstl::pointer_iterator<CMessageTableManager::SStringEntry, rstl::vector<CMessageTableManager::SStringEntry, rstl::rmemory_allocator>, rstl::rmemory_allocator>);
template typename rstl::vector<rstl::vector<CDataEnumValue, rstl::shared_owned_memory_allocator<rstl::rmemory_allocator> >, rstl::rmemory_allocator>::iterator rstl::vector<rstl::vector<CDataEnumValue, rstl::shared_owned_memory_allocator<rstl::rmemory_allocator> >, rstl::rmemory_allocator>::erase(rstl::pointer_iterator<rstl::vector<CDataEnumValue, rstl::shared_owned_memory_allocator<rstl::rmemory_allocator> >, rstl::vector<rstl::vector<CDataEnumValue, rstl::shared_owned_memory_allocator<rstl::rmemory_allocator> >, rstl::rmemory_allocator>, rstl::rmemory_allocator>, rstl::pointer_iterator<rstl::vector<CDataEnumValue, rstl::shared_owned_memory_allocator<rstl::rmemory_allocator> >, rstl::vector<rstl::vector<CDataEnumValue, rstl::shared_owned_memory_allocator<rstl::rmemory_allocator> >, rstl::rmemory_allocator>, rstl::rmemory_allocator>);
template typename rstl::vector<rstl::vector<rstl::ncrc_ptr<CGraphicsVertexBufferToken>, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >::iterator rstl::vector<rstl::vector<rstl::ncrc_ptr<CGraphicsVertexBufferToken>, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >::emplace<rstl::vector<rstl::ncrc_ptr<CGraphicsVertexBufferToken>, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> > >(rstl::pointer_iterator<rstl::vector<rstl::ncrc_ptr<CGraphicsVertexBufferToken>, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >, rstl::vector<rstl::vector<rstl::ncrc_ptr<CGraphicsVertexBufferToken>, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >, rstl::vector<rstl::ncrc_ptr<CGraphicsVertexBufferToken>, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >&&);
template void rstl::vector<CAudioEmitterData, rstl::rmemory_allocator>::reserve(unsigned long);
template void rstl::vector<CAudioManager::SReverbFieldNode, rstl::tracked_allocator<(IAllocator::ECategory)13, (IAllocator::EHint)0, 8ul> >::reserve(unsigned long);
template void rstl::vector<CAudioSamplerVoice, rstl::rmemory_allocator>::emplace_back<CAudioHandle&, CAudioMIDI::SNote const&, CAudioSampleBankEntry const&, float const&, unsigned int const&, unsigned int const&>(CAudioHandle&, CAudioMIDI::SNote const&, CAudioSampleBankEntry const&, float const&, unsigned int const&, unsigned int const&);
template void rstl::vector<CAudioSoundEffect::CGobData, rstl::rmemory_allocator>::clear();
template void rstl::vector<CBuildContext, rstl::rmemory_allocator>::emplace_back<CBuildContext::EParentInitChildren, CObjectTag&, CBuildContext&>(CBuildContext::EParentInitChildren&&, CObjectTag&, CBuildContext&);
template void rstl::vector<CColor4f, rstl::tracked_allocator<(IAllocator::ECategory)36, (IAllocator::EHint)1024, 8ul> >::push_back(CInputStream&, std::__1::integral_constant<bool, false>);
template void rstl::vector<CDataEnumValue, rstl::rmemory_allocator>::insert_into<rstl::const_counting_iterator<CDataEnumValue> >(rstl::pointer_iterator<CDataEnumValue, rstl::vector<CDataEnumValue, rstl::rmemory_allocator>, rstl::rmemory_allocator>, unsigned long, rstl::const_counting_iterator<CDataEnumValue>);
template void rstl::vector<CDataEnumValue, rstl::shared_owned_memory_allocator<rstl::rmemory_allocator> >::emplace_back<CInputStream&>(CInputStream&);
template void rstl::vector<CEvalId, rstl::rmemory_allocator>::push_back(CInputStream&, std::__1::integral_constant<bool, false>);
template void rstl::vector<CGameAreaDockPairing, rstl::rmemory_allocator>::emplace_back<CGuid const&, CGuid const&, CGuid const&, CGuid const&, NGameArea::ERoomType, NGameArea::ERoomType>(CGuid const&, CGuid const&, CGuid const&, CGuid const&, NGameArea::ERoomType&&, NGameArea::ERoomType&&);
template void rstl::vector<CMapAreaData, rstl::rmemory_allocator>::push_back(CInputStream&, std::__1::integral_constant<bool, false>);
template void rstl::vector<CMapWorldData, rstl::rmemory_allocator>::push_back(CInputStream&, std::__1::integral_constant<bool, false>);
template void rstl::vector<CObjectTag, rstl_pool::TPooledThreadAllocator<(IAllocator::ECategory)15> >::push_back(CInputStream&, std::__1::integral_constant<bool, false>);
template void rstl::vector<CPFLink, rstl::rmemory_allocator>::push_back(CInputStream&, std::__1::integral_constant<bool, false>);
template void rstl::vector<CPFNode, rstl::rmemory_allocator>::push_back(CInputStream&, std::__1::integral_constant<bool, false>);
template void rstl::vector<CPFNodeData, rstl::rmemory_allocator>::push_back(CInputStream&, std::__1::integral_constant<bool, false>);
template void rstl::vector<CRenderMesh, rstl::rmemory_allocator>::push_back(CInputStream&, std::__1::integral_constant<bool, false>);
template void rstl::vector<CSamplerVoiceBankEntry, rstl::rmemory_allocator>::reserve(unsigned long);
template void rstl::vector<CScalableRenderTargetTexture, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >::reserve(unsigned long);
template void rstl::vector<CScene::SNodeList<unsigned short, CContextSceneNode>, rstl::tracked_allocator<(IAllocator::ECategory)7, (IAllocator::EHint)0, 8ul> >::reserve(unsigned long);
template void rstl::vector<CScene::SNodeList<unsigned short, CLightSceneNode>, rstl::tracked_allocator<(IAllocator::ECategory)7, (IAllocator::EHint)0, 8ul> >::reserve(unsigned long);
template void rstl::vector<CScene::SNodeList<unsigned short, CRenderSceneNode>, rstl::tracked_allocator<(IAllocator::ECategory)7, (IAllocator::EHint)0, 8ul> >::reserve(unsigned long);
template void rstl::vector<CShaderVariable, rstl::rmemory_allocator>::push_back(CInputStream&, std::__1::integral_constant<bool, false>);
template void rstl::vector<CSkinnedModelSceneNode const*, rstl::reference_allocator<rstl::stack_paged_allocator<NRenderMemory::render_paged_allocator, 8ul> > >::insert_into<rstl::const_pointer_iterator<CSkinnedModelSceneNode const*, rstl::vector<CSkinnedModelSceneNode const*, rstl::reference_allocator<rstl::stack_paged_allocator<NRenderMemory::render_paged_allocator, 8ul> > >, rstl::reference_allocator<rstl::stack_paged_allocator<NRenderMemory::render_paged_allocator, 8ul> > > >(rstl::pointer_iterator<CSkinnedModelSceneNode const*, rstl::vector<CSkinnedModelSceneNode const*, rstl::reference_allocator<rstl::stack_paged_allocator<NRenderMemory::render_paged_allocator, 8ul> > >, rstl::reference_allocator<rstl::stack_paged_allocator<NRenderMemory::render_paged_allocator, 8ul> > >, unsigned long, rstl::const_pointer_iterator<CSkinnedModelSceneNode const*, rstl::vector<CSkinnedModelSceneNode const*, rstl::reference_allocator<rstl::stack_paged_allocator<NRenderMemory::render_paged_allocator, 8ul> > >, rstl::reference_allocator<rstl::stack_paged_allocator<NRenderMemory::render_paged_allocator, 8ul> > >);
template void rstl::vector<CStringHashedCase, rstl::rmemory_allocator>::push_back(CStringHashedCase const&);
template void rstl::vector<CVector4i, rstl::rmemory_allocator>::push_back(CInputStream&, std::__1::integral_constant<bool, false>);
template void rstl::vector<NAxal::SAcousticEffectsProperties, rstl::rmemory_allocator>::reserve(unsigned long);
template void rstl::vector<NBakedLighting::SAtlasLookup, rstl::tracked_allocator<(IAllocator::ECategory)36, (IAllocator::EHint)1024, 8ul> >::push_back(CInputStream&, std::__1::integral_constant<bool, false>);
template void rstl::vector<NHardwareOcclusion::TContextId, rstl::rmemory_allocator>::insert_into<rstl::const_counting_iterator<NHardwareOcclusion::TContextId> >(rstl::pointer_iterator<NHardwareOcclusion::TContextId, rstl::vector<NHardwareOcclusion::TContextId, rstl::rmemory_allocator>, rstl::rmemory_allocator>, unsigned long, rstl::const_counting_iterator<NHardwareOcclusion::TContextId>);
template void rstl::vector<NMaterialFormat::SMaterialIdentifier, rstl::rmemory_allocator>::reserve(unsigned long);
template void rstl::vector<NMaterialInstance::CMaterialInstanceResource, rstl::rmemory_allocator>::emplace_back<rstl::single_ptr<CMaterialInstanceData, rstl::single_ptr_details::default_traits>, CMaterialInstanceData_NoData, TToken<NMaterialFormat::CMaterialResourceToken>, rstl::vector<NMaterialInstance::CVariableDesc, rstl::rmemory_allocator>, unsigned int const&, rstl::enum_bit_field<NMaterialInstance::ETrait, unsigned char, (NMaterialInstance::ETrait)6>&, ECullMode, EBlendMode>(rstl::single_ptr<CMaterialInstanceData, rstl::single_ptr_details::default_traits>&&, CMaterialInstanceData_NoData&&, TToken<NMaterialFormat::CMaterialResourceToken>&&, rstl::vector<NMaterialInstance::CVariableDesc, rstl::rmemory_allocator>&&, unsigned int const&, rstl::enum_bit_field<NMaterialInstance::ETrait, unsigned char, (NMaterialInstance::ETrait)6>&, ECullMode&&, EBlendMode&&);
template void rstl::vector<NMaterialInstance::CVariableDesc, rstl::rmemory_allocator>::push_back(CInputStream&, std::__1::integral_constant<bool, false>);
template void rstl::vector<NMaterialUtil::SCompositeFeatureInstanceArgument, rstl::rmemory_allocator>::PutTo(COutputStream&) const;
template void rstl::vector<NTextureStreaming::THandle, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >::clear();
template void rstl::vector<NTextureStreaming::THandle, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >::push_back(NTextureStreaming::THandle const&);
template void rstl::vector<NTextureStreaming::THandle, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >::reserve(unsigned long);
template void rstl::vector<SRenderPass_Deferred_LightTile, rstl::rmemory_allocator>::reserve(unsigned long);
template void rstl::vector<SVertexDataComponent, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >::push_back(CInputStream&, std::__1::integral_constant<bool, false>);
template void rstl::vector<TLockedToken<CRenderModel>, rstl::tracked_allocator<(IAllocator::ECategory)33, (IAllocator::EHint)0, 8ul> >::reserve(unsigned long);
template void rstl::vector<rstl::auto_ptr<CShadowMaterialData>, rstl::rmemory_allocator>::push_back(rstl::auto_ptr<CShadowMaterialData> const&);
template void rstl::vector<rstl::ncrc_ptr<CChar>, rstl::rmemory_allocator>::push_back(rstl::ncrc_ptr<CChar>&&);
template void rstl::vector<rstl::ncrc_ptr<CGraphicsTextureBufferToken>, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >::push_back(rstl::ncrc_ptr<CGraphicsTextureBufferToken>&&);
template void rstl::vector<rstl::ncrc_ptr<CGraphicsTextureToken>, rstl::rmemory_allocator>::resize(unsigned long, rstl::ncrc_ptr<CGraphicsTextureToken> const&);
template void rstl::vector<rstl::ncrc_ptr<CGraphicsVertexBufferToken>, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >::push_back(rstl::ncrc_ptr<CGraphicsVertexBufferToken>&&);
template void rstl::vector<rstl::ncrc_ptr<CShader>, rstl::rmemory_allocator>::resize(unsigned long, rstl::ncrc_ptr<CShader> const&);
template void rstl::vector<rstl::ncrc_ptr<IGraphicsPoolAlloc>, rstl::rmemory_allocator>::resize(unsigned long, rstl::ncrc_ptr<IGraphicsPoolAlloc> const&);
template void rstl::vector<rstl::ncrc_ptr<IGraphicsPoolAlloc>, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >::push_back(rstl::ncrc_ptr<IGraphicsPoolAlloc>&&);
template void rstl::vector<rstl::ncrc_ptr<IModelDataSourceInstanceCommand>, rstl::rmemory_allocator>::push_back(rstl::ncrc_ptr<IModelDataSourceInstanceCommand>&&);
template void rstl::vector<rstl::optional_object<TLockedToken<ISampleBankResource>, false>, rstl::rmemory_allocator>::reserve(unsigned long);
template void rstl::vector<rstl::optional_object<TToken<CAudioSoundEffect>, false>, rstl::rmemory_allocator>::assign(unsigned long, rstl::optional_object<TToken<CAudioSoundEffect>, false> const&);
template void rstl::vector<rstl::optional_object<TToken<CAudioSoundEffect>, false>, rstl::rmemory_allocator>::reserve(unsigned long);
template void rstl::vector<rstl::optional_object<TToken<CDecalDescription>, false>, rstl::rmemory_allocator>::assign(unsigned long, rstl::optional_object<TToken<CDecalDescription>, false> const&);
template void rstl::vector<rstl::optional_object<TToken<CDecalDescription>, false>, rstl::rmemory_allocator>::reserve(unsigned long);
template void rstl::vector<rstl::optional_object<TToken<CGenDescription>, false>, rstl::rmemory_allocator>::assign(unsigned long, rstl::optional_object<TToken<CGenDescription>, false> const&);
template void rstl::vector<rstl::optional_object<TToken<CGenDescription>, false>, rstl::rmemory_allocator>::reserve(unsigned long);
template void rstl::vector<rstl::pair<CGuid, unsigned int>, rstl::tracked_allocator<(IAllocator::ECategory)34, (IAllocator::EHint)0, 8ul> >::push_back(CInputStream&, std::__1::integral_constant<bool, false>);
template void rstl::vector<rstl::pair<TCachedToken<CScannableObjectInfoMP1>, rstl::optional_object<CStringTableMPT, false> >, rstl::rmemory_allocator>::reserve(unsigned long);
template void rstl::vector<rstl::pair<pas::EAnimationState, rstl::auto_ptr<CAdditiveBodyStateMP1> >, rstl::rmemory_allocator>::push_back(rstl::pair<pas::EAnimationState, rstl::auto_ptr<CAdditiveBodyStateMP1> >&&);
template void rstl::vector<rstl::pair<unsigned int, unsigned int>, rstl::tracked_allocator<(IAllocator::ECategory)34, (IAllocator::EHint)0, 8ul> >::push_back(CInputStream&, std::__1::integral_constant<bool, false>);
template void rstl::vector<rstl::rc_ptr<rstl::key_value_vector<CDataEnumValue, rstl::rc_ptr<IDynamicControl>, rstl::less<CDataEnumValue>, rstl::rmemory_allocator> >, rstl::rmemory_allocator>::insert_into<rstl::const_counting_iterator<rstl::rc_ptr<rstl::key_value_vector<CDataEnumValue, rstl::rc_ptr<IDynamicControl>, rstl::less<CDataEnumValue>, rstl::rmemory_allocator> > > >(rstl::pointer_iterator<rstl::rc_ptr<rstl::key_value_vector<CDataEnumValue, rstl::rc_ptr<IDynamicControl>, rstl::less<CDataEnumValue>, rstl::rmemory_allocator> >, rstl::vector<rstl::rc_ptr<rstl::key_value_vector<CDataEnumValue, rstl::rc_ptr<IDynamicControl>, rstl::less<CDataEnumValue>, rstl::rmemory_allocator> >, rstl::rmemory_allocator>, rstl::rmemory_allocator>, unsigned long, rstl::const_counting_iterator<rstl::rc_ptr<rstl::key_value_vector<CDataEnumValue, rstl::rc_ptr<IDynamicControl>, rstl::less<CDataEnumValue>, rstl::rmemory_allocator> > >);
template void rstl::vector<rstl::single_ptr<CGuiRenderCommand, rstl::no_delete_single_threaded_sp_traits>, rstl::tracked_allocator<(IAllocator::ECategory)16, (IAllocator::EHint)0, 8ul> >::push_back(rstl::single_ptr<CGuiRenderCommand, rstl::no_delete_single_threaded_sp_traits>&&);
template void rstl::vector<rstl::single_ptr<CParticleEventKeyframeData, rstl::single_ptr_details::default_traits>, rstl::rmemory_allocator>::reserve(unsigned long);
template void rstl::vector<rstl::single_ptr<CParticleGen, rstl::single_ptr_details::default_traits>, rstl::rmemory_allocator>::resize(unsigned long);
template void rstl::vector<rstl::single_ptr<CVibration, rstl::single_ptr_details::default_traits>, rstl::rmemory_allocator>::reserve(unsigned long);
template void rstl::vector<rstl::strong_ptr<NJobSystem::CJob>, rstl::rmemory_allocator>::push_back(rstl::strong_ptr<NJobSystem::CJob>&&);
template void rstl::vector<rstl::vector<CDataEnumValue, rstl::shared_owned_memory_allocator<rstl::rmemory_allocator> >, rstl::rmemory_allocator>::insert_into<rstl::const_counting_iterator<rstl::vector<CDataEnumValue, rstl::shared_owned_memory_allocator<rstl::rmemory_allocator> > > >(rstl::pointer_iterator<rstl::vector<CDataEnumValue, rstl::shared_owned_memory_allocator<rstl::rmemory_allocator> >, rstl::vector<rstl::vector<CDataEnumValue, rstl::shared_owned_memory_allocator<rstl::rmemory_allocator> >, rstl::rmemory_allocator>, rstl::rmemory_allocator>, unsigned long, rstl::const_counting_iterator<rstl::vector<CDataEnumValue, rstl::shared_owned_memory_allocator<rstl::rmemory_allocator> > >);
template void rstl::vector<rstl::vector<CDataEnumValue, rstl::shared_owned_memory_allocator<rstl::rmemory_allocator> >, rstl::rmemory_allocator>::reserve(unsigned long);
template void rstl::vector<rstl::vector<rstl::ncrc_ptr<CGraphicsVertexBufferToken>, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >::reserve(unsigned long);
template void rstl::vector<rstl::vector<rstl::pair<unsigned int, unsigned int>, rstl::tracked_allocator<(IAllocator::ECategory)34, (IAllocator::EHint)0, 8ul> >, rstl::tracked_allocator<(IAllocator::ECategory)34, (IAllocator::EHint)0, 8ul> >::emplace_back<rstl::vector<rstl::pair<unsigned int, unsigned int>, rstl::tracked_allocator<(IAllocator::ECategory)34, (IAllocator::EHint)0, 8ul> > const&>(rstl::vector<rstl::pair<unsigned int, unsigned int>, rstl::tracked_allocator<(IAllocator::ECategory)34, (IAllocator::EHint)0, 8ul> > const&);
template void rstl::vector<rstl::vector<rstl::vector<CVector3f, rstl::rmemory_allocator>, rstl::rmemory_allocator>, rstl::rmemory_allocator>::reserve(unsigned long);
template void rstl::vector<rstl::vector<rstl::vector<SElectric2NodeData, rstl::rmemory_allocator>, rstl::rmemory_allocator>, rstl::rmemory_allocator>::reserve(unsigned long);
template void rstl::vector<rstl::vector<unsigned int, rstl::tracked_allocator<(IAllocator::ECategory)34, (IAllocator::EHint)0, 8ul> >, rstl::tracked_allocator<(IAllocator::ECategory)34, (IAllocator::EHint)0, 8ul> >::resize(unsigned long, rstl::vector<unsigned int, rstl::tracked_allocator<(IAllocator::ECategory)34, (IAllocator::EHint)0, 8ul> > const&);
template void rstl::vector<unsigned char, rstl::tracked_allocator<(IAllocator::ECategory)36, (IAllocator::EHint)1024, 8ul> >::push_back(CInputStream&, std::__1::integral_constant<bool, true>);
template void rstl::vector<unsigned short, rstl::tracked_allocator<(IAllocator::ECategory)36, (IAllocator::EHint)1024, 8ul> >::push_back(CInputStream&, std::__1::integral_constant<bool, false>);
