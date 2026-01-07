#pragma once

typedef unsigned int uint;

/// π
static double v_pi = 3.14159265358979323846264338327950288;
/// π / 2
static double v_pi_over_2 = 1.570796326794896619231321691639751;
/// π / 3
static double v_pi_over_3 = 1.047197551196597746154214461093154;
/// π / 4
static double v_pi_over_4 = 0.785398163397448309615660845819876;
/// π / 6
static double v_pi_over_6 = 0.523598775598298873077107230546584;
/// 2π
static double v_two_pi = 6.283185307179586476261370021642;
/// sqrt(2)
static double v_sqrt2 = 1.414213562373095048801688724210;
/// sqrt(3)
static double v_sqrt3 = 1.732050807568877293527446341506;
/// 1 / sqrt(2)
static double v_inv_sqrt2 = 0.7071067811865475244008443621048490;

static double v_nan = 0.0 / 0.0;
static double v_inf = 1.0 / 0.0;
static double v_neginf = -(1.0 / 0.0);

extern double v_sin(double x);
extern double v_cos(double x);
extern double v_tan(double x);

float v_absf(float x);
double v_abs(double x);
float v_clampf(float x, float min, float max);
double v_clamp(double x, double min, double max);
float v_clamp_absf(float x, float limit);
double v_clamp_abs(double x, double limit);
float v_sqf(float x);
double v_sq(double x);
float v_fast_sqrtf(float x);
double v_sqrt(double x);
double v_power(double x, uint exp);

typedef float Vector2f[2];
typedef float Vector3f[3];
typedef float Vector4f[4];
typedef float Vector5f[5];
typedef float Vector6f[6];
typedef double Vector2d[2];
typedef double Vector3d[3];
typedef double Vector4d[4];
typedef double Vector5d[5];
typedef double Vector6d[6];

typedef float  Matrix3f[9];
typedef double Matrix3d[9];
typedef float  Matrix4f[16];
typedef double Matrix4d[16];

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

void v_negd_inplace(double* v, uint count);
void v_negf_inplace(float* v, uint count);

/*** vec3d *************************************************************************************/
void v_vec3d_set(double* dst, double* src);
void v_vec3d_set_zero(double* v);
double v_vec3d_dot(double* u, double* v);
void v_vec3d_cross(double* dst, double* u, double* v);
void v_vec3d_mul(double* dst, double* v, double s);
double v_vec3d_dist2(double* u, double* v);
void v_vec3d_neg_inplace(double* v);

/*** vec3f ************************************************************************************/
void v_vec3f_set(float* dst, float* src);
void v_vec3f_set_zero(float* v);
void v_vec3f_add_inplace(float* dst, float* v);
void v_vec3f_add(float* dst, float* u, float* v);
void v_vec3f_sub(float* dst, float* u, float* v);
float v_vec3f_dot(float* u, float* v);
void v_vec3f_cross(float* dst, float* u, float* v);
void v_vec3f_mul(float* dst, float* v, float s);
float v_vec3f_dist2(float* u, float* v);
float v_vec3f_length(float* v);
void v_vec3f_neg_inplace(float* v);

/*** Matrix 4x4 ************************************************************************************/
void v_mat4f_identity(float* mat);
void v_mat4f_mul(float* dst, float* a, float* b);
void v_mat4f_mul_vec4f(float* dst, float* mat, float* vec);
/** Convert between right-handed (row-major) matrix and left-handed (row-major) matrix. **/
void v_mat4f_change_handedness(float* mat);
/** Transpose 4x4 matrix. **/
void v_mat4f_transpose(float* mat);

/*** Rotation 3x3 ***********************************************************************************/
void v_rot3d_identity(double* dst);
void v_rot3d_mul(double* dst, double* a, double* b);
void v_rot3f_mul_vec3f(float* dst, float* rot, float* vec);
/** Get 3x3 rotation matrix obtained by rotating an angle around X axis. **/
void v_rot3d_x_axis_rotation(double* dst, double angle);
/** Get 3x3 rotation matrix obtained by rotating an angle around Y axis. **/
void v_rot3d_y_axis_rotation(double* dst, double angle);
/** Get 3x3 rotation matrix obtained by rotating an angle around Z axis. **/
void v_rot3d_z_axis_rotation(double* dst, double angle);

void v_rot3f_identity(float* rot);
void v_rot3f_mul(float* dst, float* a, float* b);
void v_rot3f_mul_vec3f(float* dst, float* rot, float* vec);
/** Get 3x3 rotation matrix obtained by rotating an angle around X axis. **/
void v_rot3f_x_axis_rotation(float* dst, double angle);
/** Get 3x3 rotation matrix obtained by rotating an angle around Y axis. **/
void v_rot3f_y_axis_rotation(float* dst, double angle);
/** Get 3x3 rotation matrix obtained by rotating an angle around Z axis. **/
void v_rot3f_z_axis_rotation(float* dst, double angle);
/** Get axis of rotation matrix. **/
void v_rot3f_get_axis(float* dst, float* rot, uint column);
/** Get X-axis (1st column) of rotation matrix. **/
void v_rot3f_get_x_axis(float* dst, float* rot);
/** Get Y-axis (2nd column) of rotation matrix. **/
void v_rot3f_get_y_axis(float* dst, float* rot);
/** Get Z-axis (3rd column) of rotation matrix. **/
void v_rot3f_get_z_axis(float* dst, float* rot);
/** Set X-axis (1st column) of rotation matrix. **/
void v_rot3f_set_x_axis(float* dst, float* x);
/** Set Y-axis (2nd column) of rotation matrix. **/
void v_rot3f_set_y_axis(float* dst, float* y);
/** Set Z-axis (3rd column) of rotation matrix. **/
void v_rot3f_set_z_axis(float* dst, float* z);
/** Set columns of rotation matrix. **/
void v_rot3f_set_columns(float* dst, float* c0, float* c1, float* c2);

/*** Transformation ******************************************************************************/
void v_tfd_identity(double* rot, double* pos);
//void v_tfd_to_mat4f(float* dst, double* rot, float* pos);

/*** Transformationf *****************************************************************************/
void v_tff_identity(float* rot, float* pos);
void v_tff_to_mat4f(float* mat, float* rot, float* pos);

/*** Transformation matrix ***********************************************************************/
/** `dst` can be the same as `src` **/
void v_tf4f_inverse(float* dst, float* src);
