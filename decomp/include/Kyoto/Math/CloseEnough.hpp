#pragma once

class CColor4f;
class CColor4f16;
class CMatrix3f;
class CMatrix4f;
class CQuaternion;
class CQuaternionD;
class CTransform4f;
class CVector2f;
class CVector3d;
class CVector3f;
class CVector4f;
class CVector4i;

bool close_enough(const CVector3f& a, const CVector3f& b, float epsilon);
bool close_enough(const CVector4f& a, const CVector4f& b, float epsilon);
bool close_enough(const CVector2f& a, const CVector2f& b, float epsilon);
bool close_enough(const CVector3d& a, const CVector3d& b, double epsilon);
bool close_enough(const CColor4f& a, const CColor4f& b, float epsilon);
bool close_enough(const CQuaternion& a, const CQuaternion& b, float epsilon);
bool close_enough(const CTransform4f& a, const CTransform4f& b, float epsilon);
bool close_enough(const CQuaternionD& a, const CQuaternionD& b, double epsilon); // opposite ones are the same turn
bool close_enough(const CMatrix3f& a, const CMatrix3f& b, float epsilon);
bool close_enough(const CMatrix4f& a, const CMatrix4f& b, float epsilon);
bool close_enough(const CVector4i& a, const CVector4i& b, int epsilon); // only equal ones: the epsilon isn't used
bool close_enough(const CColor4f16& a, const CColor4f16& b, float epsilon);
inline bool close_enough(float a, float b, float epsilon = 0.00001f) { return __builtin_fabsf(a - b) < epsilon; }
