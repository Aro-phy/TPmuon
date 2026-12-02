import numpy as np
import matplotlib.pyplot as plt
from scipy.optimize import curve_fit

dt = np.loadtxt("delta_t.txt")

counts, bin_edges = np.histogram(dt, bins=np.arange(0, 30.5, 0.5))
t = 0.5 * (bin_edges[1:] + bin_edges[:-1])         
err = np.sqrt(counts)


def model(t, N, taum, C, taup, R=1.28):
    return N * (np.exp(-t / taum)/R +np.exp(-t/taup)) + C


m = (t > 0) & (t < 30) & (counts > 0)


p, cov = curve_fit(model, t[m], counts[m], p0=[counts[1], 2.2, counts[-5],2.2],   
                   sigma=err[m], absolute_sigma=True)
A, taum, C, taup = p
etaum = np.sqrt(cov[1, 1])
etaup = np.sqrt(cov[3, 3])
chi2 = np.sum(((counts[m] - model(t[m], *p)) / err[m])**2)
print(f"taum = {taum:.3f} ± {etaum:.3f} µs, taup = {taup:.3f} ± {etaup:.3f} µs,  chi2/ndf = {chi2:.1f}/{m.sum()-4}")   # <-- CORRIGÉ

# plot
plt.errorbar(t, counts, yerr=err, fmt='o', ms=3, label='Data')
plt.plot(t[m], model(t[m], *p), 'r-', label=rf'$\tau-$ = {taum:.3f} ± {etaum:.3f} µs, $\tau+$ = {taup:.3f} ± {etaup:.3f} µs')   
plt.yscale('log'); plt.xlabel(r'$\Delta t$ (µs)'); plt.ylabel('Events'); plt.legend()
plt.show()
