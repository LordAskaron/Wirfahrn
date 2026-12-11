# Prova al computer del suono (non e' il firmware). Dalla radice: tools/demo.sh
import glob,subprocess,numpy as np,soundfile as sf
from scipy.signal import resample_poly,butter,sosfilt,fftconvolve
SR=22050;A='samples/'
total=0
def load(pat,note_hz,maxs):
    global total
    x,sr=sf.read(glob.glob(A+pat)[0]);m=resample_poly(x.mean(1),1,2)
    on=max(np.argmax(np.abs(m)>np.abs(m).max()*0.05)-40,0);m=m[on:on+int(maxs*SR)].copy()
    m*=0.95/np.abs(m).max();f=int(0.06*SR);m[-f:]*=np.linspace(1,0,f)
    raw=(m*32767).astype(np.int16)
    out=subprocess.run(['build/sea'],input=raw.tobytes(),capture_output=True,check=True).stdout
    d=np.frombuffer(out,np.int16)[:len(m)]/32768.
    err=10*np.log10(np.sum(m**2)/np.sum((m-d)**2));size=(len(m)+319)//320*228;total+=size
    print(pat,f"{len(m)/SR:.2f}s {size/1024:.1f}KB SNR {err:.0f}dB")
    return d,note_hz
F=load('bass_F2.wav',88.65,0.5);G=load('bass_G2.wav',100.0,1.0)
g3=load('guitar_G3.wav',196.0,0.95);a3=load('guitar_A3.wav',219.6,1.6)
print('totale',total/1024,'KB')
hz=lambda n:440*2**((n-69)/12)
def play(s,n,dur):
    d,f0=s;r=hz(n)/f0;idx=np.arange(0,len(d)-1,r);y=np.interp(idx,np.arange(len(d)),d)
    y=y[:int(dur*SR)].copy();k=min(len(y),int(0.012*SR));y[-k:]*=np.linspace(1,0,k);return y
bpm=132;st=60/bpm/2;bars=16;N=int(SR*(bars*8*st+2))
bass,gtr,drm=[np.zeros(N) for _ in range(3)]
def add(t,y,at,v=1.0):
    i=int(at*SR);n=min(len(y),N-i);t[i:i+n]+=v*y[:n]
# Kit Linn di Wirfahrn: stesse formule di firmware/src/dsp/amb.c (ramo main), a EN_SR
ESR=44100
def ksin(p): x=2*(p%1)-1; return 4*x*(1-np.abs(x))
def to_sr(y): return resample_poly(y,SR,ESR)
n=int(.3*ESR);i=np.arange(n);sec=i/ESR
noise=np.random.default_rng(1).uniform(-1,1,n)
kf=58+(130-58)*(1-.0018)**(i+1)
kick=to_sr(np.clip(ksin(np.cumsum(kf)/ESR)*.99950**i*1.5,-1,1))*.22
# rullante: pelle + rumore con gated reverb
tone_env=[.45,.89,.43,.18,.08,.06,.045,.09,.028,.012,.004,.001,0,0,0,0]
gate_env=[.05,.07,.11,.15,.17,.155,.13,.085,.042,.017,.007,.003,.0012,.0006,0,0]
tone=np.interp(sec*50,range(16),tone_env)*np.minimum(sec*500,1)
gate=np.interp(sec*50,range(16),gate_env)
ph=np.cumsum(np.where(sec<.025,290+(129-290)*sec*40,129))/ESR
lp=bp=0.;nz=np.zeros(n)
for k,w in enumerate(noise):
    lp+=.66*bp;hp=w-lp-1.1*bp;bp+=.66*hp;nz[k]=2.2*bp+.5*hp
snare=to_sr(1.4*(1.41*tone*ksin(ph)+gate*nz)*(sec<.3))*.105
def mkhat(acc):
    x=noise*.9962**i;d=np.diff(noise,prepend=0);y=np.zeros(n);v=0.
    for k in range(n): v+=.5*(d[k]-v);y[k]=v
    return to_sr(y*.9962**i*acc)*.052
hats=[mkhat(1),mkhat(.7)]
# Fm Db Ab Eb
prog=[(41,F,[53,56,60,65]),(37,F,[53,56,61,65]),(44,G,[56,60,63,68]),(39,F,[55,58,63,67])]
for b in range(bars):
    root,smp,ch=prog[b%4]
    for e in range(8):
        at=(b*8+e)*st
        nb=play(smp,root+(12 if e==7 and b%2 else 0),st*.92);fa=int(.012*SR);nb[:fa]*=np.sin(np.linspace(0,np.pi/2,fa))**2
        add(bass,nb,at,1.0 if e%2==0 else .78)
        if b>=4:
            add(drm,hats[(e%2)],at)
            if e in(0,4) or(e==5 and b%2):add(drm,kick,at)
            if e in(2,6):add(drm,snare,at)
        if b>=8:
            n=ch[[0,1,2,3,2,1,2,1][e]]
            s=g3 if n<57 else a3
            add(gtr,play(s,n,st*3),at,.4)
def chorus(x,rate,base,depth,mix):
    n=np.arange(len(x));out=[]
    for ph in(0,np.pi/2):
        d=(base+depth*np.sin(2*np.pi*rate*n/SR+ph))*SR/1000
        out.append((x+mix*np.interp(n-d,n,x))/(1+mix*.5))
    return np.stack(out,1)
pick=sosfilt(butter(2,[1400,4500],'bandpass',fs=SR,output='sos'),bass)
ck=sosfilt(butter(2,[1800,5000],'bandpass',fs=SR,output='sos'),np.random.default_rng(3).uniform(-1,1,int(.018*SR)))*np.exp(-np.arange(int(.018*SR))/SR*220)
clicks=np.zeros(N)
for k in range(bars*8): add(clicks,ck,k*st,.3 if k%2==0 else .22)
bass=np.tanh((bass+pick*.7+clicks*.35)*1.25)/1.25
low=sosfilt(butter(2,150,fs=SR,output='sos'),bass)
b=chorus(bass-low,.7,7,2.5,.9)+low[:,None]
gc=chorus(gtr,.45,12,3.5,.8)
ir=np.random.default_rng(2).standard_normal((int(1.8*SR),2))*np.exp(-np.arange(int(1.8*SR))/SR*3.2)[:,None]
ir=sosfilt(butter(2,[250,5000],'bandpass',fs=SR,output='sos'),ir,axis=0);ir/=np.sqrt((ir**2).sum(0))
send=gc+sosfilt(butter(2,220,'highpass',fs=SR,output='sos'),b,axis=0)*.45
wet=np.stack([fftconvolve(send[:,c],ir[:,c])[:N] for c in(0,1)],1)
mix=b*.55+gc*.55+drm[:,None]*2.2+wet*.3
mix=np.tanh(mix*1.1);mix*=0.9/np.abs(mix).max()
sf.write('build/prova.wav',mix,SR,subtype='PCM_16')
print(len(mix)/SR)
