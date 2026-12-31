#include "MetroidPrime/Enemies/CPoisonInfoMP1.hpp"

#include "Kyoto/Streams/CInputStream.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"

CPoisonInfoMP1::CPoisonInfoMP1(CInputStream& in, const CObjectId& id)
: mPropertyCount(in.Get< int >())
, mParticle(NParticleUtilsMP1::build_gen_description(CObjectId(in), id))
, mDamageInfo(in)
, mSpline(in, nullptr)
, x88_(in.Get< float >())
, x8c_(in.Get< float >())
, x90_(in.Get< float >())
, mTexture(in)
, xa4_0_(in.ReadBool())
, xa4_1_(in.ReadBool())
, xa4_2_(in.ReadBool())
, xa4_3_(in.ReadBool()) {}

CPoisonInfoMP1::CPoisonInfoMP1(const TToken< CGenDescription >& particle,
                               const CDamageInfoMP1& damage, const CMayaSpline& spline, bool flag3,
                               float x88, CObjectId texture, float x8c, float x90, bool flag0,
                               bool flag1, bool flag2)
: mPropertyCount(10)
, mParticle(particle)
, mDamageInfo(damage)
, mSpline(spline)
, x88_(x88)
, x8c_(x8c)
, x90_(x90)
, mTexture(texture)
, xa4_0_(flag0)
, xa4_1_(flag1)
, xa4_2_(flag2)
, xa4_3_(flag3) {}
