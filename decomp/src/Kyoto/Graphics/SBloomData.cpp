#include "Kyoto/Graphics/CRenderPass_Bloom.hpp"

SBloomData::SBloomData() : mThreshold(0.0f), mColors(5, CColor4f(1.0f, 1.0f, 1.0f, 1.0f)) {}

SBloomData::SBloomData(const CColor4f& color) : mThreshold(0.0f), mColors(5, color) {}
