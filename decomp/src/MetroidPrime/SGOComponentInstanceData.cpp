#include "MetroidPrime/SGOComponentInstanceData.hpp"

#include "Kyoto/Streams/CChunkDescriptor.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/CScriptLoadContext.hpp"
#include "MetroidPrime/ScriptLoader/NConnectionLoader.hpp"
#include "MetroidPrime/ScriptLoader/NScriptStringPool.hpp"

// These two are inline in the game: nobody else reads connections.
inline SConnection::SConnection(CInputStream& in, CScriptLoadContext& context)
: mEvent{in.ReadUint32()}
, mAction{in.ReadUint32()}
, mTarget(CGuid(in), kInvalidUniqueId)
, x1c_(in.ReadUint16())
, mCriteria(NScriptLoader::LoadEventCriteriaSLdr(in, context))
, mPayload(NScriptLoader::LoadActionPayloadSLdr(in, context))
, mResolve(in.ReadBool())
, mSend(in.ReadBool()) {
  in.ReadBool();
  CGuid unused(in);
}

inline SScriptLink::SScriptLink(CInputStream& in, CScriptLoadContext& context)
: mLink{in.ReadUint32()}
, mTarget(CGuid(in), kInvalidUniqueId)
, mData(NScriptLoader::LoadLinkDataSLdr(in, context))
, mResolve(in.ReadBool())
, mKeep(in.ReadBool()) {
  CGuid unused(in);
}

SGOComponentInstanceData::SGOComponentInstanceData() : mEditorId(kInvalidEditorId), mRestSize(0) {}

SGOComponentInstanceData::SGOComponentInstanceData(CInputStream& in, SScriptStringPoolCache& strings,
                                                   rstl::owned_memory_arena_allocator* arena)
: mEditorId(kInvalidEditorId)
, mConnections(SScriptAllocator(arena))
, mLinks(SScriptAllocator(arena))
, mRestSize(0) {
  const CChunkDescriptor chunk(in);
  const ulong start = in.GetReadPosition();
  mEditorId = CGuid(in);
  NScriptStringPool::skip_pooled_string(in); // its name

  // The cache begins with the pool.
  CScriptLoadContext context(arena, reinterpret_cast< const CScriptStringPool< rstl::string >* >(&strings));
  const ushort connections = in.ReadUint16();
  mConnections.reserve(connections);
  for (ushort i = 0; i < connections; ++i) {
    mConnections.push_back(SConnection(in, context));
  }
  const ushort links = in.ReadUint16();
  mLinks.reserve(links);
  for (ushort i = 0; i < links; ++i) {
    mLinks.push_back(SScriptLink(in, context));
  }

  const ulong rest = chunk.GetSize() + start - in.GetReadPosition();
  if (rest != 0) {
    if (arena != nullptr) {
      uchar* block;
      arena->allocate(block, rest);
      mRest = rstl::auto_ptr< uchar >(block);
      mRest.release();
    } else {
      mRest = rstl::auto_ptr< uchar >(NEW uchar[rest]);
    }
    mRestSize = rest;
    in.Get(mRest.get(), rest, CInputStream::kRA_Advance);
  }
}

rstl::memory_description SGOComponentInstanceData::ComputeSizeFromStream(const rstl::memory_description& size,
                                                                         CInputStream& in) {
  rstl::memory_description total = size + rstl::memory_description::of< SGOComponentInstanceData >();
  const CChunkDescriptor chunk(in);
  const ulong start = in.GetReadPosition();
  CGuid editorId(in);
  NScriptStringPool::skip_pooled_string(in);
  const ushort connections = in.ReadUint16();
  for (ushort i = 0; i < connections; ++i) {
    total = SConnection::ComputeSizeFromStream(total, in);
  }
  const ushort links = in.ReadUint16();
  for (ushort i = 0; i < links; ++i) {
    total = SScriptLink::ComputeSizeFromStream(total, in);
  }
  const ulong rest = chunk.GetSize() + start - in.GetReadPosition();
  total.mSize += rest;
  in.SkipAhead(rest);
  return total;
}

rstl::memory_description SGOComponentInstanceData::ComputeSizeForClone(rstl::memory_description size,
                                                                       const SGOComponentInstanceData& from) {
  size += rstl::memory_description::of< SConnection >(ulong(from.mConnections.size()));
  size += rstl::memory_description::of< SScriptLink >(ulong(from.mLinks.size()));
  return size;
}

rstl::auto_ptr< SGOComponentInstanceData >
SGOComponentInstanceData::Clone(const rstl::ncrc_ptr< rstl::owned_memory_arena_allocator >& arena) const {
  rstl::auto_ptr< SGOComponentInstanceData > clone(NEW SGOComponentInstanceData());
  clone->mArena = arena;
  clone->mEditorId = mEditorId;
  clone->mConnections = SConnectionList(mConnections.begin(), mConnections.end(), SScriptAllocator(arena.get()));
  clone->mLinks = SScriptLinkList(mLinks.begin(), mLinks.end(), SScriptAllocator(arena.get()));
  // The clone uses the same block.
  rstl::auto_ptr< uchar > rest(mRest.get());
  rest.release();
  clone->mRest = rest;
  clone->mRestSize = mRestSize;
  return clone;
}

rstl::auto_ptr< SGOComponentInstanceData > SGOComponentInstanceData::Clone() const {
  rstl::auto_ptr< SGOComponentInstanceData > clone(NEW SGOComponentInstanceData());
  clone->mArena = mArena;
  clone->mEditorId = mEditorId;
  clone->mConnections = SConnectionList(mConnections.begin(), mConnections.end(), SScriptAllocator());
  clone->mLinks = SScriptLinkList(mLinks.begin(), mLinks.end(), SScriptAllocator());
  rstl::auto_ptr< uchar > rest(mRest.get());
  rest.release();
  clone->mRest = rest;
  clone->mRestSize = mRestSize;
  return clone;
}
