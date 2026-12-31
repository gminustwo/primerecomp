// Written by tools/instances.py: the game has these wherever they were first used.
#include "GuiSys/NGuiMapFormat.hpp"
#include "Kyoto/Alloc/IAllocator.hpp"
#include "Kyoto/CGuid.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "Kyoto/Math/CAABox2i.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Text/CFont.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/pair.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/rmemory_allocator.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"

// Only their names matter here.
class SLoadEntryListInfo;

template rstl::reserved_vector<CAABox2i, 4>::reserved_vector(CInputStream&);
template rstl::reserved_vector<CFont::SFontMetrics, 40>::reserved_vector(CInputStream&);
template rstl::reserved_vector<CGuid, 300>::reserved_vector(CInputStream&);
template rstl::reserved_vector<CObjectId, 5>::reserved_vector(CInputStream&);
template rstl::reserved_vector<CVector3f, 8>::reserved_vector();
template rstl::reserved_vector<CVector3f, 8>::~reserved_vector();
template rstl::reserved_vector<NGuiMapFormat::CSurfaceIndexData, 4>::reserved_vector(CInputStream&);
template rstl::reserved_vector<float, 4>::reserved_vector(CInputStream&);
template rstl::reserved_vector<int, 64>::~reserved_vector();
template rstl::reserved_vector<rstl::memory_array<SMaterialFunctionDesc const>, 2>::~reserved_vector();
template rstl::reserved_vector<rstl::ncrc_ptr<SLoadEntryListInfo>, 3>::~reserved_vector();
template rstl::reserved_vector<rstl::reserved_vector<NGuiMapFormat::SIndexRenderRange, 2>, 4>::reserved_vector(CInputStream&);
template rstl::reserved_vector<rstl::vector<rstl::pair<CGuid, unsigned int>, rstl::tracked_allocator<(IAllocator::ECategory)34, (IAllocator::EHint)0, 8ul> >, 8>::reserved_vector(CInputStream&);
template rstl::reserved_vector<rstl::vector<unsigned char, rstl::tracked_allocator<(IAllocator::ECategory)34, (IAllocator::EHint)0, 8ul> >, 2>::reserved_vector(CInputStream&);
template rstl::reserved_vector<rstl::vector<unsigned short, rstl::rmemory_allocator>, 2>::reserved_vector(CInputStream&);
template rstl::reserved_vector<unsigned int, 4>::~reserved_vector();
