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
bass,gtr,drm=np.zeros(N),np.zeros(N),np.zeros(N)
def add(t,y,at,v=1.0):
    i=int(at*SR);n=min(len(y),N-i);t[i:i+n]+=v*y[:n]
rng=np.random.default_rng(1)
t=np.arange(int(.3*SR))/SR
kick=np.sin(2*np.pi*np.cumsum(48+90*np.exp(-t*35))/SR)*np.exp(-t*13)
noise=rng.uniform(-1,1,len(t))
snare=sosfilt(butter(2,[900,7000],'bandpass',fs=SR,output='sos'),noise)*np.where(t<.17,np.exp(-t*7),0)*1.3+np.sin(2*np.pi*185*t)*np.exp(-t*25)*.6
hat=sosfilt(butter(3,6500,'highpass',fs=SR,output='sos'),noise)*np.exp(-t*60)
# Fm Db Ab Eb
prog=[(41,F,[53,56,60,65]),(37,F,[53,56,61,65]),(44,G,[56,60,63,68]),(39,F,[55,58,63,67])]
for b in range(bars):
    root,smp,ch=prog[b%4]
    for e in range(8):
        at=(b*8+e)*st
        add(bass,play(smp,root+(12 if e==7 and b%2 else 0),st*.92),at,1.0 if e%2==0 else .78)
        if b>=4:
            add(drm,hat,at,.22 if e%2==0 else .13)
            if e in(0,4) or(e==5 and b%2):add(drm,kick,at,.9)
            if e in(2,6):add(drm,snare,at,.55)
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
bass=np.tanh((bass+pick*1.2+clicks)*1.25)/1.25
low=sosfilt(butter(2,150,fs=SR,output='sos'),bass)
b=chorus(bass-low,.7,7,2.5,.9)+low[:,None]
gc=chorus(gtr,.45,12,3.5,.8)
ir=np.random.default_rng(2).standard_normal((int(1.8*SR),2))*np.exp(-np.arange(int(1.8*SR))/SR*3.2)[:,None]
ir=sosfilt(butter(2,[250,5000],'bandpass',fs=SR,output='sos'),ir,axis=0);ir/=np.sqrt((ir**2).sum(0))
send=gc+drm[:,None]*.12+sosfilt(butter(2,220,'highpass',fs=SR,output='sos'),b,axis=0)*.45
wet=np.stack([fftconvolve(send[:,c],ir[:,c])[:N] for c in(0,1)],1)
mix=b*.55+gc*.55+drm[:,None]*.6+wet*.3
mix=np.tanh(mix*1.1);mix*=0.9/np.abs(mix).max()
sf.write('build/prova.wav',mix,SR,subtype='PCM_16')
print(len(mix)/SR)
