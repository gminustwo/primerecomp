// The game has these wherever they were first used.
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/reserved_vector.hpp"

template CVector3f const* rstl::reserved_vector<CVector3f, 8>::begin() const;
template CVector3f const* rstl::reserved_vector<CVector3f, 8>::end() const;
template CVector3f& rstl::reserved_vector<CVector3f, 8>::operator[](unsigned long);
template void rstl::reserved_vector<CVector3f, 8>::resize_pod_uninitialized(unsigned long);
