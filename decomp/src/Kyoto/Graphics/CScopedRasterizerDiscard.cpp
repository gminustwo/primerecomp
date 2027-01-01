#include "Kyoto/Graphics/CScopedRasterizerDiscard.hpp"

#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"

CScopedRasterizerDiscard::CScopedRasterizerDiscard(CGraphicsDeviceContext& context) : mContext(context) {
  mContext.EnableRasterizerDiscard(true);
}

CScopedRasterizerDiscard::~CScopedRasterizerDiscard() { mContext.EnableRasterizerDiscard(false); }
