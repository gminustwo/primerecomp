#pragma once

class CGraphicsDeviceContext;

// Draws nothing while it is there, for work the vertex shaders do.
class CScopedRasterizerDiscard {
public:
  CScopedRasterizerDiscard(CGraphicsDeviceContext& context);
  ~CScopedRasterizerDiscard();

private:
  CGraphicsDeviceContext& mContext;
};
