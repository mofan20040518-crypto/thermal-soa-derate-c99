#include "thermal_soa.h"
#include <stdio.h>
#include <time.h>

static int run_unit_tests(void) {
    ThermalSoaObserver obs;
    thermal_soa_init(&obs, 25.0, 2.5, 1.034, 70.0, 85.0);

    if (thermal_soa_derate_power(&obs, 36.0) != 36.0) {
        fprintf(stderr, "FAIL expected full 36W below derate threshold\n");
        return 1;
    }
    obs.t_junction_c = 77.5;
    double half = thermal_soa_derate_power(&obs, 36.0);
    if (half < 17.99 || half > 18.01) {
        fprintf(stderr, "FAIL expected 18.0W at midpoint, got %.4f\n", half);
        return 1;
    }
    obs.t_junction_c = 85.0;
    if (thermal_soa_derate_power(&obs, 36.0) != 0.0) {
        fprintf(stderr, "FAIL expected 0W at t_max\n");
        return 1;
    }
    printf("UNIT_TEST_PASS midpoint_derated_w=%.2f\n", half);
    return 0;
}

static int run_50k_overload_test(void) {
    const size_t steps = 50000;
    const double overload_w = 36.0;
    const double dt = 0.01;
    const double t_limit = 85.0;

    ThermalSoaObserver prot;
    ThermalSoaObserver raw;
    thermal_soa_init(&prot, 25.0, 2.5, 1.034, 70.0, t_limit);
    thermal_soa_init(&raw, 25.0, 2.5, 1.034, 70.0, t_limit);

    size_t prot_overtemp = 0;
    size_t raw_overtemp = 0;
    double prot_peak_c = 0.0;
    double raw_peak_c = 0.0;

    clock_t t0 = clock();
    for (size_t k = 0; k < steps; ++k) {
        double p_safe = thermal_soa_derate_power(&prot, overload_w);
        double tj_prot = thermal_soa_step(&prot, p_safe, dt);
        if (tj_prot > prot_peak_c) {
            prot_peak_c = tj_prot;
        }
        if (tj_prot > t_limit) {
            prot_overtemp += 1;
        }

        double tj_raw = thermal_soa_step(&raw, overload_w, dt);
        if (tj_raw > raw_peak_c) {
            raw_peak_c = tj_raw;
        }
        if (tj_raw > t_limit) {
            raw_overtemp += 1;
        }
    }
    double sec = (double)(clock() - t0) / (double)CLOCKS_PER_SEC;
    if (sec < 1e-6) {
        sec = 1e-6;
    }

    printf("BENCH_50K_PASS steps=%zu prot_overtemp=%zu raw_overtemp=%zu prot_peak_c=%.2f raw_peak_c=%.2f elapsed_s=%.4f\n",
           steps, prot_overtemp, raw_overtemp, prot_peak_c, raw_peak_c, sec);

    if (prot_overtemp != 0 || raw_overtemp != 49717) {
        fprintf(stderr, "FAIL expected prot=0 raw=49717, got prot=%zu raw=%zu\n",
                prot_overtemp, raw_overtemp);
        return 1;
    }
    return 0;
}

int main(void) {
    if (run_unit_tests() != 0) {
        return 1;
    }
    if (run_50k_overload_test() != 0) {
        return 1;
    }
    return 0;
}
