// The game has these wherever they were first used.
#include "Kyoto/Graphics/CScalableRenderTargetTexture.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "rstl/array.hpp"
#include "rstl/array_stream.hpp"

template void rstl::array<CScalableRenderTargetTexture::SScaledTextureEntry, 2ul>::assign(CScalableRenderTargetTexture::SScaledTextureEntry const&);
template void rstl::array<unsigned short, 8ul>::FromStream(CInputStream&, rstl::array<unsigned short, 8ul>&);
