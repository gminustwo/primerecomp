// Written by tools/instances.py: the game has these wherever they were first used.
#include "Kyoto/Audio/CReverbI3DL2Effect.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/FileSystem/CFileSystemRequest.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContextCache.hpp"
#include "Kyoto/Graphics/CGraphicsIndexBufferToken_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken_NVN.hpp"
#include "Kyoto/Graphics/CModelCustomDataMPT.hpp"
#include "Kyoto/Graphics/CModelSceneNode.hpp"
#include "Kyoto/Graphics/CModelSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/CModelSceneNodeData.hpp"
#include "Kyoto/Graphics/CRenderJobProxy.hpp"
#include "Kyoto/Graphics/CScalableRenderTargetTexture.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSceneNodeMsg.hpp"
#include "Kyoto/Graphics/CSkinnedModelSceneNode.hpp"
#include "Kyoto/Graphics/CSkinnedModelSceneNodeData.hpp"
#include "Kyoto/Graphics/CSkinnedModelSurfaceDataMPT.hpp"
#include "Kyoto/Graphics/CWorldModelSceneNode.hpp"
#include "Kyoto/Graphics/NRenderInstanced.hpp"
#include "Kyoto/Graphics/NVNManaged.hpp"
#include "Kyoto/Graphics/SDecalDesc.hpp"
#include "Kyoto/Materials/CDepthFxMaterialData.hpp"
#include "Kyoto/Materials/CFeatureSet.hpp"
#include "Kyoto/Materials/CMaterial_Featured.hpp"
#include "Kyoto/Materials/TMaterialInstanceData_TypedSingle.hpp"
#include "Kyoto/Particles/CParticleGroupSceneNode.hpp"
#include "Kyoto/Particles/CParticleSceneNode.hpp"
#include "Kyoto/Physics/CPhysicsUserCallbackCollisionResultFilter.hpp"
#include "Kyoto/Terrain/CClipMapAlignment.hpp"
#include "Kyoto/Terrain/CTerrainResourceLoader.hpp"
#include "Kyoto/Threads/CSynchronizationEvent.hpp"
#include "MetroidPrime/SModelGroundConformingParams.hpp"
#include "rstl/pair.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/rmemory_allocator.hpp"
#include "rstl/vector.hpp"

template class rstl::rc_ptr_private::rc_ptr_emplace_control_block<CClipMapAlignment>;
template class rstl::rc_ptr_private::rc_ptr_emplace_control_block<CDummyFileSystemRequest>;
template class rstl::rc_ptr_private::rc_ptr_emplace_control_block<CGraphicsDeviceContextCache>;
template class rstl::rc_ptr_private::rc_ptr_emplace_control_block<CGraphicsIndexBufferToken_NVN>;
template class rstl::rc_ptr_private::rc_ptr_emplace_control_block<CGraphicsVertexBufferToken_NVN>;
template class rstl::rc_ptr_private::rc_ptr_emplace_control_block<CMaterial_Featured>;
template class rstl::rc_ptr_private::rc_ptr_emplace_control_block<CModelSceneNode>;
template class rstl::rc_ptr_private::rc_ptr_emplace_control_block<CModelSceneNodeData>;
template class rstl::rc_ptr_private::rc_ptr_emplace_control_block<CModelSurfaceDataTriangleSetMPT>;
template class rstl::rc_ptr_private::rc_ptr_emplace_control_block<CModelSurfaceMetaDataMPT>;
template class rstl::rc_ptr_private::rc_ptr_emplace_control_block<CParticleGroupSceneNode>;
template class rstl::rc_ptr_private::rc_ptr_emplace_control_block<CParticleSceneNode>;
template class rstl::rc_ptr_private::rc_ptr_emplace_control_block<CPhysicsUserCallbackCollisionResultFilter>;
template class rstl::rc_ptr_private::rc_ptr_emplace_control_block<CRenderJobProxy>;
template class rstl::rc_ptr_private::rc_ptr_emplace_control_block<CReverbI3DL2Effect>;
template class rstl::rc_ptr_private::rc_ptr_emplace_control_block<CScalableRenderTargetTexture>;
template class rstl::rc_ptr_private::rc_ptr_emplace_control_block<CScene>;
template class rstl::rc_ptr_private::rc_ptr_emplace_control_block<CSkinnedModelSceneNode>;
template class rstl::rc_ptr_private::rc_ptr_emplace_control_block<CSkinnedModelSceneNodeData>;
template class rstl::rc_ptr_private::rc_ptr_emplace_control_block<CSkinnedModelSurfaceDataMPT>;
template class rstl::rc_ptr_private::rc_ptr_emplace_control_block<CSynchronizationEvent>;
template class rstl::rc_ptr_private::rc_ptr_emplace_control_block<CTemplatedSceneNodeMsgData1<NBakedLighting::SAtlasLookup, 1112293708> >;
template class rstl::rc_ptr_private::rc_ptr_emplace_control_block<CTemplatedSceneNodeMsgData1<SModelGroundConformingParams, 1195591245> >;
template class rstl::rc_ptr_private::rc_ptr_emplace_control_block<CTemplatedSceneNodeMsgData1<rstl::pair<unsigned int, SDecalDesc>, 1094992964> >;
template class rstl::rc_ptr_private::rc_ptr_emplace_control_block<CTemplatedSceneNodeMsgData1<unsigned int, 1145392195> >;
template class rstl::rc_ptr_private::rc_ptr_emplace_control_block<CTemplatedSceneNodeMsgData1<unsigned int, 1145392223> >;
template class rstl::rc_ptr_private::rc_ptr_emplace_control_block<CTemplatedSceneNodeMsgData1<unsigned int, 1380205900> >;
template class rstl::rc_ptr_private::rc_ptr_emplace_control_block<CTerrainResourceLoader>;
template class rstl::rc_ptr_private::rc_ptr_emplace_control_block<CWorldModelSceneNode>;
template class rstl::rc_ptr_private::rc_ptr_emplace_control_block<NMaterialUtil::CFeatureSet>;
template class rstl::rc_ptr_private::rc_ptr_emplace_control_block<NRenderInstanced::CInstancingBufferData>;
template class rstl::rc_ptr_private::rc_ptr_emplace_control_block<NVNManaged::CBuffer>;
template class rstl::rc_ptr_private::rc_ptr_emplace_control_block<TMaterialInstanceData_TypedSingle<CDepthFxSceneMaterialData> >;
template class rstl::rc_ptr_private::rc_ptr_emplace_control_block<TMaterial_Featured<(CMaterial_Featured::EPermutationLifetime)0> >;
template class rstl::rc_ptr_private::rc_ptr_emplace_control_block<TMaterial_Featured<(CMaterial_Featured::EPermutationLifetime)1> >;
template class rstl::rc_ptr_private::rc_ptr_emplace_control_block<rstl::vector<CObjectId, rstl::rmemory_allocator> >;
