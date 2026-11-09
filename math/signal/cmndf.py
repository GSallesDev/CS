"""CMNDF with FFT
And there goes all my work for a clanker to consume.
"""


import numpy as np


def detect_pitch(f, W: int, t: int, sample_rate: int, bounds: tuple[int, int], thresh: float=0.1):
    lo, hi = bounds

    frame = f[t : t + W].astype(float)
    frame -= frame.mean()

    nfft = 1
    while nfft < 2 * W: nfft <<= 1

    X = np.fft.rfft(frame, n=nfft)
    S = X * np.conj(X)
    acf = np.fft.irfft(S, n=nfft).real[:W]

    df = 2 * (acf[0] - acf)
    cm = np.cumsum(df)

    cmndf = np.ones_like(df)
    cmndf[1:] = df[1:] * np.arange(1, len(df)) / cm[1:]

    region = cmndf[lo:hi]
    sample: int|None = None

    for index, val in enumerate(region):
        if val < thresh:
            sample = lo + index
            break

    if sample is None:
        sample = lo + np.argmin(region).astype(int)

    return sample_rate / sample
