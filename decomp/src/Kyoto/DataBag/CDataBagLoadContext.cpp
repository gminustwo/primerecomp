#include "Kyoto/DataBag/CDataBagLoadContext.hpp"

const CGuid CDataStreamDataBagContext::skDataContextId =
    CGuid(0x1b0dd48b, 0x5741, 0x41bf, 0x9b, 0x6e, 0xf3, 0x4b, 0xb7, 0xa3, 0xff, 0x11);

// Room for one more, by so many at a time.
template < typename T >
static inline void MakeRoom(rstl::vector< T >& items, int step) {
  if (uint(items.capacity()) < uint(items.size() + 1)) {
    items.reserve(ulong(long(items.capacity()) + step));
  }
}

CDataBagLoadContext::CDataBagLoadContext() {}

CDataBagLoadContext::~CDataBagLoadContext() {}

void CDataBagLoadContext::AddData(const rstl::ncrc_ptr< CGroupDataBag >& data) {
  MakeRoom(mData, 4);
  mData.push_back(data);
}

void CDataBagLoadContext::AddFix(const CGuid& data, const CGuid& parent) {
  MakeRoom(mFixes, 16);
  mFixes.push_back(data);
  MakeRoom(mFixes, 16);
  mFixes.push_back(parent);
}

const rstl::ncrc_ptr< CGroupDataBag >* CDataBagLoadContext::GetDataById(const CGuid& id) const {
  for (int i = 0; i < mData.size(); ++i) {
    if (*mData[i]->GetId() == id) {
      return &mData[i];
    }
  }
  return nullptr;
}

rstl::ncrc_ptr< CGroupDataBag >* CDataBagLoadContext::DataById(const CGuid& id) {
  for (int i = 0; i < mData.size(); ++i) {
    if (*mData[i]->GetId() == id) {
      return &mData[i];
    }
  }
  return nullptr;
}

void CDataBagLoadContext::ReserveBack(int count) { mData.reserve_back(ulong(count)); }

bool CDataBagLoadContext::PatchInheritance() {
  for (int i = 0; i < mFixes.size(); i += 2) {
    const rstl::ncrc_ptr< CGroupDataBag >* parent = GetDataById(mFixes[i | 1]);
    if (!parent) {
      return false;
    }
    rstl::ncrc_ptr< CGroupDataBag >* data = DataById(mFixes[i]);
    if (!data) {
      return false;
    }
    (*data)->SetParent(*parent);
  }
  return true;
}

CDataStreamDataBagContext::CDataStreamDataBagContext(CDataBagLoadContext& context,
                                                     CDataStream& stream)
: CDataStreamContext(skDataContextId, stream), mContext(context) {}

CDataStreamDataBagContext::~CDataStreamDataBagContext() {}
