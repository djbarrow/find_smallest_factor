#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

/*
 * Prints the smallest factor (> 1) of n, for any n from 2 up to 2^64-1.
 *
 * The original trick computes gcd(2^n - 2, n). Since gcd(a, n) == gcd(a mod n, n),
 * num2 can be reduced to (2^n - 2) mod n using modular exponentiation, so it
 * never exceeds n and works for n well beyond 64.
 *
 * That gcd alone is not always the smallest factor (e.g. n=35 gives 1), so its
 * result is only used as a starting point; Pollard's rho plus a deterministic
 * Miller-Rabin test then finds the true smallest prime factor.
 */

typedef uint64_t uint_t;
typedef unsigned __int128 uint2_t;

static uint_t gcd(uint_t x, uint_t y)
{
   while (y) {
      uint_t t = x % y;
      x = y;
      y = t;
   }
   return x;
}

static uint_t mulmod(uint_t a, uint_t b, uint_t m)
{
   return (uint_t)((uint2_t)a * b % m);
}

static uint_t powmod(uint_t b, uint_t e, uint_t m)
{
   uint_t r = 1 % m;
   b %= m;
   while (e) {
      if (e & 1)
         r = mulmod(r, b, m);
      b = mulmod(b, b, m);
      e >>= 1;
   }
   return r;
}

/* Deterministic Miller-Rabin, correct for every 64-bit n. */
static int is_prime(uint_t n)
{
   static const uint_t bases[] = { 2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37 };
   if (n < 2)
      return 0;
   for (int i = 0; i < 12; i++) {
      if (n % bases[i] == 0)
         return n == bases[i];
   }
   uint_t d = n - 1;
   int s = 0;
   while ((d & 1) == 0) {
      d >>= 1;
      s++;
   }
   for (int i = 0; i < 12; i++) {
      uint_t x = powmod(bases[i], d, n);
      if (x == 1 || x == n - 1)
         continue;
      int composite = 1;
      for (int r = 1; r < s; r++) {
         x = mulmod(x, x, n);
         if (x == n - 1) {
            composite = 0;
            break;
         }
      }
      if (composite)
         return 0;
   }
   return 1;
}

/* Pollard's rho (Brent variant): returns a non-trivial factor of composite odd n. */
static uint_t pollard_rho(uint_t n)
{
   for (uint_t c = 1;; c++) {
      uint_t x = 2, y = 2, g = 1, q = 1, ys = 2;
      uint_t r = 1;
      const uint_t m = 128;
      do {
         x = y;
         for (uint_t i = 0; i < r; i++)
            y = (mulmod(y, y, n) + c) % n;
         uint_t k = 0;
         do {
            ys = y;
            for (uint_t i = 0; i < m && i < r - k; i++) {
               y = (mulmod(y, y, n) + c) % n;
               q = mulmod(q, x > y ? x - y : y - x, n);
            }
            g = gcd(q, n);
            k += m;
         } while (k < r && g == 1);
         r <<= 1;
      } while (g == 1);
      if (g == n) {
         do {
            ys = (mulmod(ys, ys, n) + c) % n;
            g = gcd(x > ys ? x - ys : ys - x, n);
         } while (g == 1);
      }
      if (g != n)
         return g;
   }
}

/* Smallest prime factor of n (n >= 2). */
static uint_t smallest_prime_factor(uint_t n)
{
   /* Trial division by small primes catches most numbers quickly. */
   static const uint_t small[] = { 2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47 };
   for (int i = 0; i < 15; i++) {
      if (n % small[i] == 0)
         return small[i];
   }
   if (is_prime(n))
      return n;
   uint_t d = pollard_rho(n);
   uint_t a = smallest_prime_factor(d);
   uint_t b = smallest_prime_factor(n / d);
   return a < b ? a : b;
}

int main(int argc, char *argv[])
{
   if (argc != 2) {
      fprintf(stderr, "usage: %s n   (2 <= n < 2^64)\n", argv[0]);
      return 1;
   }
   char *end;
   uint_t compositei = strtoull(argv[1], &end, 10);
   if (*end || compositei < 2) {
      fprintf(stderr, "n must be an integer >= 2\n");
      return 1;
   }

   /* num2 = (2^n - 2) mod n, always < n, instead of the full 2^n - 2. */
   uint_t num2 = (powmod(2, compositei, compositei) + compositei - 2 % compositei) % compositei;
   uint_t g = gcd(num2, compositei);

   uint_t answer;
   if (g > 1 && g < compositei) {
      /* The gcd found a factor; the smallest factor of n is the smaller of
         the smallest factors of g and n/g. */
      uint_t a = smallest_prime_factor(g);
      uint_t b = smallest_prime_factor(compositei / g);
      answer = a < b ? a : b;
   } else
      answer = smallest_prime_factor(compositei);

   printf("%llu\n", (unsigned long long)answer);
   return 0;
}
