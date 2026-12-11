# Confronta il motore del firmware (C) con la prova in Python. Dalla radice, dopo tools/demo.sh:
#   python3 tests/motore.py
import io,contextlib,subprocess,numpy as np,soundfile as sf
from scipy.signal import resample_poly
with contextlib.redirect_stdout(io.StringIO()):
    exec(open('tools/piastra.py').read().replace('confronto_','test_'))
    sorgente=open('tools/linee.py').read().replace("for nome,*righe in LINEE:","for nome,*righe in LINEE[:1]:")
    sorgente=sorgente.replace("uscita=f'build/linea_{nome}.wav';exec(fx)",
        "uscita='build/test_rif.wav';exec(fx.split('wet=np.stack')[0])")
    exec(sorgente)
    mono=sosfilt(butter(2,[250,5000],'bandpass',fs=SR,output='sos'),send.mean(1))
import re
h=open('firmware/src/dsp/suoni.h').read()
val=lambda n:float(re.search(rf'#define {n} ([\d.]+)f',h)[1])
rif=np.tanh((b*.55+drm[:,None]*2.2+piastra(mono,val('S_DECAY'))*val('S_WET'))*1.1)*val('S_NORM')
subprocess.run(['gcc','-O2','-Wall','tests/motore_host.c','-o','build/motore','-lm'],check=True)
for i in range(16):
    raw=subprocess.run(['build/motore',str(i)],capture_output=True,check=True).stdout
    x=np.frombuffer(raw,np.int16).reshape(-1,2)/32767*32767*256/8300000
    sf.write(f'build/fw_linea_{i+1}.wav',x,44100,subtype='PCM_16')
    print(f'linea {i+1}: picco {np.abs(x).max():.2f}')
    if i==0:
        y=resample_poly(x,1,2,axis=0)
        n=min(len(y),len(rif))-SR
        e=lambda v:np.sqrt((v**2).mean())
        lag=max(range(-12,13),key=lambda l:np.dot(y[200:20000,0],np.roll(rif[:,0],l)[200:20000]))
        r=np.roll(rif,lag,axis=0)
        print(f'livello C {e(y[:n]):.4f}, prova {e(r[:n]):.4f}; differenza {20*np.log10(e(y[:n]-r[:n])/e(r[:n])):.1f} dB (ritardo {lag})')
