---
title: 'thermal-soa-derate-c99: First-Order RC Junction-Temperature Observer and Proportional SOA Derating in Portable C99'
tags:
  - C99
  - thermal management
  - RC thermal model
  - safe operating area
  - embedded control
authors:
  - name: Mo Fan
    orcid: 0009-0008-3164-4761
    affiliation: 1
affiliations:
  - name: Independent Researcher, China
    index: 1
date: 29 December 2026
bibliography: paper.bib
---

# Summary

Power electronics, motor drives, and compact edge accelerators operate under strict silicon junction-temperature limits ($T_j \le T_{\max}$). When direct die thermistors are slow or unavailable on every hot spot, embedded firmware relies on RC thermal network observers coupled with Safe Operating Area (SOA) power derating [@provost2015; @blackburn2004]. `thermal-soa-derate-c99` provides a zero-allocation, portable C99 first-order RC junction-temperature observer and proportional SOA derater.

# Statement of Need

Bang-bang thermal shutdown introduces abrupt torque or compute dropouts, whereas unprotected overload drives $T_j$ into thermal runaway. Discretizing the single-pole thermal differential equation with exact zero-order-hold exponential decay and applying linear proportional derating above a soft knee ($T_{\text{start}}$) prevents overshoot across arbitrary time steps while compiling cleanly under `-std=c99 -Wall -Wextra -Werror`.

# Architecture and Verification

The library exposes `thermal_soa_init`, `thermal_soa_derate_power`, and `thermal_soa_step` with dependencies restricted to `<math.h>`. In a 50,000-step sustained 36 W overload benchmark ($T_{\text{amb}} = 25\,^\circ\text{C}$, $R_{\theta JA} = 2.5\text{ K/W}$, $C_{\theta} = 1.034\text{ J/K}$, $\Delta t = 10\text{ ms}$), the proportional SOA controller records 0 excursions above $85\,^\circ\text{C}$, whereas the unprotected baseline violates $85\,^\circ\text{C}$ on 49,717 steps.

# References
