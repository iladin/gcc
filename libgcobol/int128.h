#ifndef INT128_H_
#define INT128_H_

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreorder"

struct gcob_int128;
struct uint128_s {
#if __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
  unsigned long long l, h;
#else
  unsigned long long h, l;
#endif
};
struct uint128 {
#if __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
  unsigned long long l, h;
#else
  unsigned long long h, l;
#endif
  uint128 () = default;
  constexpr uint128 (int x) noexcept : l (x), h ( x < 0 ? -1 : 0) {}
  constexpr uint128 (unsigned x) noexcept : l (x), h (0) {}
  constexpr uint128 (long x) noexcept : l (x), h ( x < 0 ? -1 : 0) {}
  constexpr uint128 (unsigned long x) noexcept : l (x), h (0) {}
  constexpr uint128 (long long x) noexcept : l (x), h ( x < 0 ? -1 : 0) {}
  constexpr uint128 (unsigned long long x) noexcept : l (x), h (0) {}
  constexpr uint128 (const uint128 &) = default;
  constexpr uint128 (const gcob_int128 &) noexcept;
  constexpr uint128 (const uint128_s &x) noexcept : l (x.l), h (x.h) {}
  constexpr uint128 (_Float32 x) noexcept : l (0), h (0)
  {
    _Float64 y = x;
    h = y / 0x1p64f64;
    l = y - (_Float64) h * 0x1p64f64;
  }
#if __FLT_MANT_DIG__ == __FLT32_MANT_DIG__ \
    && __FLT_MIN_EXP__ == __FLT32_MIN_EXP__
  constexpr uint128 (float x) noexcept : l (0), h (0)
  {
    _Float64 y = x;
    h = y / 0x1p64f64;
    l = y - (_Float64) h * 0x1p64f64;
  }
#endif
  constexpr uint128 (_Float64 x) noexcept : l (0), h (0)
  {
    h = x / 0x1p64f64;
    l = x - (_Float64) h * 0x1p64f64;
  }
#if __DBL_MANT_DIG__ == __FLT64_MANT_DIG__ \
    && __DBL_MIN_EXP__ == __FLT64_MIN_EXP__
  constexpr uint128 (double x) noexcept : l (0), h (0)
  {
    h = x / 0x1p64f64;
    l = x - (_Float64) h * 0x1p64f64;
  }
#endif
  constexpr uint128 (_Float128 x) noexcept : l (0), h (0)
  {
    h = x / 0x1p64f128;
    l = x - (_Float128) h * 0x1p64f128;
  }
  constexpr uint128 &operator= (int x) noexcept
  {
    l = x;
    h = x < 0 ? -1 : 0;
    return *this;
  }
  constexpr uint128 &operator= (unsigned x) noexcept
  {
    l = x;
    h = 0;
    return *this;
  }
  constexpr uint128 &operator= (long x) noexcept
  {
    l = x;
    h = x < 0 ? -1 : 0;
    return *this;
  }
  constexpr uint128 &operator= (unsigned long x) noexcept
  {
    l = x;
    h = 0;
    return *this;
  }
  constexpr uint128 &operator= (long long x) noexcept
  {
    l = x;
    h = x < 0 ? -1 : 0;
    return *this;
  }
  constexpr uint128 &operator= (unsigned long long x) noexcept
  {
    l = x;
    h = 0;
    return *this;
  }
  constexpr uint128 &operator= (const uint128 &x) = default;
  constexpr uint128 &operator= (const gcob_int128 &x) noexcept;
  constexpr uint128 &operator= (_Float32 x) noexcept
  {
    uint128 t = x;
    l = t.l;
    h = t.h;
    return *this;
  }
#if __FLT_MANT_DIG__ == __FLT32_MANT_DIG__ \
    && __FLT_MIN_EXP__ == __FLT32_MIN_EXP__
  constexpr uint128 &operator= (float x) noexcept
  {
    uint128 t = x;
    l = t.l;
    h = t.h;
    return *this;
  }
#endif
  constexpr uint128 &operator= (_Float64 x) noexcept
  {
    uint128 t = x;
    l = t.l;
    h = t.h;
    return *this;
  }
#if __DBL_MANT_DIG__ == __FLT64_MANT_DIG__ \
    && __DBL_MIN_EXP__ == __FLT64_MIN_EXP__
  constexpr uint128 &operator= (double x) noexcept
  {
    uint128 t = x;
    l = t.l;
    h = t.h;
    return *this;
  }
#endif
  constexpr uint128 &operator= (_Float128 x) noexcept
  {
    uint128 t = x;
    l = t.l;
    h = t.h;
    return *this;
  }
  constexpr explicit operator bool () const noexcept { return l || h; }
  constexpr explicit operator char () const noexcept { return l; }
  constexpr explicit operator signed char () const noexcept { return l; }
  constexpr explicit operator unsigned char () const noexcept { return l; }
  constexpr explicit operator short () const noexcept { return l; }
  constexpr explicit operator unsigned short () const noexcept { return l; }
  constexpr explicit operator int () const noexcept { return l; }
  constexpr explicit operator unsigned int () const noexcept { return l; }
  constexpr explicit operator long () const noexcept { return l; }
  constexpr explicit operator unsigned long () const noexcept { return l; }
  constexpr explicit operator long long () const noexcept { return l; }
  constexpr explicit operator unsigned long long () const noexcept
  {
    return l;
  }
  constexpr explicit operator gcob_int128 () const noexcept;
  constexpr explicit operator uint128_s () const noexcept
  {
    uint128_s r = {};
    r.l = l;
    r.h = h;
    return r; 
  }
  constexpr uint128 &operator+= (const uint128 &x) noexcept
  {
    unsigned long long ol = l;
    l += x.l;
    h += x.h + (l < ol);
    return *this;
  }
  constexpr uint128 &operator-= (const uint128 &x) noexcept
  {
    unsigned long long borrow = l < x.l;
    l -= x.l;
    h -= x.h + borrow;
    return *this;
  }
  constexpr uint128 &operator*= (const uint128 &x) noexcept
  {
    unsigned long long a[12] = {
      (unsigned) l, l >> 32,
      (unsigned) h, h >> 32,
      (unsigned) x.l, x.l >> 32,
      (unsigned) x.h, x.h >> 32,
      0, 0,
      0, 0 };
    for (int i = 0; i < 4; ++i)
      {
        unsigned long long c = 0;
        for (int j = i; j < 4; ++j)
          {
	    c += a[i] * a[4 + j - i] + a[8 + j];
	    a[8 + j] = (unsigned) c;
	    c >>= 32;
	  }
      }
    l = a[8] + (a[9] << 32);
    h = a[10] + (a[11] << 32);
    return *this;
  }
  [[gnu::noinline]] constexpr uint128 &operator/= (const uint128 &x) noexcept
  {
    if (!h)
      {
	if (!x.h)
	  l = l / x.l;
	else
	  l = 0;
      }
    else
      {
	unsigned long long a[13] = {
	  (unsigned) l, l >> 32,
	  (unsigned) h, h >> 32,
	  0,
	  (unsigned) x.l, x.l >> 32,
	  (unsigned) x.h, x.h >> 32,
	  0, 0,
	  0, 0 };
	unsigned long long c = 0, w = 0;
	if (!x.h && x.l < 0x100000000ULL)
	  for (int i = 3; ; --i)
	    {
	      w = a[i] + c * 0x100000000ULL;
	      a[9 + i] = w / x.l;
	      if (i == 0)
		break;
	      c = w % x.l;
	    }
	else
	  {
	    // See Donald E. Knuth's "Seminumerical Algorithms".
	    int n = 0, d = 0;
	    unsigned long long q = 0, s = 0;
	    for (d = 3; a[5 + d] == 0; --d)
	      ;
	    s = 0x100000000ULL / (a[5 + d] + 1);
	    if (s > 1)
	      {
		for (int i = 0; i <= 3; ++i)
		  {
		    w = a[i] * s + c;
		    a[i] = (unsigned) w;
		    c = w >> 32;
		  }
		a[4] = c;
		c = 0;
		for (int i = 0; i <= 3; ++i)
		  {
		    w = a[5 + i] * s + c;
		    a[5 + i] = (unsigned) w;
		    c = w >> 32;
		    if (a[5 + i])
		      d = i;
		  }
	      }
	    n = 4;
	    for (int i = n - d - 1; i >= 0; --i)
	      {
		n = i + d + 1;
		w = a[n] * 0x100000000ULL + a[n - 1];
		if (a[n] != a[5 + d])
		  q = w / a[5 + d];
		else
		  q = 0xffffffffULL;
		unsigned long long t = w - q * a[5 + d];
		if (t < 0x100000000ULL
		    && a[4 + d] * q > t * 0x100000000ULL + a[n - 2])
		  --q;
		c = 0;
		for (int j = 0; j <= d; ++j)
		  {
		    w = q * a[5 + j] + c;
		    c = w >> 32;
		    w = a[i + j] - (unsigned) w;
		    a[i + j] = (unsigned) w;
		    c += (w >> 32) != 0;
		  }
		if ((long long) a[n] < (long long) c)
		  {
		    --q;
		    c = 0;
		    for (int j = 0; j <= d; ++j)
		      {
			w = a[i + j] + a[5 + j] + c;
			c = w >> 32;
			a[i + j] = (unsigned) w;
		      }
		    a[n] += c;
		  }
		a[9 + i] = q;
	      }
	  }
	l = a[9] + (a[10] << 32);
	h = a[11] + (a[12] << 32);
      }
    return *this;
  }
  constexpr uint128 &operator%= (const uint128 &x) noexcept
  {
    uint128 q = *this;
    q /= x;
    q *= x;
    *this -= q;
    return *this;
  }
  constexpr uint128 &operator++ () noexcept
  {
    l += 1;
    h += (l == 0);
    return *this;
  }
  constexpr uint128 &operator-- () noexcept
  {
    h -= (l == 0);
    l -= 1;
    return *this;
  }
  constexpr uint128 operator++ (int) noexcept
  {
    uint128 r = *this;
    ++*this;
    return r;
  }
  constexpr uint128 operator-- (int) noexcept
  {
    uint128 r = *this;
    --*this;
    return r;
  }
  constexpr uint128 operator- () const noexcept
  {
    uint128 r = 0;
    r -= *this;
    return r;
  }
  constexpr uint128 &operator|= (const uint128 &x) noexcept
  {
    l |= x.l;
    h |= x.h;
    return *this;
  }
  constexpr uint128 &operator&= (const uint128 &x) noexcept
  {
    l &= x.l;
    h &= x.h;
    return *this;
  }
  constexpr uint128 &operator^= (const uint128 &x) noexcept
  {
    l ^= x.l;
    h ^= x.h;
    return *this;
  }
  constexpr uint128 &operator<<= (int x) noexcept
  {
    if (x >= 64)
      {
        h = l << (x - 64);
        l = 0;
      }
    else if (x)
      {
        h = (h << x) | (l >> (64 - x));
        l <<= x;
      }
    return *this;
  }
  constexpr uint128 &operator>>= (int x) noexcept
  {
    if (x >= 64)
      {
        l = h >> (x - 64);
        h = 0;
      }
    else if (x)
      {
        l = (l >> x) | (h << (64 - x));
        h >>= x;
      }
    return *this;
  }
  constexpr bool operator== (const uint128 &x) const noexcept
  {
    return l == x.l && h == x.h;
  }
  constexpr bool operator!= (const uint128 &x) const noexcept
  {
    return !(*this == x);
  }
  constexpr bool operator< (const uint128 &x) const noexcept
  {
    return h < x.h || (h == x.h && l < x.l);
  }
  constexpr bool operator<= (const uint128 &x) const noexcept
  {
    return h < x.h || (h == x.h && l <= x.l);
  }
  constexpr bool operator> (const uint128 &x) const noexcept
  {
    return h > x.h || (h == x.h && l > x.l);
  }
  constexpr bool operator>= (const uint128 &x) const noexcept
  {
    return h > x.h || (h == x.h && l >= x.l);
  }
  constexpr explicit operator _Float32 () const noexcept
  {
    if (!h)
      return (_Float32) l;
    int c = __builtin_clzll (h);
    int s = 64 - c;
    uint128 v = *this;
    v >>= s;
    unsigned long long w = v.l;
    if (l << (64 - s))
      w |= 1;
    _Float32 f = w;
    _Float32 e = s == 64 ? 0x1p64f32 : s == 63 ? 0x1p63f32 : 1LL << s;
    return f * e;
  }
#if __FLT_MANT_DIG__ == __FLT32_MANT_DIG__ \
    && __FLT_MIN_EXP__ == __FLT32_MIN_EXP__
  constexpr explicit operator float () const noexcept
  {
    return (_Float32) *this;
  }
#endif
  constexpr explicit operator _Float64 () const noexcept
  {
    if (!h)
      return (_Float64) l;
    int c = __builtin_clzll (h);
    int s = 64 - c;
    uint128 v = *this;
    v >>= s;
    unsigned long long w = v.l;
    if (l << (64 - s))
      w |= 1;
    _Float64 f = w;
    _Float64 e = s == 64 ? 0x1p64f64 : s == 63 ? 0x1p63f64 : 1LL << s;
    return f * e;
  }
#if __DBL_MANT_DIG__ == __FLT64_MANT_DIG__ \
    && __DBL_MIN_EXP__ == __FLT64_MIN_EXP__
  constexpr explicit operator double () const noexcept
  {
    return (_Float64) *this;
  }
#endif
  constexpr explicit operator _Float128 () const noexcept
  {
    _Float128 d = h;
    d *= 0x1p64f128;
    return d + (_Float128) l;
  }
};
constexpr uint128
operator+ (const uint128 &x, const uint128 &y) noexcept
{
  uint128 r = x;
  r += y;
  return r;
}
constexpr uint128
operator- (const uint128 &x, const uint128 &y) noexcept
{
  uint128 r = x;
  r -= y;
  return r;
}
constexpr uint128
operator* (const uint128 &x, const uint128 &y) noexcept
{
  uint128 r = x;
  r *= y;
  return r;
}
constexpr uint128
operator/ (const uint128 &x, const uint128 &y) noexcept
{
  uint128 r = x;
  r /= y;
  return r;
}
constexpr uint128
operator% (const uint128 &x, const uint128 &y) noexcept
{
  uint128 r = x;
  r %= y;
  return r;
}
constexpr uint128
operator| (const uint128 &x, const uint128 &y) noexcept
{
  uint128 r = x;
  r |= y;
  return r;
}
constexpr uint128
operator& (const uint128 &x, const uint128 &y) noexcept
{
  uint128 r = x;
  r &= y;
  return r;
}
constexpr uint128
operator^ (const uint128 &x, const uint128 &y) noexcept
{
  uint128 r = x;
  r ^= y;
  return r;
}
constexpr uint128
operator~ (const uint128 &x) noexcept
{
  uint128 r = ~x.l;
  r.h = ~x.h;
  return r;
}
constexpr uint128
operator<< (const uint128 &x, int y) noexcept
{
  uint128 r = x;
  r <<= y;
  return r;
}
constexpr uint128
operator>> (const uint128 &x, int y) noexcept
{
  uint128 r = x;
  r >>= y;
  return r;
}
struct gcob_int128 {
#if __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
  unsigned long long l, h;
#else
  unsigned long long h, l;
#endif
  gcob_int128 () = default;
  constexpr gcob_int128 (int x) noexcept : l (x), h ( x < 0 ? -1 : 0) {}
  constexpr gcob_int128 (unsigned x) noexcept : l (x), h (0) {}
  constexpr gcob_int128 (long x) noexcept : l (x), h ( x < 0 ? -1 : 0) {}
  constexpr gcob_int128 (unsigned long x) noexcept : l (x), h (0) {}
  constexpr gcob_int128 (long long x) noexcept : l (x), h ( x < 0 ? -1 : 0) {}
  constexpr gcob_int128 (unsigned long long x) noexcept : l (x), h (0) {}
  constexpr gcob_int128 (const gcob_int128 &) = default;
  constexpr gcob_int128 (const uint128 &x) noexcept : l (x.l), h (x.h) {}
  constexpr gcob_int128 (_Float32 x) noexcept : l (0), h (0)
  {
    if (x < 0)
      {
	uint128 r = -x;
	r = -r;
	l = r.l;
	h = r.h;
      }
    else
      {
	uint128 r = x;
	l = r.l;
	h = r.h;
      }
  }
#if __FLT_MANT_DIG__ == __FLT32_MANT_DIG__ \
    && __FLT_MIN_EXP__ == __FLT32_MIN_EXP__
  constexpr gcob_int128 (float x) noexcept : l (0), h (0)
  {
    gcob_int128 r = (_Float32) x;
    l = r.l;
    h = r.h;
  }
#endif
  constexpr gcob_int128 (_Float64 x) noexcept : l (0), h (0)
  {
    if (x < 0)
      {
	uint128 r = -x;
	r = -r;
	l = r.l;
	h = r.h;
      }
    else
      {
	uint128 r = x;
	l = r.l;
	h = r.h;
      }
  }
#if __DBL_MANT_DIG__ == __FLT64_MANT_DIG__ \
    && __DBL_MIN_EXP__ == __FLT64_MIN_EXP__
  constexpr gcob_int128 (double x) noexcept : l (0), h (0)
  {
    gcob_int128 r = (_Float64) x;
    l = r.l;
    h = r.h;
  }
#endif
  constexpr gcob_int128 (_Float128 x) noexcept : l (0), h (0) 
  {
    if (x < 0)
      {
	uint128 r = -x;
	r = -r;
	l = r.l;
	h = r.h;
      }
    else
      {
	uint128 r = x;
	l = r.l;
	h = r.h;
      }
  }
  constexpr gcob_int128 &operator= (int x) noexcept
  {
    l = x;
    h = x < 0 ? -1 : 0;
    return *this;
  }
  constexpr gcob_int128 &operator= (unsigned x) noexcept
  {
    l = x;
    h = 0;
    return *this;
  }
  constexpr gcob_int128 &operator= (long x) noexcept
  {
    l = x;
    h = x < 0 ? -1 : 0;
    return *this;
  }
  constexpr gcob_int128 &operator= (unsigned long x) noexcept
  {
    l = x;
    h = 0;
    return *this;
  }
  constexpr gcob_int128 &operator= (long long x) noexcept
  {
    l = x;
    h = x < 0 ? -1 : 0;
    return *this;
  }
  constexpr gcob_int128 &operator= (unsigned long long x) noexcept
  {
    l = x;
    h = 0;
    return *this;
  }
  constexpr gcob_int128 &operator= (const gcob_int128 &x) = default;
  constexpr gcob_int128 &operator= (const uint128 &x) noexcept
  {
    l = x.l;
    h = x.h;
    return *this;
  }
  constexpr gcob_int128 &operator= (_Float32 x) noexcept
  {
    gcob_int128 t = x;
    l = t.l;
    h = t.h;
    return *this;
  }
#if __FLT_MANT_DIG__ == __FLT32_MANT_DIG__ \
    && __FLT_MIN_EXP__ == __FLT32_MIN_EXP__
  constexpr gcob_int128 &operator= (float x) noexcept
  {
    gcob_int128 t = x;
    l = t.l;
    h = t.h;
    return *this;
  }
#endif
  constexpr gcob_int128 &operator= (_Float64 x) noexcept
  {
    gcob_int128 t = x;
    l = t.l;
    h = t.h;
    return *this;
  }
#if __DBL_MANT_DIG__ == __FLT64_MANT_DIG__ \
    && __DBL_MIN_EXP__ == __FLT64_MIN_EXP__
  constexpr gcob_int128 &operator= (double x) noexcept
  {
    gcob_int128 t = x;
    l = t.l;
    h = t.h;
    return *this;
  }
#endif
  constexpr gcob_int128 &operator= (_Float128 x) noexcept
  {
    gcob_int128 t = x;
    l = t.l;
    h = t.h;
    return *this;
  }
  constexpr explicit operator bool () const noexcept { return l || h; }
  constexpr explicit operator char () const noexcept { return l; }
  constexpr explicit operator signed char () const noexcept { return l; }
  constexpr explicit operator unsigned char () const noexcept { return l; }
  constexpr explicit operator short () const noexcept { return l; }
  constexpr explicit operator unsigned short () const noexcept { return l; }
  constexpr explicit operator int () const noexcept { return l; }
  constexpr explicit operator unsigned int () const noexcept { return l; }
  constexpr explicit operator long () const noexcept { return l; }
  constexpr explicit operator unsigned long () const noexcept { return l; }
  constexpr explicit operator long long () const noexcept { return l; }
  constexpr explicit operator unsigned long long () const noexcept
  {
    return l;
  }
  constexpr explicit operator uint128 () const noexcept
  {
    uint128 r = *this;
    return r;
  }
  constexpr gcob_int128 &operator+= (const gcob_int128 &x) noexcept
  {
    *this = (uint128) *this + (uint128) x;
    return *this;
  }
  constexpr gcob_int128 &operator-= (const gcob_int128 &x) noexcept
  {
    *this = (uint128) *this - (uint128) x;
    return *this;
  }
  constexpr gcob_int128 &operator*= (const gcob_int128 &x) noexcept
  {
    *this = (uint128) *this * (uint128) x;
    return *this;
  }
  [[gnu::noinline]] constexpr gcob_int128 &operator/= (const gcob_int128 &x) noexcept
  {
    uint128 a = (uint128) *this;
    uint128 b = (uint128) x;
    bool q = false;
    if ((long long) h < 0)
      {
	q = true;
	a = -a;
      }
    if ((long long) x.h < 0)
      {
	q = !q;
	b = -b;
      }
    *this = a / b;
    if (q)
      *this = -*this;
    return *this;
  }
  constexpr gcob_int128 &operator%= (const gcob_int128 &x) noexcept
  {
    gcob_int128 q = *this;
    q /= x;
    q *= x;
    *this -= q;
    return *this;
  }
  constexpr gcob_int128 &operator++ () noexcept
  {
    l += 1;
    h += (l == 0);
    return *this;
  }
  constexpr gcob_int128 &operator-- () noexcept
  {
    h -= (l == 0);
    l -= 1;
    return *this;
  }
  constexpr gcob_int128 operator++ (int) noexcept
  {
    gcob_int128 r = *this;
    ++*this;
    return r;
  }
  constexpr gcob_int128 operator-- (int) noexcept
  {
    gcob_int128 r = *this;
    --*this;
    return r;
  }
  constexpr gcob_int128 operator- () const noexcept
  {
    gcob_int128 r = 0;
    r -= *this;
    return r;
  }
  constexpr gcob_int128 &operator|= (const gcob_int128 &x) noexcept
  {
    l |= x.l;
    h |= x.h;
    return *this;
  }
  constexpr gcob_int128 &operator&= (const gcob_int128 &x) noexcept
  {
    l &= x.l;
    h &= x.h;
    return *this;
  }
  constexpr gcob_int128 &operator^= (const gcob_int128 &x) noexcept
  {
    l ^= x.l;
    h ^= x.h;
    return *this;
  }
  constexpr gcob_int128 &operator<<= (int x) noexcept
  {
    uint128 r = *this;
    r <<= x;
    *this = r;
    return *this;
  }
  constexpr gcob_int128 &operator>>= (int x) noexcept
  {
    if (x >= 64)
      {
        l = ((long long) h) >> (x - 64);
        h = ((long long) l) >> 63;
      }
    else if (x)
      {
        l = (l >> x) | (h << (64 - x));
        h = ((long long) h) >> x;
      }
    return *this;
  }
  constexpr bool operator== (const gcob_int128 &x) const noexcept
  {
    return l == x.l && h == x.h;
  }
  constexpr bool operator!= (const gcob_int128 &x) const noexcept
  {
    return !(*this == x);
  }
  constexpr bool operator< (const gcob_int128 &x) const noexcept
  {
    return ((long long) h < (long long) x.h
	    || (h == x.h && l < x.l));
  }
  constexpr bool operator<= (const gcob_int128 &x) const noexcept
  {
    return ((long long) h < (long long) x.h
	    || (h == x.h && l <= x.l));
  }
  constexpr bool operator> (const gcob_int128 &x) const noexcept
  {
    return ((long long) h > (long long) x.h
	    || (h == x.h && l > x.l));
  }
  constexpr bool operator>= (const gcob_int128 &x) const noexcept
  {
    return ((long long) h > (long long) x.h
	    || (h == x.h && l >= x.l));
  }
  constexpr explicit operator _Float32 () const noexcept
  {
    if ((long long) h >= 0)
      return (_Float32) (uint128) *this;
    return -(_Float32) -(uint128) *this;
  }
#if __FLT_MANT_DIG__ == __FLT32_MANT_DIG__ \
    && __FLT_MIN_EXP__ == __FLT32_MIN_EXP__
  constexpr explicit operator float () const noexcept
  {
    return (_Float32) *this;
  }
#endif
  constexpr explicit operator _Float64 () const noexcept
  {
    if ((long long) h >= 0)
      return (_Float64) (uint128) *this;
    return -(_Float64) -(uint128) *this;
  }
#if __DBL_MANT_DIG__ == __FLT64_MANT_DIG__ \
    && __DBL_MIN_EXP__ == __FLT64_MIN_EXP__
  constexpr explicit operator double () const noexcept
  {
    return (_Float64) *this;
  }
#endif
  constexpr explicit operator _Float128 () const noexcept
  {
    _Float128 d = (long long) h;
    d *= 0x1p64f128;
    return d + (_Float128) l;
  }
};
constexpr
uint128::uint128 (const gcob_int128 &x) noexcept
: l (x.l), h (x.h)
{
}
constexpr uint128 &
uint128::operator= (const gcob_int128 &x) noexcept
{
  l = x.l;
  h = x.h;
  return *this;
}
constexpr
uint128::operator gcob_int128 () const noexcept
{
  uint128 r = l;
  r.h = h;
  return r;
}
constexpr gcob_int128
operator+ (const gcob_int128 &x, const gcob_int128 &y) noexcept
{
  gcob_int128 r = x;
  r += y;
  return r;
}
constexpr gcob_int128
operator- (const gcob_int128 &x, const gcob_int128 &y) noexcept
{
  gcob_int128 r = x;
  r -= y;
  return r;
}
constexpr gcob_int128
operator* (const gcob_int128 &x, const gcob_int128 &y) noexcept
{
  gcob_int128 r = x;
  r *= y;
  return r;
}
constexpr gcob_int128
operator/ (const gcob_int128 &x, const gcob_int128 &y) noexcept
{
  gcob_int128 r = x;
  r /= y;
  return r;
}
constexpr gcob_int128
operator% (const gcob_int128 &x, const gcob_int128 &y) noexcept
{
  gcob_int128 r = x;
  r %= y;
  return r;
}
constexpr gcob_int128
operator| (const gcob_int128 &x, const gcob_int128 &y) noexcept
{
  gcob_int128 r = x;
  r |= y;
  return r;
}
constexpr gcob_int128
operator& (const gcob_int128 &x, const gcob_int128 &y) noexcept
{
  gcob_int128 r = x;
  r &= y;
  return r;
}
constexpr gcob_int128
operator^ (const gcob_int128 &x, const gcob_int128 &y) noexcept
{
  gcob_int128 r = x;
  r ^= y;
  return r;
}
constexpr gcob_int128
operator~ (const gcob_int128 &x) noexcept
{
  gcob_int128 r = ~x.l;
  r.h = ~x.h;
  return r;
}
constexpr gcob_int128
operator<< (const gcob_int128 &x, int y) noexcept
{
  gcob_int128 r = x;
  r <<= y;
  return r;
}
constexpr gcob_int128
operator>> (const gcob_int128 &x, int y) noexcept
{
  gcob_int128 r = x;
  r >>= y;
  return r;
}

/* Compound assignment of a 128-bit value into a builtin arithmetic object,
   e.g. "double d; d /= i128;".  Integral targets compute in 128 bits;
   floating-point targets convert the 128-bit operand first.  */
#include <type_traits>
#define GCOB_INT128_COMPOUND(OP)					\
template <typename T, typename I,					\
	  typename = typename std::enable_if<(std::is_arithmetic<T>::value		\
		 || std::is_same<T, _Float128>::value)			\
	    && (std::is_same<I, gcob_int128>::value			\
		|| std::is_same<I, uint128>::value)>::type>		\
constexpr T &								\
operator OP##= (T &a, const I &b) noexcept				\
{									\
  if constexpr (!std::is_integral<T>::value)			\
    a = a OP static_cast<T> (b);					\
  else									\
    a = static_cast<T> (I (a) OP b);					\
  return a;								\
}
GCOB_INT128_COMPOUND(+)
GCOB_INT128_COMPOUND(-)
GCOB_INT128_COMPOUND(*)
GCOB_INT128_COMPOUND(/)
#undef GCOB_INT128_COMPOUND

constexpr uint128
gcob_bswap128 (const uint128 &x) noexcept
{
  uint128 r = 0;
  r.l = __builtin_bswap64 (x.h);
  r.h = __builtin_bswap64 (x.l);
  return r;
}
#define __builtin_bswap128(x) gcob_bswap128 (x)

#define __int128 gcob_int128

#pragma GCC diagnostic pop

#endif
