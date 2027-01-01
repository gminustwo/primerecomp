// More of what the game has wherever it was first used: the parts of templates that only exist once or twice.
#include "Kyoto/CGuid.hpp"
#include "Kyoto/CTimelineData.hpp"
#include "Kyoto/FileSystem/CFileSystemRequest.hpp"
#include "Kyoto/Graphics/CGraphicsPoolAllocator.hpp"
#include "Kyoto/Graphics/NModelFormat.hpp"
#include "Kyoto/Materials/CMaterial_Featured.hpp"
#include "Kyoto/Occlusion/COcclusionQuery.hpp"
#include "MetroidPrime/CContactManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CScreenCoverageTriggerGOC.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/vector.hpp"

template struct rstl::less< CGuid >;

template void rstl::reserved_vector< CMaterial_Featured::STechniqueDataEntry, 16 >::helper<
    CMaterial_Featured::STechniqueDataEntry, 16,
    false >::destroy_all(rstl::reserved_vector< CMaterial_Featured::STechniqueDataEntry, 16 >&);
template void rstl::reserved_vector< NOcclusion::CSceneOcclusionQuery, 2 >::helper<
    NOcclusion::CSceneOcclusionQuery, 2, false >::destroy_all(rstl::reserved_vector< NOcclusion::CSceneOcclusionQuery, 2 >&);

template void coutput_stream_helper(const rstl::vector< CTimelineEvent >&, COutputStream&);
template void coutput_stream_helper(const rstl::vector< NModelFormat::SBufferInfo >&, COutputStream&);

template const CContactResult TSignalR< const CContactResult, CStateManager&, const CContactResult&,
                                        const CContactResult& >::Emit(CStateManager&, const CContactResult&,
                                                                      const CContactResult&) const;

template TGOCSlotHandleMemFun< CGameObjectComponent, CStateManager&, const float >::TGOCSlotHandleMemFun(
    CScreenCoverageTriggerGOC&, void (CScreenCoverageTriggerGOC::*)(CStateManager&, float));
template TGOCSlotHandleMemFun< CGameObjectComponent, const CEntityGOC& >::TGOCSlotHandleMemFun(
    CScreenCoverageTriggerGOC&, void (CScreenCoverageTriggerGOC::*)(const CEntityGOC&));

template IGraphicsPoolAlloc* rstl::ncrc_ptr< IGraphicsPoolAlloc >::operator->() const;
template CFileSystemRequest* rstl::ncrc_ptr< CFileSystemRequest >::operator->() const;
