#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
# Genera firmware/src/dsp/suoni.h dalla prova approvata (demo.py, piastra.py, linee.py), cosi' il firmware
# usa gli stessi campioni, filtri e livelli. Dalla radice, dopo tools/demo.sh: python3 tools/gen_suono.py
import ast,io,contextlib
with contextlib.redirect_stdout(io.StringIO()):
    exec(open('tools/piastra.py').read().replace('confronto_','gen_'))
from scipy.signal import butter
A4=load('guitar_A4.wav',439.6,0.95)          # solo firmware: le note alte della chitarra
k_wet=float(np.sqrt((p**2).mean())/np.sqrt((piastra(mono,round(float(dec),2))**2).mean()))*.3
LINEE=ast.literal_eval(open('tools/linee.py').read().split('LINEE=')[1].split('\nbars=')[0])
out=['/* Generato da tools/gen_suono.py: non modificare. */','#pragma once','#include <stdint.h>']
def arr(nome,x):
    v=np.clip(np.round(np.asarray(x)*32767),-32768,32767).astype(int)
    out.append(f'#define {nome}_N {len(v)}\nstatic const int16_t {nome}[{len(v)}] = {{')
    out.extend(','.join(map(str,v[i:i+20]))+',' for i in range(0,len(v),20));out.append('};')
for nome,x in (('S_BF',F[0]),('S_BG',G[0]),('S_G3',g3[0]),('S_A3',a3[0]),('S_A4',A4[0]),('S_CLIC',ck),('S_KICK',kick),('S_SNARE',snare),('S_HAT0',hats[0]),('S_HAT1',hats[1])):
    arr(nome,x)
for nome,f,t in (('C_PICK',[1400,4500],'bandpass'),('C_LOW',150,'lowpass'),('C_HP',220,'highpass'),('C_SEND',[250,5000],'bandpass')):
    sos=butter(2,f,t,fs=SR,output='sos')
    out.append(f'#define {nome}_N {len(sos)}\nstatic const float {nome}[{len(sos)}][5] = {{'+
               ','.join('{'+','.join(f'{float(c):.8e}f' for c in (s[0],s[1],s[2],s[4],s[5]))+'}' for s in sos)+'};')
out+=[f'#define S_DECAY {float(dec):.2f}f',f'#define S_WET {k_wet:.6g}f',f'#define S_NORM {float(g):.6g}f']
def passi(riga):                       # stessa regola di linee.py per la durata
    p=riga.split();assert len(p)==16;r=[]
    for i,t in enumerate(p):
        if t in('.','-'):r.append((-1,0));continue
        L=1
        while i+L<16 and p[i+L]=='-':L+=1
        if i+L<16 and p[i+L]=='.':
            L=max(L,2) if L==1 and i%2==0 and (i+2>=16 or p[i+1]=='.') else L
        r.append((int(t),L))
    return r
out.append(f'#define N_LINEE {len(LINEE)}\nstatic const int8_t S_LINEE[N_LINEE][2][16][2] = {{')
for nome,*righe in LINEE:
    out.append('{'+','.join('{'+','.join('{%d,%d}'%c for c in passi(righe[b%len(righe)]))+'}' for b in (0,1))+'}, /* '+nome+' */')
out.append('};')
out.append('static const char *const S_NOMI[N_LINEE] = {'+','.join('"%s"'%l[0].split('_',1)[1].upper() for l in LINEE)+'};')
open('firmware/src/dsp/suoni.h','w').write('\n'.join(out)+'\n')
print(f'suoni.h: piastra {dec:.2f}, wet {k_wet:.3f}, norm {g:.3f}')
