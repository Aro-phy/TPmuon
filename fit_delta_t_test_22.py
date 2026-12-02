#!/usr/bin/env python3
"""
Fit of the muon lifetime from delta_t.txt (written by Analysis).

Model : N(t) = A * exp(-t/tau) + C
        (exponential = muon decays, constant = accidental muons)

Usage :
    python3 fit_delta_t.py                  # reads delta_t.txt
    python3 fit_delta_t.py mon_fichier.txt
"""
import sys
import numpy as np
import matplotlib.pyplot as plt
from scipy.optimize import curve_fit

fichier = sys.argv[1] if len(sys.argv) > 1 else "delta_t_2.txt"
dt = np.loadtxt(fichier)                     # lines starting with '#' are skipped
print(f"{len(dt)} delta_t read from {fichier}")

# 1. histogram
largeur = 0.5                                # bin width (µs)
counts, edges = np.histogram(dt, bins=np.arange(0, 30.5, largeur))
t = 0.5 * (edges[1:] + edges[:-1])           # bin centres
err = np.sqrt(counts)                        # Poisson errors

# 2. model
R=1.268


def model(t, A, tau, C, tpp):
    return A * (np.exp(-t / tau) / R + np.exp(-t / tpp)) + C

# 3. fit range: drop the first bin (double minima of the same pulse),
#    the end of the acquisition window and the empty bins
m = (t > 0) & (t < 30) & (counts > 0)

# 4. chi2 fit
p, cov = curve_fit(model, t[m], counts[m], p0=[counts[1], 2.2, counts[-5], 2.2],
                   sigma=err[m], absolute_sigma=True)
A, tau, C , tpp = p
etau = np.sqrt(cov[1, 1])
etpp = np.sqrt(cov[3, 3])
chi2 = np.sum(((counts[m] - model(t[m], *p)) / err[m]) ** 2)
ndf = m.sum() - 3
print(f"tau- = {tau:.3f} ± {etau:.3f} µs, tau+ = {tpp:.3f} ± {etpp:.3f} µs")
print(f"A = {A:.0f}, C = {C:.1f}, chi2/ndf = {chi2:.1f}/{ndf}")

# 5. plot (log scale: the decay is a straight line of slope -1/tau)
plt.errorbar(t, counts, yerr=err, fmt="o", ms=3, label="Data")
plt.plot(t[m], model(t[m], *p), "r-",
         label=rf"Fit: $\tau$- = {tau:.3f} ± {etau:.3f} µs , $\tau$+ = {tpp:.3f} ± {etpp:.3f} µs")
plt.axhline(C, ls="--", color="gray", lw=1, label=rf"Flat background C= {C:.1f}")
plt.yscale("log")
plt.xlabel(r"$\Delta t$ (µs)")
plt.ylabel(f"Events / {largeur} µs")
plt.title(rf"Muon lifetime — $\chi^2$/ndf = {chi2:.1f}/{ndf}")
plt.legend()
plt.tight_layout()
plt.savefig("fit_delta_t_2.png", dpi=140)
plt.show()
