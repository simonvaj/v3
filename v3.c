#include "v3.h"

float v_absf(float x)
{
	if (x < 0)
	{
		x = -x;
	}
	return x;
}

double v_abs(double x)
{
	if (x < 0)
	{
		x = -x;
	}
	return x;
}

float v_clampf(float x, float min, float max)
{
	Assert(min <= max);
	if (x < min)
	{
		x = min;
	}
	else if (x > max)
	{
		x = max;
	}
	return x;
}

double v_clamp(double x, double min, double max)
{
	Assert(min <= max);
	if (x < min)
	{
		x = min;
	}
	else if (x > max)
	{
		x = max;
	}
	return x;
}

float v_clamp_absf(float x, float limit)
{
	Assert(limit >= 0);
	if (x < -limit)
	{
		x = -limit;
	}
	else if (x > limit)
	{
		x = limit;
	}
	return x;
}

double v_clamp_abs(double x, double limit)
{
	Assert(limit >= 0);
	if (x < -limit)
	{
		x = -limit;
	}
	else if (x > limit)
	{
		x = limit;
	}
	return x;
}

float v_sqf(float x)
{
	float result = x * x;
	return result;
}

double v_sq(double x)
{
	double result = x * x;
	return result;
}

float v_fast_sqrtf(float x)
{
	union { float float; uint u32; } conv;
	conv.float = x;
	conv.u32 = (conv.u32 + 0x3F76CF62) >> 1;
	return conv.float;
}

double v_sqrt(double x)
{
	/** Use Newton-Raphson **/
	double result = 0.0;
	if (x > 0)
	{
		double y = x;
		double ftol = 1e-10;
		while (1)
		{
			double next = 0.5 * (y + x / y);
			if (y - next < ftol && next - y < ftol)
			{
				break;
			}
			y = next;
		}
		result = y;
	}
	return result;
}

double v_power(double x, uint exp)
{
  double result = 1.0;
  for (uint i = 0; i < exp; i++)
  {
    result = result * x;
  }
  return result;
}
void v_negd_inplace(double* v, uint count)
{
	for (uint i = 0; i < count; i++)
	{
		v[i] = -v[i];
	}
}

void v_negf_inplace(float* v, uint count)
{
	for (uint i = 0; i < count; i++)
	{
		v[i] = -v[i];
	}
}

/*** vec3d *************************************************************************************/

void v_vec3d_set(double* dst, double* src)
{
	dst[0] = src[0];
	dst[1] = src[1];
	dst[2] = src[2];
}

void v_vec3d_set_zero(double* v)
{
  v[0] = 0.0;
  v[1] = 0.0;
  v[2] = 0.0;
}

double v_vec3d_dot(double* u, double* v)
{
  double result = u[0] * v[0] + u[1] * v[1] + u[2] * v[2];
  return result;
}

void v_vec3d_cross(double* dst, double* u, double* v)
{
  dst[0] = u[1] * v[2] - u[2] * v[1];
  dst[1] = u[2] * v[0] - u[0] * v[2];
  dst[2] = u[0] * v[1] - u[1] * v[0];
}

void v_vec3d_mul(double* dst, double* v, double s)
{
  dst[0] = v[0] * s;
  dst[1] = v[1] * s;
  dst[2] = v[2] * s;
}

double v_vec3d_dist2(double* u, double* v)
{
  double a0 = u[0] - v[0];
  double a1 = u[1] - v[1];
  double a2 = u[2] - v[2];
  double result = a0 * a0 + a1 * a1 + a2 * a2;
  return result;
}

void v_vec3d_neg_inplace(double* v)
{
  v[0] = -v[0];
  v[1] = -v[1];
  v[2] = -v[2];
}

/*** vec3f ************************************************************************************/

void v_vec3f_set(float* dst, float* src)
{
	dst[0] = src[0];
	dst[1] = src[1];
	dst[2] = src[2];
}

void v_vec3f_set_zero(float* v)
{
  v[0] = 0.0f;
  v[1] = 0.0f;
  v[2] = 0.0f;
}

void v_vec3f_add_inplace(float* dst, float* v)
{
  dst[0] += v[0];
  dst[1] += v[1];
  dst[2] += v[2];
}

void v_vec3f_add(float* dst, float* u, float* v)
{
  dst[0] = u[0] + v[0];
  dst[1] = u[1] + v[1];
  dst[2] = u[2] + v[2];
}

void v_vec3f_sub(float* dst, float* u, float* v)
{
  dst[0] = u[0] - v[0];
  dst[1] = u[1] - v[1];
  dst[2] = u[2] - v[2];
}

float v_vec3f_dot(float* u, float* v)
{
  float result = u[0] * v[0] + u[1] * v[1] + u[2] * v[2];
  return result;
}

void v_vec3f_cross(float* dst, float* u, float* v)
{
  dst[0] = u[1] * v[2] - u[2] * v[1];
  dst[1] = u[2] * v[0] - u[0] * v[2];
  dst[2] = u[0] * v[1] - u[1] * v[0];
}

void v_vec3f_mul(float* dst, float* v, float s)
{
  dst[0] = v[0] * s;
  dst[1] = v[1] * s;
  dst[2] = v[2] * s;
}

float v_vec3f_dist2(float* u, float* v)
{
  float a0 = u[0] - v[0];
  float a1 = u[1] - v[1];
  float a2 = u[2] - v[2];
  float result = a0 * a0 + a1 * a1 + a2 * a2;
  return result;
}

float v_vec3f_length(float* v)
{
  double x = v[0];
  double y = v[1];
  double z = v[2];
  float result = (float)v_sqrt(x * x + y * y + z * z);
  return result;
}

void v_vec3f_neg_inplace(float* v)
{
  v[0] = -v[0];
  v[1] = -v[1];
  v[2] = -v[2];
}

/*** Matrix 4x4 ************************************************************************************/

void v_mat4f_identity(float* m)
{
  m[ 0] = 1.0f; m[ 1] = 0.0f; m[ 2] = 0.0f; m[ 3] = 0.0f;
  m[ 4] = 0.0f; m[ 5] = 1.0f; m[ 6] = 0.0f; m[ 7] = 0.0f;
  m[ 8] = 0.0f; m[ 9] = 0.0f; m[10] = 1.0f; m[11] = 0.0f;
  m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f; m[15] = 1.0f;
}

void v_mat4f_mul(float* dst, float* a, float* b)
{
  Assert(dst != a && dst != b);
  dst[ 0] = a[ 0] * b[0] + a[ 1] * b[4] + a[ 2] * b[ 8] + a[ 3] * b[12];
  dst[ 1] = a[ 0] * b[1] + a[ 1] * b[5] + a[ 2] * b[ 9] + a[ 3] * b[13];
  dst[ 2] = a[ 0] * b[2] + a[ 1] * b[6] + a[ 2] * b[10] + a[ 3] * b[14];
  dst[ 3] = a[ 0] * b[3] + a[ 1] * b[7] + a[ 2] * b[11] + a[ 3] * b[15];

  dst[ 4] = a[ 4] * b[0] + a[ 5] * b[4] + a[ 6] * b[ 8] + a[ 7] * b[12];
  dst[ 5] = a[ 4] * b[1] + a[ 5] * b[5] + a[ 6] * b[ 9] + a[ 7] * b[13];
  dst[ 6] = a[ 4] * b[2] + a[ 5] * b[6] + a[ 6] * b[10] + a[ 7] * b[14];
  dst[ 7] = a[ 4] * b[3] + a[ 5] * b[7] + a[ 6] * b[11] + a[ 7] * b[15];

  dst[ 8] = a[ 8] * b[0] + a[ 9] * b[4] + a[10] * b[ 8] + a[11] * b[12];
  dst[ 9] = a[ 8] * b[1] + a[ 9] * b[5] + a[10] * b[ 9] + a[11] * b[13];
  dst[10] = a[ 8] * b[2] + a[ 9] * b[6] + a[10] * b[10] + a[11] * b[14];
  dst[11] = a[ 8] * b[3] + a[ 9] * b[7] + a[10] * b[11] + a[11] * b[15];

  dst[12] = a[12] * b[0] + a[13] * b[4] + a[14] * b[ 8] + a[15] * b[12];
  dst[13] = a[12] * b[1] + a[13] * b[5] + a[14] * b[ 9] + a[15] * b[13];
  dst[14] = a[12] * b[2] + a[13] * b[6] + a[14] * b[10] + a[15] * b[14];
  dst[15] = a[12] * b[3] + a[13] * b[7] + a[14] * b[11] + a[15] * b[15];
}

void v_mat4f_mul_vec4f(float* dst, float* m, float* v)
{
  dst[0] = m[ 0] * v[0] + m[ 1] * v[1] + m[ 2] * v[2] + m[ 3] * v[3];
  dst[1] = m[ 4] * v[0] + m[ 5] * v[1] + m[ 6] * v[2] + m[ 7] * v[3];
  dst[2] = m[ 8] * v[0] + m[ 9] * v[1] + m[10] * v[2] + m[11] * v[3];
  dst[3] = m[12] * v[0] + m[13] * v[1] + m[14] * v[2] + m[15] * v[3];
}

void v_mat4f_change_handedness(float* mat)
{
	mat[ 8] = -mat[ 8];
	mat[ 9] = -mat[ 9];
	mat[10] = -mat[10];
	mat[14] = -mat[14];
}

void v_mat4f_transpose(float* mat)
{
	float m01 = mat[ 1];
	float m02 = mat[ 2];
	float m03 = mat[ 3];

	float m12 = mat[ 6];
	float m13 = mat[ 7];

	float m23 = mat[11];

	mat[ 1] = mat[ 4];
	mat[ 4] = m01;
	mat[ 2] = mat[ 8];
	mat[ 8] = m02;
	mat[ 3] = mat[12];
	mat[12] = m03;
	mat[ 6] = mat[ 9];
	mat[ 9] = m12;
	mat[ 7] = mat[13];
	mat[13] = m13;
	mat[11] = mat[14];
	mat[14] = m23;
}

/*** Rotation 3x3 ***********************************************************************************/

void v_rot3d_identity(double* dst)
{
  dst[0] = 1.0;
  dst[1] = 0.0;
  dst[2] = 0.0;
  dst[3] = 0.0;
  dst[4] = 1.0;
  dst[5] = 0.0;
  dst[6] = 0.0;
  dst[7] = 0.0;
  dst[8] = 1.0;
}

void v_rot3d_mul(double* dst, double* a, double* b)
{
  double r00 = a[0] * b[0] + a[1] * b[3] + a[2] * b[6];
  double r01 = a[0] * b[1] + a[1] * b[4] + a[2] * b[7];
  double r02 = a[0] * b[2] + a[1] * b[5] + a[2] * b[8];

  a += 3;

  double r10 = a[0] * b[0] + a[1] * b[3] + a[2] * b[6];
  double r11 = a[0] * b[1] + a[1] * b[4] + a[2] * b[7];
  double r12 = a[0] * b[2] + a[1] * b[5] + a[2] * b[8];

  a += 3;

  double r20 = a[0] * b[0] + a[1] * b[3] + a[2] * b[6];
  double r21 = a[0] * b[1] + a[1] * b[4] + a[2] * b[7];
  double r22 = a[0] * b[2] + a[1] * b[5] + a[2] * b[8];

  dst[0] = r00;
  dst[1] = r01;
  dst[2] = r02;

  dst[3] = r10;
  dst[4] = r11;
  dst[5] = r12;

  dst[6] = r20;
  dst[7] = r21;
  dst[8] = r22;
}

void v_rot3f_identity(float* dst)
{
  dst[0] = 1.0f; dst[1] = 0.0f; dst[2] = 0.0f;
  dst[3] = 0.0f; dst[4] = 1.0f; dst[5] = 0.0f;
  dst[6] = 0.0f; dst[7] = 0.0f; dst[8] = 1.0f;
}

void v_rot3d_x_axis_rotation(double* dst, double angle)
{
  double c = v_cos(angle);
  double s = v_sin(angle);
  dst[0] = 1.0;
  dst[1] = 0.0;
  dst[2] = 0.0;

  dst[3] = 0.0;
  dst[4] =   c;
  dst[5] =  -s;

  dst[6] = 0.0;
  dst[7] =   s;
  dst[8] =   c;
}

void v_rot3d_y_axis_rotation(double* dst, double angle)
{
  double c = (float)v_cos(angle);
  double s = (float)v_sin(angle);
  dst[0] =   c;
  dst[1] = 0.0;
  dst[2] =   s;

  dst[3] = 0.0;
  dst[4] = 1.0;
  dst[5] = 0.0;

  dst[6] =  -s;
  dst[7] = 0.0;
  dst[8] =   c;
}

void v_rot3d_z_axis_rotation(double* dst, double angle)
{
  double c = v_cos(angle);
  double s = v_sin(angle);
  dst[0] =    c;
  dst[1] =   -s;
  dst[2] = 0.0;

  dst[3] =    s;
  dst[4] =    c;
  dst[5] = 0.0;

  dst[6] = 0.0;
  dst[7] = 0.0;
  dst[8] = 1.0;
}

void v_rot3f_get_axis(float* dst, float* rot, uint column)
{
	Assert(column < 3);
	dst[0] = rot[column + 0];
	dst[1] = rot[column + 3];
	dst[2] = rot[column + 6];
}

void v_rot3f_get_x_axis(float* dst, float* rot)
{
  dst[0] = rot[0];
  dst[1] = rot[3];
  dst[2] = rot[6];
}

void v_rot3f_get_y_axis(float* dst, float* rot)
{
  dst[0] = rot[1];
  dst[1] = rot[4];
  dst[2] = rot[7];
}

void v_rot3f_get_z_axis(float* dst, float* rot)
{
  dst[0] = rot[2];
  dst[1] = rot[5];
  dst[2] = rot[8];
}

void v_rot3f_set_x_axis(float* dst, float* x)
{
  dst[0] = x[0];
  dst[3] = x[1];
  dst[6] = x[2];
}

void v_rot3f_set_y_axis(float* dst, float* y)
{
  dst[1] = y[0];
  dst[4] = y[1];
  dst[7] = y[2];
}

void v_rot3f_set_z_axis(float* dst, float* z)
{
  dst[2] = z[0];
  dst[5] = z[1];
  dst[8] = z[2];
}

void v_rot3f_set_columns(float* dst, float* c0, float* c1, float* c2)
{
  v_rot3f_set_x_axis(dst, c0);
  v_rot3f_set_y_axis(dst, c1);
  v_rot3f_set_z_axis(dst, c2);
}

void v_rot3f_mul(float* dst, float* a, float* b)
{
  float r00 = a[0] * b[0] + a[1] * b[3] + a[2] * b[6];
  float r01 = a[0] * b[1] + a[1] * b[4] + a[2] * b[7];
  float r02 = a[0] * b[2] + a[1] * b[5] + a[2] * b[8];

  a += 3;

  float r10 = a[0] * b[0] + a[1] * b[3] + a[2] * b[6];
  float r11 = a[0] * b[1] + a[1] * b[4] + a[2] * b[7];
  float r12 = a[0] * b[2] + a[1] * b[5] + a[2] * b[8];

  a += 3;

  float r20 = a[0] * b[0] + a[1] * b[3] + a[2] * b[6];
  float r21 = a[0] * b[1] + a[1] * b[4] + a[2] * b[7];
  float r22 = a[0] * b[2] + a[1] * b[5] + a[2] * b[8];

  dst[0] = r00;
  dst[1] = r01;
  dst[2] = r02;

  dst[3] = r10;
  dst[4] = r11;
  dst[5] = r12;

  dst[6] = r20;
  dst[7] = r21;
  dst[8] = r22;
}

void v_rot3f_mul_vec3f(float* dst, float* rot, float* vec)
{
  float* r = rot;
  dst[0] = v_vec3f_dot(r, vec);
  r += 3;
  dst[1] = v_vec3f_dot(r, vec);
  r += 3;
  dst[2] = v_vec3f_dot(r, vec);
}

void v_rot3f_x_axis_rotation(float* dst, double angle)
{
  float c = (float)v_cos(angle);
  float s = (float)v_sin(angle);
  dst[0] = 1.0f;
  dst[1] = 0.0f;
  dst[2] = 0.0f;

  dst[3] = 0.0f;
  dst[4] =    c;
  dst[5] =   -s;

  dst[6] = 0.0f;
  dst[7] =    s;
  dst[8] =    c;
}

void v_rot3f_y_axis_rotation(float* dst, double angle)
{
  float c = (float)v_cos(angle);
  float s = (float)v_sin(angle);
  dst[0] =    c;
  dst[1] = 0.0f;
  dst[2] =    s;

  dst[3] = 0.0f;
  dst[4] = 1.0f;
  dst[5] = 0.0f;

  dst[6] =   -s;
  dst[7] = 0.0f;
  dst[8] =    c;
}

void v_rot3f_z_axis_rotation(float* dst, double angle)
{
  float c = (float)v_cos(angle);
  float s = (float)v_sin(angle);
  dst[0] =    c;
  dst[1] =   -s;
  dst[2] = 0.0f;

  dst[3] =    s;
  dst[4] =    c;
  dst[5] = 0.0f;

  dst[6] = 0.0f;
  dst[7] = 0.0f;
  dst[8] = 1.0f;
}

/*** Transformation ******************************************************************************/

void v_tfd_identity(double* rot, double* pos)
{
  v_rot3d_identity(rot);
  v_vec3d_set_zero(pos);
}

/*** Transformationf *****************************************************************************/

void v_tff_identity(float* rot, float* pos)
{
  v_rot3f_identity(rot);
  v_vec3f_set_zero(pos);
}

void v_tff_to_mat4f(float* m, float* rot, float* pos)
{
  float* r = rot;
  float* p = pos;
  m[ 0] = *r++;
  m[ 1] = *r++;
  m[ 2] = *r++;
  m[ 3] = *p++;

  m[ 4] = *r++;
  m[ 5] = *r++;
  m[ 6] = *r++;
  m[ 7] = *p++;

  m[ 8] = *r++;
  m[ 9] = *r++;
  m[10] = *r++;
  m[11] = *p++;

  m[12] = 0.0f;
  m[13] = 0.0f;
  m[14] = 0.0f;
  m[15] = 1.0f;
}

/*** Transformation matrix ***********************************************************************/

void v_tf4f_inverse(float* dst, float* src)
{
  Assert(dst);
  Assert(src);

  float r00 = src[ 0];
  float r01 = src[ 1];
  float r02 = src[ 2];
  float   x = src[ 3];

  float r10 = src[ 4];
  float r11 = src[ 5];
  float r12 = src[ 6];
  float   y = src[ 7];

  float r20 = src[ 8];
  float r21 = src[ 9];
  float r22 = src[10];
  float   z = src[11];

  dst[ 0] = r00;
  dst[ 1] = r10;
  dst[ 2] = r20;
  dst[ 3] = -(r00 * x + r10 * y + r20 * z);

  dst[ 4] = r01;
  dst[ 5] = r11;
  dst[ 6] = r21;
  dst[ 7] = -(r01 * x + r11 * y + r21 * z);

  dst[ 8] = r02;
  dst[ 9] = r12;
  dst[10] = r22;
  dst[11] = -(r02 * x + r12 * y + r22 * z);

  dst[12] = 0.0f;
  dst[13] = 0.0f;
  dst[14] = 0.0f;
  dst[15] = 1.0f;
}
