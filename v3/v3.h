#pragma once

#include "base.h"

/// π
static f64 v_pi = 3.14159265358979323846264338327950288;
/// π / 2
static f64 v_pi_over_2 = 1.570796326794896619231321691639751;
/// π / 3
static f64 v_pi_over_3 = 1.047197551196597746154214461093154;
/// π / 4
static f64 v_pi_over_4 = 0.785398163397448309615660845819876;
/// π / 6
static f64 v_pi_over_6 = 0.523598775598298873077107230546584;
/// 2π
static f64 v_two_pi = 6.283185307179586476261370021642;
/// sqrt(2)
static f64 v_sqrt2 = 1.414213562373095048801688724210;
/// sqrt(3)
static f64 v_sqrt3 = 1.732050807568877293527446341506;
/// 1 / sqrt(2)
static f64 v_inv_sqrt2 = 0.7071067811865475244008443621048490;

static f64 v_nan = 0.0 / 0.0;
static f64 v_inf = 1.0 / 0.0;
static f64 v_neginf = -(1.0 / 0.0);

static f32 v_epsf = 1e-6f;
static f64 v_eps = 1e-8;

extern f64 v_sin(f64 x);
extern f64 v_cos(f64 x);
extern f64 v_tan(f64 x);
extern void v_sincos(f64 x, f64* s, f64* c);

f32 v_absf(f32 x);
f32 v_clampf(f32 x, f32 min, f32 max);
f32 v_clamp_absf(f32 x, f32 limit);
f32 v_sqf(f32 x);
f32 v_fast_sqrtf(f32 x);

f64 v_abs(f64 x);
f64 v_clamp(f64 x, f64 min, f64 max);
f64 v_clamp_abs(f64 x, f64 limit);
f64 v_sq(f64 x);
f64 v_sqrt(f64 x);
f64 v_power(f64 x, u32 exp);
f64 v_max(f64 a, f64 b);
f64 v_min(f64 a, f64 b);

typedef f32 Vector2f[2];
typedef f32 Vector3f[3];
typedef f32 Vector4f[4];
typedef f32 Vector5f[5];
typedef f32 Vector6f[6];
typedef f64 Vector2d[2];
typedef f64 Vector3d[3];
typedef f64 Vector4d[4];
typedef f64 Vector5d[5];
typedef f64 Vector6d[6];

typedef f32  Matrix3f[9];
typedef f64 Matrix3d[9];
typedef f32  Matrix4f[16];
typedef f64 Matrix4d[16];

typedef struct
{
	Matrix3f rot;
	Vector3f pos;
}
Transformationf;

typedef struct
{
	Matrix3d rot;
	Vector3d pos;
}
Transformationd;

typedef unsigned int uint;

void v_negd_inplace(f64* v, uint count);
void v_negf_inplace(f32* v, uint count);

/*** vec3d *************************************************************************************/
void v_vec3d_set(f64* dst, f64* src);
void v_vec3d_set_zero(f64* v);
f64 v_vec3d_dot(f64* u, f64* v);
void v_vec3d_cross(f64* dst, f64* u, f64* v);
void v_vec3d_mul(f64* dst, f64* v, f64 s);
f64 v_vec3d_dist2(f64* u, f64* v);
void v_vec3d_neg_inplace(f64* v);

/*** vec2f ************************************************************************************/
void v_vec2f_set(f32* dst, f32* src);
void v_vec2f_set_zero(f32* v);
void v_vec2f_add_inplace(f32* dst, f32* v);
void v_vec2f_add(f32* dst, f32* u, f32* v);
void v_vec2f_sub(f32* dst, f32* u, f32* v);
f32 v_vec2f_dot(f32* u, f32* v);
f32 v_vec2f_cross(f32* u, f32* v);
void v_vec2f_perp(f32* dst, f32* v);
void v_vec2f_mul(f32* dst, f32* v, f32 s);
f32 v_vec2f_dist2(f32* u, f32* v);
f32 v_vec2f_length(f32* v);
void v_vec2f_normalize_inplace(f32* v);
void v_vec2f_neg(f32* dst, f32* v);
void v_vec2f_neg_inplace(f32* v);

/*** vec3f ************************************************************************************/
void v_vec3f_set(f32* dst, f32* src);
void v_vec3f_set_zero(f32* v);
void v_vec3f_add_inplace(f32* dst, f32* v);
void v_vec3f_add(f32* dst, f32* u, f32* v);
void v_vec3f_sub(f32* dst, f32* u, f32* v);
f32 v_vec3f_dot(f32* u, f32* v);
void v_vec3f_cross(f32* dst, f32* u, f32* v);
void v_vec3f_mul(f32* dst, f32* v, f32 s);
f32 v_vec3f_dist2(f32* u, f32* v);
f32 v_vec3f_length(f32* v);
void v_vec3f_neg_inplace(f32* v);

/*** vec4f ************************************************************************************/
void v_vec4f_set(f32* dst, f32* src);

/*** Matrix 4x4 ************************************************************************************/
void v_mat4f_identity(f32* mat);
void v_mat4f_mul(f32* dst, f32* a, f32* b);
void v_mat4f_mul_vec4f(f32* dst, f32* mat, f32* vec);
/** Convert between right-handed (row-major) matrix and left-handed (row-major) matrix. **/
void v_mat4f_change_handedness(f32* mat);
/** Transpose 4x4 matrix. **/
void v_mat4f_transpose(f32* mat);

/*** Rotation 3x3 ***********************************************************************************/
void v_rot3d_identity(f64* dst);
void v_rot3d_mul(f64* dst, f64* a, f64* b);
void v_rot3f_mul_vec3f(f32* dst, f32* rot, f32* vec);
/** Get 3x3 rotation matrix obtained by rotating an angle around X axis. **/
void v_rot3d_x_axis_rotation(f64* dst, f64 angle);
/** Get 3x3 rotation matrix obtained by rotating an angle around Y axis. **/
void v_rot3d_y_axis_rotation(f64* dst, f64 angle);
/** Get 3x3 rotation matrix obtained by rotating an angle around Z axis. **/
void v_rot3d_z_axis_rotation(f64* dst, f64 angle);

void v_rot3f_identity(f32* rot);
void v_rot3f_mul(f32* dst, f32* a, f32* b);
void v_rot3f_mul_vec3f(f32* dst, f32* rot, f32* vec);
/** Get 3x3 rotation matrix obtained by rotating an angle around X axis. **/
void v_rot3f_x_axis_rotation(f32* dst, f64 angle);
/** Get 3x3 rotation matrix obtained by rotating an angle around Y axis. **/
void v_rot3f_y_axis_rotation(f32* dst, f64 angle);
/** Get 3x3 rotation matrix obtained by rotating an angle around Z axis. **/
void v_rot3f_z_axis_rotation(f32* dst, f64 angle);
/** Get axis of rotation matrix. **/
void v_rot3f_get_axis(f32* dst, f32* rot, uint column);
/** Get X-axis (1st column) of rotation matrix. **/
void v_rot3f_get_x_axis(f32* dst, f32* rot);
/** Get Y-axis (2nd column) of rotation matrix. **/
void v_rot3f_get_y_axis(f32* dst, f32* rot);
/** Get Z-axis (3rd column) of rotation matrix. **/
void v_rot3f_get_z_axis(f32* dst, f32* rot);
/** Set X-axis (1st column) of rotation matrix. **/
void v_rot3f_set_x_axis(f32* dst, f32* x);
/** Set Y-axis (2nd column) of rotation matrix. **/
void v_rot3f_set_y_axis(f32* dst, f32* y);
/** Set Z-axis (3rd column) of rotation matrix. **/
void v_rot3f_set_z_axis(f32* dst, f32* z);
/** Set columns of rotation matrix. **/
void v_rot3f_set_columns(f32* dst, f32* c0, f32* c1, f32* c2);

/*** Transformation ******************************************************************************/
void v_tfd_identity(f64* rot, f64* pos);
//void v_tfd_to_mat4f(f32* dst, f64* rot, f32* pos);

/*** Transformationf *****************************************************************************/
void v_tff_identity(f32* rot, f32* pos);
void v_tff_to_mat4f(f32* mat, f32* rot, f32* pos);

/*** Transformation matrix ***********************************************************************/
/** `dst` can be the same as `src` **/
void v_tf4f_inverse(f32* dst, f32* src);
