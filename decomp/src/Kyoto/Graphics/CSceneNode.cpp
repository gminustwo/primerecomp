#include "Kyoto/Graphics/CSceneNode.hpp"

#include "Kyoto/Graphics/CSceneNodeMsg.hpp"

void CSceneNode::RemovedFromScene(CScene&) {}

void CSceneNode::HandleMsg(CScene&, const CSceneNodeMsg&) {}

ISceneNodeMsgData::~ISceneNodeMsgData() {}

CSceneNodeMsg::CSceneNodeMsg(NSceneNode::EMsg msg, const rstl::rc_ptr< ISceneNodeMsgData >& data)
: mMsg(msg), mData(data) {}

CSceneNodeMsg::~CSceneNodeMsg() {}

ISceneNode::~ISceneNode() {}
