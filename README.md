# thermal-soa-derate-c99

Zero-dependency portable C99 first-order RC junction-temperature observer and proportional Safe Operating Area (SOA) thermal derating controller.

## Features

- Exact zero-order-hold (ZOH) first-order RC junction-temperature estimator ($R_{\theta JA}$, $C_{\theta}$).
- Proportional SOA power derating between `t_derate_start` and `t_max_c` with zero heap allocations.
- Verified over 50,000 continuous 36 W overload steps: 0 excursions above 85 C vs. 49,717 over-temperature steps unprotected.

## Build & Verify

```sh
make test
```

## License

MIT License (see `LICENSE`).

More deterministic zero-allocation tools and benchmarks: https://physmatlab.com
