#ifndef THERMAL_SOA_H
#define THERMAL_SOA_H

#ifdef __cplusplus
extern "C" {
#endif

/* First-order RC thermal network observer + proportional SOA thermal derater. */
typedef struct {
    double t_junction_c;
    double t_ambient_c;
    double r_theta_ja;     /* K/W */
    double c_theta;        /* J/K */
    double t_derate_start; /* C */
    double t_max_c;        /* C */
} ThermalSoaObserver;

void thermal_soa_init(ThermalSoaObserver *obs,
                      double t_ambient_c,
                      double r_theta_ja,
                      double c_theta,
                      double t_derate_start,
                      double t_max_c);

/* Compute proportional SOA-derated power command (W) for requested power. */
double thermal_soa_derate_power(const ThermalSoaObserver *obs, double requested_power_w);

/* Advance junction temperature using exact ZOH first-order RC step over dt seconds. */
double thermal_soa_step(ThermalSoaObserver *obs, double applied_power_w, double dt_sec);

#ifdef __cplusplus
}
#endif

#endif
