# Dieci timbri di basso dallo stesso campione, stessa linea. Il n. 1 e' quello approvato.
# Dalla radice, dopo tools/demo.sh: python3 tools/bassi.py
src=open('tools/demo.py').read()
exec(src.split('# Fm Db Ab Eb')[0])
exec('def chorus'+src.split('def chorus')[1].split('pick=')[0])
st16=60/bpm/4;bar=16*st16;N=int(SR*(4*bar+1.2))
LINEA="0 . 0 . 0 . 12 . 0 . 0 . 7 . 10 .".split()
def filt(x,f,tipo='lowpass',o=2): return sosfilt(butter(o,f,tipo,fs=SR,output='sos'),x,axis=0)
ir=np.random.default_rng(2).standard_normal((int(1.8*SR),2))*np.exp(-np.arange(int(1.8*SR))/SR*3.2)[:,None]
ir=filt(ir,[250,5000],'bandpass');ir/=np.sqrt((ir**2).sum(0))
ck=filt(np.random.default_rng(3).uniform(-1,1,int(.018*SR)),[1800,5000],'bandpass')*np.exp(-np.arange(int(.018*SR))/SR*220)
def note(durata=.92,smorza=0,ottava=0):
    bass=np.zeros(N);clic=np.zeros(N)
    for b in range(4):
        root,smp=[(41,F),(41,F),(37,F),(44,G)][b]
        for i,t in enumerate(LINEA):
            if t=='.':continue
            nb=play(smp,root+int(t),st16*2*durata)
            if ottava: o=play(smp,root+int(t)+12,st16*2*durata);n=min(len(o),len(nb));nb[:n]+=ottava*o[:n]
            if smorza: nb*=np.exp(-np.arange(len(nb))/SR*smorza)
            fa=int(.012*SR);nb[:fa]*=np.sin(np.linspace(0,np.pi/2,fa))**2
            v=1.0 if i%4==0 else .78
            add(bass,nb,(b*16+i)*st16,v);add(clic,ck,(b*16+i)*st16,.3 if i%4==0 else .22)
    return bass,clic
def basso(plettro=.7,clic=.35,spinta=1.25,scuro=0,cho=(.7,7,2.5,.9),flanger=False,riv=.45,**kw):
    x,c=note(**kw)
    x=np.tanh((x+filt(x,[1400,4500],'bandpass')*plettro+c*clic)*spinta)/spinta
    if scuro: x=filt(x,scuro,o=4)
    low=filt(x,150);alto=x-low
    if flanger:
        n=np.arange(N);d=(2.5+2.2*np.sin(2*np.pi*.25*n/SR))*SR/1000
        w=(alto+.9*np.interp(n-d,n,alto))/1.45;y=np.stack([w,w],1)+low[:,None]
    elif cho: y=chorus(alto,*cho)+low[:,None]
    else: y=np.stack([x,x],1)
    send=filt(y,220,'highpass')*riv
    wet=np.stack([fftconvolve(send[:,k],ir[:,k])[:N] for k in(0,1)],1)
    return y*.55+wet*.3
BASSI=[
 ('approvato',{}),
 ('asciutto, senza chorus ne riverbero',dict(cho=None,riv=0)),
 ('chorus profondo',dict(cho=(.9,9,4.5,1.0))),
 ('piu plettro, brillante',dict(plettro=2.0,clic=.7)),
 ('scuro e rotondo',dict(plettro=0,clic=0,scuro=700)),
 ('distorto',dict(spinta=7)),
 ('flanger',dict(flanger=True)),
 ('stoppato, corto',dict(smorza=14,durata=.6,riv=.25)),
 ('con ottava sopra',dict(ottava=.55)),
 ('lontano, molto riverbero',dict(riv=1.6,plettro=.3)),
]
drm=np.zeros(N)
for e in range(16,32):          # batteria solo nelle ultime due battute
    at=e*st16*2;add(drm,hats[e%2],at)
    if e%8 in(0,4):add(drm,kick,at)
    if e%8 in(2,6):add(drm,snare,at)
parti=[basso(**k) for _,k in BASSI]
rms=lambda y:np.sqrt((y[:int(4*bar*SR)]**2).mean())
parti=[np.tanh((y*rms(parti[0])/rms(y)+drm[:,None]*2.2)*1.1) for y in parti]
g=.9/max(np.abs(y).max() for y in parti)
sf.write('build/bassi.wav',np.concatenate([y*g for y in parti]),SR,subtype='PCM_16')
for i,(nome,_) in enumerate(BASSI): t=int(round(i*N/SR));print(f"{i+1:2d}  {t//60}:{t%60:02d}  {nome}")
