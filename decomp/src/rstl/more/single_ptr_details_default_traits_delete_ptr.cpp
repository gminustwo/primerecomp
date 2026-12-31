// The game has these wherever they were first used.
#include "GuiSys/NGuiMapFormat.hpp"
#include "Kyoto/Graphics/CGraphicsFenceManager_NVN.hpp"
#include "MetroidPrime/CRenderPass_PostFX.hpp"
#include "MetroidPrime/CScriptLayer.hpp"
#include "rstl/single_ptr.hpp"

template void rstl::single_ptr_details::default_traits::delete_ptr<CGraphicsFenceManager_NVN>(CGraphicsFenceManager_NVN*) const;
template void rstl::single_ptr_details::default_traits::delete_ptr<CRenderPass_PostFX>(CRenderPass_PostFX*) const;
template void rstl::single_ptr_details::default_traits::delete_ptr<CScriptLayer>(CScriptLayer*) const;
template void rstl::single_ptr_details::default_traits::delete_ptr<NGuiMapFormat::CGuiMapResourceData>(NGuiMapFormat::CGuiMapResourceData*) const;
