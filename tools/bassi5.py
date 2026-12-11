# Cinque bassi elettrici post-punk: corda simulata (Karplus-Strong), linee originali.
# Primo pezzo = basso approvato. Dalla radice, dopo tools/demo.sh: python3 tools/bassi5.py
exec(open('tools/bassi.py').read().split('BASSI=')[0])
from scipy.signal import lfilter
def corda(f,dur,chiaro,sustain,plettro,pickup,seme):
    P=SR/f;L=int(P-.5-.1);fr=P-.5-L           # ritardo intero + passa-tutto per l'accordatura
    c=(1-fr)/(1+fr);n=int(dur*SR);g=10**(-3/(f*sustain))
    e=np.random.default_rng(seme).uniform(-1,1,int(P))
    e=lfilter([chiaro],[1,chiaro-1],e);e-=np.roll(e,max(1,int(plettro*P)));e-=e.mean()
    a=np.zeros(L+3);a[0]=1;a[1]=c
    a[L:L+3]-=g*.5*np.array([c,1+c,1])
    x=np.zeros(n);x[:len(e)]=e
    y=lfilter([1,c],a,x)
    y-=.8*np.concatenate([np.zeros(max(1,int(pickup*P))),y])[:n]
    k=int(.012*SR);y[-k:]*=np.linspace(1,0,k)
    return y/np.abs(y).max()
def suona(linea,note_batt,st,durata,p):
    x=np.zeros(N)
    for b in range(4):
        passi=linea[b%len(linea)].split();assert len(passi)==16
        for i,t in enumerate(passi):
            if t=='.':continue
            y=corda(hz(note_batt[b]+int(t)),st16*durata,seme=i%4,**p)
            add(x,y,(b*16+i)*st16,1.0 if i%4==0 else .8)
    return x
def fx(x,spinta,banda,cho=None,flanger=False,riv=.4):
    x=np.tanh(x*spinta)/np.tanh(spinta);x=filt(x,banda,'bandpass')
    low=filt(x,150);alto=x-low
    if flanger:
        n=np.arange(N);d=(2.5+2.2*np.sin(2*np.pi*.2*n/SR))*SR/1000
        w=(alto+.85*np.interp(n-d,n,alto))/1.4;y=np.stack([w,w],1)+low[:,None]
    elif cho: y=chorus(alto,*cho)+low[:,None]
    else: y=np.stack([x,x],1)
    send=filt(y,220,'highpass')*riv
    return y*.55+.3*np.stack([fftconvolve(send[:,k],ir[:,k])[:N] for k in(0,1)],1)
R=[41,41,37,44]
CINQUE=[
 ('Molchat Doma: secco, ossessivo, tanto chorus',
  suona(["0 . 0 . 0 . 0 . 0 . 0 . 0 . 0 .","0 . 0 . 0 . 0 . 0 . 0 . 12 . 10 ."],R,0,1.7,
        dict(chiaro=.55,sustain=.7,plettro=.12,pickup=.18)),dict(spinta=1.8,banda=[55,2600],cho=(.8,8,3.5,1.0),riv=.5)),
 ('Joy Division: alto, melodico, brillante',
  suona(["0 . 7 . 12 . 7 . 15 . 12 . 7 . 10 .","12 . 7 . 3 . 7 . 10 . 7 . 5 . 3 ."],[53,53,49,56],0,2.6,
        dict(chiaro=.9,sustain=2.2,plettro=.08,pickup=.1)),dict(spinta=1.6,banda=[90,5000],cho=(.5,10,3,.8),riv=.55)),
 ('Primi Cure: pulito, rotondo, essenziale',
  suona(["0 . . . 0 . 7 . . . 5 . 3 . . ."],R,0,3.5,
        dict(chiaro=.3,sustain=2.5,plettro=.28,pickup=.3)),dict(spinta=1.1,banda=[45,1800],riv=.2)),
 ('Siouxsie: plettro duro, nervoso, flanger',
  suona(["0 0 . 0 12 . 0 . 1 . 0 . 7 . 6 ."],R,0,1.8,
        dict(chiaro=1.0,sustain=1.0,plettro=.07,pickup=.09)),dict(spinta=5,banda=[80,4200],flanger=True,riv=.35)),
 ('Bauhaus: profondo, lento, molto spazio',
  suona(["0 . . . . . 0 . . . 12 . 10 . . .","0 . . . . . 6 . 7 . . . . . . ."],R,0,4.5,
        dict(chiaro=.18,sustain=3,plettro=.35,pickup=.35)),dict(spinta=2,banda=[40,1100],riv=1.1)),
]
parti=[basso()]+[fx(x,**k) for _,x,k in CINQUE]
rms=lambda y:np.sqrt((y[:int(4*bar*SR)]**2).mean())
drm=np.zeros(N)
for e in range(16,32):
    at=e*st16*2;add(drm,hats[e%2],at)
    if e%8 in(0,4):add(drm,kick,at)
    if e%8 in(2,6):add(drm,snare,at)
parti=[np.tanh((y*rms(parti[0])/rms(y)+drm[:,None]*2.2)*1.1) for y in parti]
g=.9/max(np.abs(y).max() for y in parti)
sf.write('build/bassi5.wav',np.concatenate([y*g for y in parti]),SR,subtype='PCM_16')
for i,nome in enumerate(['approvato']+[c[0] for c in CINQUE]): t=int(round(i*N/SR));print(i,f"{t//60}:{t%60:02d}",nome,np.isfinite(parti[i]).all())
