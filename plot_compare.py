import sys
import numpy as np
import matplotlib.pyplot as plt


def load(prefix, fs):
    S = np.loadtxt(f"{prefix}_spec.csv", delimiter=",")
    t, D = S[:, 0], S[:, 1:]
    nfft = 2 * (D.shape[1] - 1)
    f = np.arange(D.shape[1]) * fs / nfft
    return t, f, D


if len(sys.argv) < 6:
    print("Usage: python plot_compare.py prefixA titleA prefixB titleB output.png [fmax] [tmin] [tmax]")
    sys.exit(1)

pa, ta, pb, tb, out = sys.argv[1:6]
fmax = float(sys.argv[6]) if len(sys.argv) > 6 else 2000
tmin = float(sys.argv[7]) if len(sys.argv) > 7 else None
tmax = float(sys.argv[8]) if len(sys.argv) > 8 else None
fs = 16000

fig, axes = plt.subplots(1, 2, figsize=(10, 3.4), sharey=True)
for ax, (prefix, title) in zip(axes, [(pa, ta), (pb, tb)]):
    t, f, D = load(prefix, fs)
    im = ax.pcolormesh(t, f, D.T, shading="auto", cmap="Greys",
                       vmin=D.max() - 70, vmax=D.max())
    ax.set_ylim(0, fmax)
    if tmin is not None or tmax is not None:
        ax.set_xlim(tmin if tmin is not None else t[0], tmax if tmax is not None else t[-1])
    ax.set_title(title, fontsize=11)
    ax.set_xlabel("Time (s)")
axes[0].set_ylabel("Frequency (Hz)")
fig.colorbar(im, ax=axes, label="dB", fraction=0.025, pad=0.02)
fig.savefig(out, dpi=200, bbox_inches="tight")
print("wrote", out)
