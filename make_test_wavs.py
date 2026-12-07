import numpy as np, wave
fs = 16000
t = np.arange(2 * fs) / fs
x = (2 * ((220 * t) % 1) - 1) * 0.8
with wave.open("data/saw220.wav", "wb") as w:
    w.setnchannels(1); w.setsampwidth(2); w.setframerate(fs)
    w.writeframes((x * 32767).astype(np.int16).tobytes())
