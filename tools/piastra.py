# Confronto d'ascolto: riverbero della prova (convoluzione) contro la piastra dell'FM-1.
# Dalla radice, dopo tools/demo.sh: python3 tools/piastra.py
import subprocess
src=open('tools/demo.py').read().replace("'build/prova.wav'","'build/confronto_A.wav'")
exec(src)
subprocess.run(['gcc','-O2','tools/piastra.c','-o','build/piastra'],check=True)
def piastra(x,dec):
    out=subprocess.run(['build/piastra',str(dec)],input=x.astype(np.float32).tobytes(),capture_output=True,check=True).stdout
    return np.frombuffer(out,np.float32).reshape(-1,2).astype(float)
def t60(y):   # integrale di Schroeder, da -5 a -35 dB
    e=np.cumsum((y**2).sum(1)[::-1])[::-1];db=10*np.log10(e/e[0]+1e-12)
    return 2*(np.argmax(db<-35)-np.argmax(db<-5))/SR
imp=np.zeros(6*SR);imp[0]=1
meta=t60(ir);dec=min(np.arange(.5,.951,.01),key=lambda d:abs(t60(piastra(imp,d))-meta))
# stessa banda della prova sulla mandata (due filtri leggeri, si fanno anche sull'FM-1)
mono=sosfilt(butter(2,[250,5000],'bandpass',fs=SR,output='sos'),send.mean(1))
p=piastra(mono,round(float(dec),2))
p*=np.sqrt((wet**2).mean()/(p**2).mean())          # stesso volume del riverbero della prova
def finale(w): return np.tanh((b*.55+gc*.55+drm[:,None]*2.2+w*.3)*1.1)
A_,B_=finale(wet),finale(p);g=0.9/max(np.abs(A_).max(),np.abs(B_).max())
sf.write('build/confronto_A.wav',A_*g,SR,subtype='PCM_16')
sf.write('build/confronto_B.wav',B_*g,SR,subtype='PCM_16')
print(f"coda: prova {meta:.2f}s, piastra {t60(piastra(imp,round(float(dec),2))):.2f}s (decadimento {dec:.2f})")
