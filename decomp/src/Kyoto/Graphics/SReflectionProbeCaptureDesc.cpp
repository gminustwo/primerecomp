#include "Kyoto/Graphics/SReflectionProbeCaptureDesc.hpp"

SReflectionProbeCaptureDesc::SReflectionProbeCaptureDesc()
: mGuid(CGuid::skInvalidGuidBase), mPosition(CVector3f::skZeroVector), x44_(0), mSize(128), mNear(0.125f), mFar(256.f) {}

SReflectionProbeCaptureDesc::SReflectionProbeCaptureDesc(const rstl::rc_ptr< ISceneNodeHandle >& node,
                                                         const rstl::string& name, const CGuid& guid,
                                                         const CVector3f& position, uchar a, uint size, float near,
                                                         float far)
: mNode(node), mName(name), mGuid(guid), mPosition(position), x44_(a), mSize(size), mNear(near), mFar(far) {}

SReflectionProbeCaptureParams::SReflectionProbeCaptureParams(const rstl::vector< SReflectionProbeCaptureDesc >& probes,
                                                             const CFilePath& path, const CGuid& id,
                                                             TCallback callback, void* context)
: mProbes(probes), mPath(path), mId(id), mCallback(callback), mContext(context) {}
