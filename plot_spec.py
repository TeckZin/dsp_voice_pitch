import sys
import numpy as np
import matplotlib.pyplot as plt

prefix = sys.argv[1]
fs = int(sys.argv[2]) if len(sys.argv) > 2 else 16000

S = np.loadtxt(f"{prefix}_spec.csv", delimiter=",")
t, D = S[:, 0], S[:, 1:]
nfft = 2 * (D.shape[1] - 1)
f = np.arange(D.shape[1]) * fs / nfft

plt.figure(figsize=(9, 4))
plt.pcolormesh(t, f, D.T, shading="auto", cmap="Greys", vmin=D.max() - 70, vmax=D.max())
plt.ylim(0, 2000)
plt.xlabel("Time (s)")
plt.ylabel("Frequency (Hz)")
plt.title("Spectrogram")
plt.colorbar(label="dB")
plt.tight_layout()
plt.savefig(f"{prefix}_spec.png", dpi=200)
plt.show()
