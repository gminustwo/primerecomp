// The game has these wherever they were first used.
#include "Kyoto/DataBag/CDataBagManager.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Threads/CJob.hpp"
#include "rstl/shared_ptr.hpp"

template rstl::strong_ptr<CDataBagManager> rstl::weak_ptr<CDataBagManager>::lock() const;
template rstl::strong_ptr<IObjectStore> rstl::weak_ptr<IObjectStore>::lock() const;
template rstl::strong_ptr<NJobSystem::CJob> rstl::weak_ptr<NJobSystem::CJob>::lock() const;
