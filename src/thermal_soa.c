#include "thermal_soa.h"
#include <math.h>

void thermal_soa_init(ThermalSoaObserver *obs,
                      double t_ambient_c,
                      double r_theta_ja,
                      double c_theta,
                      double t_derate_start,
                      double t_max_c) {
    if (!obs) {
        return;
    }
    obs->t_junction_c = t_ambient_c;
    obs->t_ambient_c = t_ambient_c;
    obs->r_theta_ja = (r_theta_ja > 0.0) ? r_theta_ja : 1.0;
    obs->c_theta = (c_theta > 0.0) ? c_theta : 1.0;
    obs->t_derate_start = t_derate_start;
    obs->t_max_c = (t_max_c > t_derate_start) ? t_max_c : (t_derate_start + 1.0);
}

double thermal_soa_derate_power(const ThermalSoaObserver *obs, double requested_power_w) {
    if (!obs || requested_power_w <= 0.0) {
        return 0.0;
    }
    if (obs->t_junction_c <= obs->t_derate_start) {
        return requested_power_w;
    }
    if (obs->t_junction_c >= obs->t_max_c) {
        return 0.0;
    }
    double scale = (obs->t_max_c - obs->t_junction_c) / (obs->t_max_c - obs->t_derate_start);
    return requested_power_w * scale;
}

double thermal_soa_step(ThermalSoaObserver *obs, double applied_power_w, double dt_sec) {
    if (!obs) {
        return 0.0;
    }
    if (dt_sec <= 0.0) {
        return obs->t_junction_c;
    }
    double p = (applied_power_w > 0.0) ? applied_power_w : 0.0;
    double tau = obs->r_theta_ja * obs->c_theta;
    double t_steady = obs->t_ambient_c + p * obs->r_theta_ja;
    double decay = exp(-dt_sec / tau);
    obs->t_junction_c = t_steady + (obs->t_junction_c - t_steady) * decay;
    return obs->t_junction_c;
}
