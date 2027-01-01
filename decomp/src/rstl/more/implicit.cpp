// Members that nobody writes by hand: the compiler makes them, and the game has these as functions of their own. The calls
// below are only here so that ours does the same: without optimization nothing is built in.
#include "Kyoto/Audio/CAudioMIDI.hpp"
#include "Kyoto/Graphics/CScalableRenderTargetTexture.hpp"
#include "Kyoto/Streams/CBufferedCompression.hpp"
#include "MetroidPrime/CLogBookScreenMP1.hpp"
#include "MetroidPrime/CPlayerControls.hpp"
#include "MetroidPrime/NUIRelayGOC.hpp"
#include "rstl/array.hpp"
#include "rstl/key_value_vector.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/pair.hpp"
#include "rstl/queue.hpp"

namespace {
template < typename T >
[[gnu::used, clang::optnone]] void Make(void* at) {
  ::new (at) T;
}
template < typename T >
[[gnu::used, clang::optnone]] void Copy(void* at, const T& from) {
  ::new (at) T(from);
}
template < typename T >
[[gnu::used, clang::optnone]] void Move(void* at, T& from) {
  ::new (at) T(static_cast< T&& >(from));
}
template < typename T >
[[gnu::used, clang::optnone]] void Destroy(T* at) {
  at->~T();
}
[[gnu::used, clang::optnone]] bool Call(const CBufferedCompression::SDecompressionState& state) {
  return state.IsDone();
}

template void Make< rstl::array< CAudioMIDI::SNote, 128 > >(void*);
template void Destroy(rstl::array< CScalableRenderTargetTexture::SScaledTextureEntry, 2 >*);
template void Destroy(rstl::array< rstl::queue< NUIRelayGOC::SUIProxyEventData >, 3 >*);
template void Copy(void*, const rstl::key_value_vector< CDataEnumValue, rstl::rc_ptr< SLdrIDynamicControl > >&);
template void Move(void*, rstl::pair< TCachedToken< CScannableObjectInfoMP1 >, rstl::optional_object< CStringTableMPT > >&);
} // namespace
