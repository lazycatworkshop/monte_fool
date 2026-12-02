# Random Number Generators

```console
$ cat /proc/cpuinfo | grep "Model"
Model		: Raspberry Pi 4 Model B Rev 1.2
$ ./rng_info
Random Number Generator Information:
====================================

x /dev/hwrng     - Hardware TRNG not available
  Reason: Permission denied
  Note: /dev/hwrng typically requires root privileges
  Try: sudo rng_info [options]

v /dev/urandom   - Cryptographically Secure PRNG available
  Type: Cryptographically Secure Pseudo-Random Number Generator
  Source: Entropy pool + cryptographic algorithms
  Quality: High - cryptographically secure, non-blocking
  Speed: Fast and consistent

v /dev/random    - Blocking entropy pool available
  Type: Blocking cryptographically secure RNG
  Source: Entropy pool (blocks when entropy is low)
  Quality: High - but can cause performance issues
  Speed: Variable (may block)

v rand()         - Standard PRNG (always available)
  Type: Linear Congruential Generator (or similar)
  Source: Deterministic algorithm with seed
  Quality: Low - predictable, not cryptographically secure
  Speed: Very fast

Recommendation for Monte Carlo simulations:
- /dev/hwrng: Best for research requiring true randomness
- /dev/urandom: Excellent for most practical applications
- rand(): Adequate for basic simulations, fast but predictable
$ sudo ./rng_info
Random Number Generator Information:
====================================

v /dev/hwrng     - Hardware TRNG available
  Type: True Random Number Generator
  Source: Hardware entropy (thermal noise, quantum effects, etc.)
  Quality: Highest - true randomness from physical processes
  Speed: Variable (depends on hardware entropy generation)

v /dev/urandom   - Cryptographically Secure PRNG available
  Type: Cryptographically Secure Pseudo-Random Number Generator
  Source: Entropy pool + cryptographic algorithms
  Quality: High - cryptographically secure, non-blocking
  Speed: Fast and consistent

v /dev/random    - Blocking entropy pool available
  Type: Blocking cryptographically secure RNG
  Source: Entropy pool (blocks when entropy is low)
  Quality: High - but can cause performance issues
  Speed: Variable (may block)

v rand()         - Standard PRNG (always available)
  Type: Linear Congruential Generator (or similar)
  Source: Deterministic algorithm with seed
  Quality: Low - predictable, not cryptographically secure
  Speed: Very fast

Recommendation for Monte Carlo simulations:
- /dev/hwrng: Best for research requiring true randomness
- /dev/urandom: Excellent for most practical applications
- rand(): Adequate for basic simulations, fast but predictable
$ 
```

