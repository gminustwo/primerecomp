// The game has these wherever they were first used.
#include "Kyoto/Graphics/CSHProbe.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/reserved_vector.hpp"

// Only their names matter here.
namespace NSphericalHarmonics { class lerp; }

template void NSphericalHarmonics::lerp<CVector3f, (unsigned char)9, rstl::reserved_vector<CVector3f, 9> >(CSHProbeBase<CVector3f, (unsigned char)9, rstl::reserved_vector<CVector3f, 9> > const&, CSHProbeBase<CVector3f, (unsigned char)9, rstl::reserved_vector<CVector3f, 9> > const&, float, CSHProbeBase<CVector3f, (unsigned char)9, rstl::reserved_vector<CVector3f, 9> >&);
