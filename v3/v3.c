#include "v3/v3.h"

extern f64 v_sin(f64 x);
extern f64 v_cos(f64 x);

f32 v_absf(f32 x)
{
	if (x < 0)
	{
		x = -x;
	}
	return x;
}

f64 v_abs(f64 x)
{
	if (x < 0)
	{
		x = -x;
	}
	return x;
}

f32 v_clampf(f32 x, f32 min, f32 max)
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

f64 v_clamp(f64 x, f64 min, f64 max)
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

f32 v_clamp_absf(f32 x, f32 limit)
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

f64 v_clamp_abs(f64 x, f64 limit)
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

f32 v_sqf(f32 x)
{
	f32 result = x * x;
	return result;
}

f64 v_sq(f64 x)
{
	f64 result = x * x;
	return result;
}

f32 v_fast_sqrtf(f32 x)
{
	union { f32 f; u32 u; } conv;
	conv.f = x;
	conv.u = (conv.u + 0x3F76CF62) >> 1;
	return conv.f;
}

f64 v_sqrt(f64 x)
{
	/** Use Newton-Raphson **/
	f64 result = 0.0;
	if (x > 0)
	{
		f64 y = x;
		f64 ftol = 1e-10;
		while (1)
		{
			f64 next = 0.5 * (y + x / y);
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

f64 v_power(f64 x, u32 exp)
{
  f64 result = 1.0;
  for (u32 i = 0; i < exp; i++)
  {
    result = result * x;
  }
  return result;
}

f64 v_max(f64 a, f64 b)
{
	f64 result = a > b ? a : b;
	return result;
}

f64 v_min(f64 a, f64 b)
{
	f64 result = a < b ? a : b;
	return result;
}

void v_negd_inplace(f64* v, uint count)
{
	for (uint i = 0; i < count; i++)
	{
		v[i] = -v[i];
	}
}

void v_negf_inplace(f32* v, uint count)
{
	for (uint i = 0; i < count; i++)
	{
		v[i] = -v[i];
	}
}

/*** vec3d *************************************************************************************/

void v_vec3d_set(f64* dst, f64* src)
{
	dst[0] = src[0];
	dst[1] = src[1];
	dst[2] = src[2];
}

void v_vec3d_set_zero(f64* v)
{
  v[0] = 0.0;
  v[1] = 0.0;
  v[2] = 0.0;
}

f64 v_vec3d_dot(f64* u, f64* v)
{
  f64 result = u[0] * v[0] + u[1] * v[1] + u[2] * v[2];
  return result;
}

void v_vec3d_cross(f64* dst, f64* u, f64* v)
{
  dst[0] = u[1] * v[2] - u[2] * v[1];
  dst[1] = u[2] * v[0] - u[0] * v[2];
  dst[2] = u[0] * v[1] - u[1] * v[0];
}

void v_vec3d_mul(f64* dst, f64* v, f64 s)
{
  dst[0] = v[0] * s;
  dst[1] = v[1] * s;
  dst[2] = v[2] * s;
}

f64 v_vec3d_dist2(f64* u, f64* v)
{
  f64 a0 = u[0] - v[0];
  f64 a1 = u[1] - v[1];
  f64 a2 = u[2] - v[2];
  f64 result = a0 * a0 + a1 * a1 + a2 * a2;
  return result;
}

void v_vec3d_neg_inplace(f64* v)
{
  v[0] = -v[0];
  v[1] = -v[1];
  v[2] = -v[2];
}

/*** vec2f ************************************************************************************/

void v_vec2f_set(f32* dst, f32* src)
{
	dst[0] = src[0];
	dst[1] = src[1];
}

void v_vec2f_set_zero(f32* v)
{
  v[0] = 0.0f;
  v[1] = 0.0f;
}

void v_vec2f_add_inplace(f32* dst, f32* v)
{
  dst[0] += v[0];
  dst[1] += v[1];
}

void v_vec2f_add(f32* dst, f32* u, f32* v)
{
  dst[0] = u[0] + v[0];
  dst[1] = u[1] + v[1];
}

void v_vec2f_sub(f32* dst, f32* u, f32* v)
{
  dst[0] = u[0] - v[0];
  dst[1] = u[1] - v[1];
}

f32 v_vec2f_dot(f32* u, f32* v)
{
  f32 result = u[0] * v[0] + u[1] * v[1];
  return result;
}

f32 v_vec2f_cross(f32* u, f32* v)
{
  f32 result = u[0] * v[1] - u[1] * v[0];
  return result;
}

void v_vec2f_perp(f32* dst, f32* src)
{
	dst[0] = -src[1];
	dst[1] = src[0];
}

void v_vec2f_mul(f32* dst, f32* v, f32 s)
{
  dst[0] = v[0] * s;
  dst[1] = v[1] * s;
}

f32 v_vec2f_dist2(f32* u, f32* v)
{
  f32 a0 = u[0] - v[0];
  f32 a1 = u[1] - v[1];
  f32 result = a0 * a0 + a1 * a1;
  return result;
}

f32 v_vec2f_length(f32* v)
{
  f64 x = v[0];
  f64 y = v[1];
  f32 result = (f32)v_sqrt(x * x + y * y);
  return result;
}

void v_vec2f_normalize_inplace(f32* v)
{
  f32 x = v[0];
  f32 y = v[1];
  f32 len2 = x * x + y * y;
  if (len2 > v_epsf)
  {
    f64 factor = 1.0 / v_sqrt(len2);
    v[0] = (f32)(v[0] * factor);
    v[1] = (f32)(v[1] * factor);
  }
}

void v_vec2f_neg(f32* dst, f32* v)
{
  dst[0] = -v[0];
  dst[1] = -v[1];
}

void v_vec2f_neg_inplace(f32* v)
{
  v[0] = -v[0];
  v[1] = -v[1];
}

/*** vec3f ************************************************************************************/

void v_vec3f_set(f32* dst, f32* src)
{
  dst[0] = src[0];
  dst[1] = src[1];
  dst[2] = src[2];
}

void v_vec3f_set_zero(f32* v)
{
  v[0] = 0.0f;
  v[1] = 0.0f;
  v[2] = 0.0f;
}

void v_vec3f_add_inplace(f32* dst, f32* v)
{
  dst[0] += v[0];
  dst[1] += v[1];
  dst[2] += v[2];
}

void v_vec3f_add(f32* dst, f32* u, f32* v)
{
  dst[0] = u[0] + v[0];
  dst[1] = u[1] + v[1];
  dst[2] = u[2] + v[2];
}

void v_vec3f_sub(f32* dst, f32* u, f32* v)
{
  dst[0] = u[0] - v[0];
  dst[1] = u[1] - v[1];
  dst[2] = u[2] - v[2];
}

f32 v_vec3f_dot(f32* u, f32* v)
{
  f32 result = u[0] * v[0] + u[1] * v[1] + u[2] * v[2];
  return result;
}

void v_vec3f_cross(f32* dst, f32* u, f32* v)
{
  dst[0] = u[1] * v[2] - u[2] * v[1];
  dst[1] = u[2] * v[0] - u[0] * v[2];
  dst[2] = u[0] * v[1] - u[1] * v[0];
}

void v_vec3f_mul(f32* dst, f32* v, f32 s)
{
  dst[0] = v[0] * s;
  dst[1] = v[1] * s;
  dst[2] = v[2] * s;
}

f32 v_vec3f_dist2(f32* u, f32* v)
{
  f32 a0 = u[0] - v[0];
  f32 a1 = u[1] - v[1];
  f32 a2 = u[2] - v[2];
  f32 result = a0 * a0 + a1 * a1 + a2 * a2;
  return result;
}

f32 v_vec3f_length(f32* v)
{
  f64 x = v[0];
  f64 y = v[1];
  f64 z = v[2];
  f32 result = (f32)v_sqrt(x * x + y * y + z * z);
  return result;
}

void v_vec3f_neg_inplace(f32* v)
{
  v[0] = -v[0];
  v[1] = -v[1];
  v[2] = -v[2];
}

/*** vec4f ************************************************************************************/

void v_vec4f_set(f32* dst, f32* src)
{
	dst[0] = src[0];
	dst[1] = src[1];
	dst[2] = src[2];
	dst[3] = src[3];
}

void v_vec4f_set_zero(f32* v)
{
  v[0] = 0.0f;
  v[1] = 0.0f;
  v[2] = 0.0f;
  v[3] = 0.0f;
}

void v_vec4f_add_inplace(f32* dst, f32* v)
{
  dst[0] += v[0];
  dst[1] += v[1];
  dst[2] += v[2];
  dst[3] += v[3];
}

void v_vec4f_add(f32* dst, f32* u, f32* v)
{
  dst[0] = u[0] + v[0];
  dst[1] = u[1] + v[1];
  dst[2] = u[2] + v[2];
  dst[3] = u[3] + v[3];
}

void v_vec4f_sub(f32* dst, f32* u, f32* v)
{
  dst[0] = u[0] - v[0];
  dst[1] = u[1] - v[1];
  dst[2] = u[2] - v[2];
  dst[3] = u[3] - v[3];
}

void v_vec4f_mul(f32* dst, f32* v, f32 s)
{
  dst[0] = v[0] * s;
  dst[1] = v[1] * s;
  dst[2] = v[2] * s;
  dst[3] = v[3] * s;
}

f32 v_vec4f_dist2(f32* u, f32* v)
{
  f32 a0 = u[0] - v[0];
  f32 a1 = u[1] - v[1];
  f32 a2 = u[2] - v[2];
  f32 a3 = u[3] - v[3];
  f32 result = a0 * a0 + a1 * a1 + a2 * a2 + a3 * a3;
  return result;
}

f32 v_vec4f_length(f32* v)
{
  f64 x = v[0];
  f64 y = v[1];
  f64 z = v[2];
  f64 w = v[3];
  f32 result = (f32)v_sqrt(x * x + y * y + z * z + w * w);
  return result;
}

void v_vec4f_neg_inplace(f32* v)
{
  v[0] = -v[0];
  v[1] = -v[1];
  v[2] = -v[2];
  v[3] = -v[3];
}

/*** Matrix 4x4 ************************************************************************************/

void v_mat4f_identity(f32* m)
{
  m[ 0] = 1.0f; m[ 1] = 0.0f; m[ 2] = 0.0f; m[ 3] = 0.0f;
  m[ 4] = 0.0f; m[ 5] = 1.0f; m[ 6] = 0.0f; m[ 7] = 0.0f;
  m[ 8] = 0.0f; m[ 9] = 0.0f; m[10] = 1.0f; m[11] = 0.0f;
  m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f; m[15] = 1.0f;
}

void v_mat4f_mul(f32* dst, f32* a, f32* b)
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

void v_mat4f_mul_vec4f(f32* dst, f32* m, f32* v)
{
  dst[0] = m[ 0] * v[0] + m[ 1] * v[1] + m[ 2] * v[2] + m[ 3] * v[3];
  dst[1] = m[ 4] * v[0] + m[ 5] * v[1] + m[ 6] * v[2] + m[ 7] * v[3];
  dst[2] = m[ 8] * v[0] + m[ 9] * v[1] + m[10] * v[2] + m[11] * v[3];
  dst[3] = m[12] * v[0] + m[13] * v[1] + m[14] * v[2] + m[15] * v[3];
}

void v_mat4f_change_handedness(f32* mat)
{
	mat[ 8] = -mat[ 8];
	mat[ 9] = -mat[ 9];
	mat[10] = -mat[10];
	mat[14] = -mat[14];
}

void v_mat4f_transpose(f32* mat)
{
	f32 m01 = mat[ 1];
	f32 m02 = mat[ 2];
	f32 m03 = mat[ 3];

	f32 m12 = mat[ 6];
	f32 m13 = mat[ 7];

	f32 m23 = mat[11];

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

void v_rot3d_identity(f64* dst)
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

void v_rot3d_mul(f64* dst, f64* a, f64* b)
{
  f64 r00 = a[0] * b[0] + a[1] * b[3] + a[2] * b[6];
  f64 r01 = a[0] * b[1] + a[1] * b[4] + a[2] * b[7];
  f64 r02 = a[0] * b[2] + a[1] * b[5] + a[2] * b[8];

  a += 3;

  f64 r10 = a[0] * b[0] + a[1] * b[3] + a[2] * b[6];
  f64 r11 = a[0] * b[1] + a[1] * b[4] + a[2] * b[7];
  f64 r12 = a[0] * b[2] + a[1] * b[5] + a[2] * b[8];

  a += 3;

  f64 r20 = a[0] * b[0] + a[1] * b[3] + a[2] * b[6];
  f64 r21 = a[0] * b[1] + a[1] * b[4] + a[2] * b[7];
  f64 r22 = a[0] * b[2] + a[1] * b[5] + a[2] * b[8];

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

void v_rot3f_identity(f32* dst)
{
  dst[0] = 1.0f; dst[1] = 0.0f; dst[2] = 0.0f;
  dst[3] = 0.0f; dst[4] = 1.0f; dst[5] = 0.0f;
  dst[6] = 0.0f; dst[7] = 0.0f; dst[8] = 1.0f;
}

void v_rot3d_x_axis_rotation(f64* dst, f64 angle)
{
  f64 c = v_cos(angle);
  f64 s = v_sin(angle);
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

void v_rot3d_y_axis_rotation(f64* dst, f64 angle)
{
  f64 c = (f32)v_cos(angle);
  f64 s = (f32)v_sin(angle);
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

void v_rot3d_z_axis_rotation(f64* dst, f64 angle)
{
  f64 c = v_cos(angle);
  f64 s = v_sin(angle);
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

void v_rot3f_get_axis(f32* dst, f32* rot, uint column)
{
	Assert(column < 3);
	dst[0] = rot[column + 0];
	dst[1] = rot[column + 3];
	dst[2] = rot[column + 6];
}

void v_rot3f_get_x_axis(f32* dst, f32* rot)
{
  dst[0] = rot[0];
  dst[1] = rot[3];
  dst[2] = rot[6];
}

void v_rot3f_get_y_axis(f32* dst, f32* rot)
{
  dst[0] = rot[1];
  dst[1] = rot[4];
  dst[2] = rot[7];
}

void v_rot3f_get_z_axis(f32* dst, f32* rot)
{
  dst[0] = rot[2];
  dst[1] = rot[5];
  dst[2] = rot[8];
}

void v_rot3f_set_x_axis(f32* dst, f32* x)
{
  dst[0] = x[0];
  dst[3] = x[1];
  dst[6] = x[2];
}

void v_rot3f_set_y_axis(f32* dst, f32* y)
{
  dst[1] = y[0];
  dst[4] = y[1];
  dst[7] = y[2];
}

void v_rot3f_set_z_axis(f32* dst, f32* z)
{
  dst[2] = z[0];
  dst[5] = z[1];
  dst[8] = z[2];
}

void v_rot3f_set_columns(f32* dst, f32* c0, f32* c1, f32* c2)
{
  v_rot3f_set_x_axis(dst, c0);
  v_rot3f_set_y_axis(dst, c1);
  v_rot3f_set_z_axis(dst, c2);
}

void v_rot3f_mul(f32* dst, f32* a, f32* b)
{
  f32 r00 = a[0] * b[0] + a[1] * b[3] + a[2] * b[6];
  f32 r01 = a[0] * b[1] + a[1] * b[4] + a[2] * b[7];
  f32 r02 = a[0] * b[2] + a[1] * b[5] + a[2] * b[8];

  a += 3;

  f32 r10 = a[0] * b[0] + a[1] * b[3] + a[2] * b[6];
  f32 r11 = a[0] * b[1] + a[1] * b[4] + a[2] * b[7];
  f32 r12 = a[0] * b[2] + a[1] * b[5] + a[2] * b[8];

  a += 3;

  f32 r20 = a[0] * b[0] + a[1] * b[3] + a[2] * b[6];
  f32 r21 = a[0] * b[1] + a[1] * b[4] + a[2] * b[7];
  f32 r22 = a[0] * b[2] + a[1] * b[5] + a[2] * b[8];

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

void v_rot3f_mul_vec3f(f32* dst, f32* rot, f32* vec)
{
  f32* r = rot;
  dst[0] = v_vec3f_dot(r, vec);
  r += 3;
  dst[1] = v_vec3f_dot(r, vec);
  r += 3;
  dst[2] = v_vec3f_dot(r, vec);
}

void v_rot3f_x_axis_rotation(f32* dst, f64 angle)
{
  f32 c = (f32)v_cos(angle);
  f32 s = (f32)v_sin(angle);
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

void v_rot3f_y_axis_rotation(f32* dst, f64 angle)
{
  f32 c = (f32)v_cos(angle);
  f32 s = (f32)v_sin(angle);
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

void v_rot3f_z_axis_rotation(f32* dst, f64 angle)
{
  f32 c = (f32)v_cos(angle);
  f32 s = (f32)v_sin(angle);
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

void v_tfd_identity(f64* rot, f64* pos)
{
  v_rot3d_identity(rot);
  v_vec3d_set_zero(pos);
}

// void v_tfd_to_mat4f(f32* dst, f64* rot, f64* pos)
// {
//   f64* r = rot;
//   dst[ 0] = (f32)*r++;
//   dst[ 1] = (f32)*r++;
//   dst[ 2] = (f32)*r++;
//   dst[ 4] = (f32)*r++;
//   dst[ 5] = (f32)*r++;
//   dst[ 6] = (f32)*r++;
//   dst[ 8] = (f32)*r++;
//   dst[ 9] = (f32)*r++;
//   dst[10] = (f32)*r++;
//   f64* p = pos;
//   dst[ 3] = (f32)*p++;
//   dst[ 7] = (f32)*p++;
//   dst[11] = (f32)*p++;
// }

/*** Transformationf *****************************************************************************/

void v_tff_identity(f32* rot, f32* pos)
{
  v_rot3f_identity(rot);
  v_vec3f_set_zero(pos);
}

void v_tff_to_mat4f(f32* m, f32* rot, f32* pos)
{
  f32* r = rot;
  f32* p = pos;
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

void v_tf4f_inverse(f32* dst, f32* src)
{
  Assert(dst);
  Assert(src);

  f32 r00 = src[ 0];
  f32 r01 = src[ 1];
  f32 r02 = src[ 2];
  f32   x = src[ 3];

  f32 r10 = src[ 4];
  f32 r11 = src[ 5];
  f32 r12 = src[ 6];
  f32   y = src[ 7];

  f32 r20 = src[ 8];
  f32 r21 = src[ 9];
  f32 r22 = src[10];
  f32   z = src[11];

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
