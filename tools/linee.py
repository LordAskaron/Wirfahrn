# Le otto linee di basso, col suono approvato di demo.py. Dalla radice, dopo tools/demo.sh: python3 tools/linee.py
# Un passo = un sedicesimo. Numero = semitoni sopra la nota tenuta, "-" prosegue la nota, "." pausa.
src=open('tools/demo.py').read()
suono,resto=src.split('# Fm Db Ab Eb')
fx='def chorus'+resto.split('def chorus')[1]
# il plettro segue le note della linea, non tutti gli ottavi
fx=fx.replace("for k in range(bars*8): add(clicks,ck,k*st,.3 if k%2==0 else .22)",
              "for at,v in colpi: add(clicks,ck,at,v)").replace("'build/prova.wav'","uscita")
exec(suono)
LINEE=[
 ('1_eighths',        "0 . 0 . 0 . 0 . 0 . 0 . 0 . 0 .",  "0 . 0 . 0 . 0 . 0 . 0 . 0 . 12 ."),
 ('2_octaves',        "0 . 12 . 0 . 12 . 0 . 12 . 0 . 12 ."),
 ('3_gallop',       "0 . 0 0 0 . 0 0 0 . 0 0 0 . 12 12"),
 ('4_syncopated',     "0 - . 0 - . 7 . . . 0 . 12 . 7 ."),
 ('5_space',        "0 - - - . . 0 . 7 - - - . . . .",  "0 - - - . . 12 . 7 - - - 0 - . ."),
 ('6_fifths',        "0 . 0 . 7 . 0 . 12 . 0 . 7 . 0 ."),
 ('7_seventh',       "0 . 0 . 12 . 10 . 0 . 0 . 7 . 10 ."),
 ('8_sixteenths',    "0 0 . 0 12 . 0 0 . 0 7 . 12 . 7 0"),
 ('9_drive',         "0 . 0 . 0 . 0 . 0 . 0 . 5 . 7 ."),
 ('10_pulse',        "0 - - . 0 - - . 0 - - . 0 - - ."),
 ('11_tresillo',     "0 - - 0 - - 0 . 0 - - 0 - - 0 ."),
 ('12_climb',        "0 . 0 . 5 . 5 . 7 . 7 . 10 . 10 ."),
 ('13_offbeat',      ". . 0 . . . 0 . . . 0 . . . 12 ."),
 ('14_descent',      "12 . . 12 10 . . . 7 . . 7 5 . . .", "12 . . 12 10 . . . 7 . . 7 0 . . ."),
 ('15_drone',        "0 - - - - - - - 0 - - - - - - -"),
 ('16_motor',        "0 0 12 0 0 12 0 0 12 0 0 12 0 12 0 12"),
]
bars=8;st16=60/bpm/4;st=2*st16;N=int(SR*(bars*16*st16+2))
for nome,*righe in LINEE:
    bass,gtr,drm=[np.zeros(N) for _ in range(3)];colpi=[]
    for b in range(bars):
        root,smp=[(41,F),(37,F),(44,G),(39,F)][b%4]
        p=righe[b%len(righe)].split();assert len(p)==16,nome
        for i,t in enumerate(p):
            if t in('.','-'):continue
            L=1
            while i+L<16 and p[i+L]=='-':L+=1
            if i+L<16 and p[i+L]=='.':   # nota sul battere o sul levare seguita da pausa: dura un ottavo
                L=max(L,2) if L==1 and i%2==0 and (i+2>=16 or p[i+1]=='.') else L
            at=(b*16+i)*st16;v=1.0 if i%4==0 else .78
            nb=play(smp,root+int(t),st16*L*.92);fa=int(.012*SR);nb[:fa]*=np.sin(np.linspace(0,np.pi/2,fa))**2
            add(bass,nb,at,v);colpi.append((at,.3 if i%4==0 else .22))
        for e in range(8):
            at=(b*8+e)*st;add(drm,hats[e%2],at)
            if e in(0,4) or(e==5 and b%2):add(drm,kick,at)
            if e in(2,6):add(drm,snare,at)
    uscita=f'build/linea_{nome}.wav';exec(fx)
