import numpy as np
from scipy import signal as sig,ndimage as ndi
from scipy.io import wavfile
rng=np.random.default_rng(8802); S=48000; N=S*21
ts=np.arange(N)/S; mix=np.zeros((N,2));send=mix.copy()
pi=np.pi; tw=pi*2; sn=np.sin;ex=np.exp
def norm(y):return y/(np.sqrt(np.mean(y*y))+1e-9)
def mx(y):return y/(np.max(abs(y))+.000001)
def bp(y,a,b):
 return sig.sosfilt(sig.butter(2,[a,b],fs=S,btype='bandpass',output='sos'),y)
def tim(d):return np.arange(round(d*S))/S
def osc(h,t):
 if np.ndim(h)<1:return sn(tw*t*h)
 return sn(tw/S*np.cumsum(h))
def rand(t,a,b):return norm(bp(rng.normal(size=len(t)),a,b))
def midi(n):return 440*2**((n-69)/12)
def ramp(a,b,t):
 x=np.clip((t-a)/(b-a),0.,1.)
 return x*x*(3-2*x)
def env(t,a=.02,r=.135):return ramp(0,a,t)*ramp(t[-1],t[-1]-r,t)
def put(at,y,vol=1,pan=0,rev=.23):
 j=int(at*S);l=min(N-j,len(y))
 if l<=0:return
 y=y[:l]
 if np.ndim(y)==1:
  x=y[:,None]*np.sqrt(np.array([1-np.array(pan),1+np.array(pan)]).T)
 else:x=y
 mix[j:j+l]+=vol*x;send[j:j+l]+=vol*x*rev
def tone(t,h):return np.cumsum(h)*tw/S
def qin(at,n,vol=.2,pan=-.15,mode=0,dur=3.2,glide=0):
 t=tim(dur);f=midi(n)
 # modal pluck with dispersive overtones, sliding pitch and dense wood transients
 h=f*(1+.0033*ex(-t*24)+(.0009+.0029*mode)*sn(tw*5.1*t)*ramp(.11,.42,t)+glide*ramp(.17,.39,t))
 a=tone(t,h);y=np.zeros_like(t)
 for k in range(1,18):
  w=abs(np.sin(k*.76))/(k**1.09)
  if mode==1:w=abs(np.sin(.375*k))/(k**1.28)
  if mode==2:w=1.0 if k==1 else .48/(k**1.58)
  y+=sn(k*a*(1+.000058*k*k)+.11*sn(4.3*k))*w*ex(-t*(1.34+.19*k**1.32))
 y+=.065*ex(-92*t)*rand(t,850,7200)+.022*ex(-26*t)*rand(t,250,1900)
 y+=.095*sn(tw*122*t)*ex(-29*t)
 put(at,mx(y)*env(t,.001,.22),vol,pan,.46)
def reed(at,notes,vol=.08,pan=.2,bow=False):
 t=tim(notes[-1][0]);note=np.interp(t,*zip(*notes));hp=midi(note)
 vib=.016 if bow else .009
 h=hp*(1+vib*np.sin(tw*(5.5*t+.05*sn(t*6)))*ramp(.15,.49,t)+.0013*rand(t,1,19))
 a=tone(t,h);amp=env(t,.13,.23)*(.85+.095*sn(9*t)+.03*rand(t,1,7))
 if bow:
  y=np.zeros_like(t)
  for i in range(1,17):y+=sn(i*a+.04*sin_val(i))*((.78/i**1.24)+.157*ex(-((i*h-1160)/310)**2)+.08*ex(-((i*h-2570)/660)**2))
  y+=.06*rand(t,1240,5750)*(.18+abs(sn(a)))
 else:
  y=sn(a)+.31*sn(2*a+.2)+.23*sn(3*a+.2)+.052*sn(4*a)+.031*sn(5*a)
  y+=.093*rand(t,920,4300)*(.56+.41*sn(a))+.039*rand(t,4200,6900)
  y+=.18*rand(t,550,2100)*ex(-t*19)
 put(at,amp*y,vol,pan,.56)
sin_val=np.sin
def drum(at,amp,n=53,pan=0,size=1):
 t=tim(2.3);f=n*(1+.51*ex(-t*33)+.12*ex(-t*4))
 a=tone(t,f)
 y=sn(a)*ex(-t*4.4/size)+.55*sn(a*1.514+.2)*ex(-t*6.02/size)+.38*sn(a*2.13)*ex(-t*8)+.17*sn(a*3.48)*ex(-t*15)
 y+=.53*rand(t,76,330)*ex(-t*15)+.19*rand(t,420,2250)*ex(-t*43)+.115*rand(t,1980,8200)*ex(-t*123)
 y+=.47*sn(tw*t*43)*ex(-t*3.3/size)
 y=np.tanh(y*.93)*env(t,.0017,.26)
 put(at,y,amp,pan,.41)
def gust(a,b,vol,lo,hi,pk=.58,pan=0,rev=.24):
 t=tim(b-a);p=t[-1]*pk;u=env(t,p,t[-1]-p)
 y=.84*rand(t,lo,hi)+.32*rand(t,max(23,lo*.51),hi*.47)
 put(a,y*u*(.86+.14*rand(t,1,13)),vol,pan,rev)
def gong(at,f,amp,dur):
 t=tim(dur);y=t*0
 for k,w in enumerate([1,1.047,1.318,1.862,2.34,2.72,3.15,4.69,5.1,6.67,8.05,9.38]):
  y+=osc(f*w*(1+.047*ex(-t*8)),t)*ex(-t*(1+.23*k))*(.56+.4*sn(2*pi*t*(1.48+k*.17)))/(k+1)**.58
 y+=.06*rand(t,1600,8200)*ex(-t*6)
 put(at,y*env(t,.026,.29),amp,.13,.72)
def crane(at,notes,amp,pan):
 t=tim(notes[-1][0]);f=np.interp(t,*zip(*notes))*(1+.008*rand(t,2,41)+.005*sn(81*t))
 a=tone(t,f)
 y=(.67*sn(a)+.55*sn(a*2)+.32*sn(3*a)+.19*sn(4*a)+.14*sn(5*a)+.13*rand(t,1510,3400))*(1+.28*sn(163*t)+.18*rand(t,13,50))
 put(at,y*env(t,.045,.10),amp,pan,.86)
 put(at+.227,y*env(t,.045,.135),amp*.24,-pan,.65)
def sus(at,n,l,vol,pan=0):
 t=tim(l);q=midi(n)
 y=(sn(tw*q*t)+.53*sn(tw*q*1.006*t)+.22*sn(tw*q*2.01*t)+.16*sn(tw*q*2.99*t))
 put(at,env(t,.36,.49)*y,vol,pan,.28)
# harmonic and string beds
for c in [-.68,.68]:
 gust(.0,6.32,.005,208,1730,.54,c,.31)
 gust(.0,17.92,.008,38,224,.48,c,.2)
sus(.11,38,3.05,.018)
sus(1.03,26,4.10,.049)
qin(.115,74,.172,-.2,2)
qin(.34,81,.046,.37,2)
# gravity drop, crown and small secondary splash
gust(.28,.89,.016,280,1800,.80,-.05,.23)
t=tim(1.5)
y=sn(tone(t,339+616*(1-ex(-t*16))))*ex(-t*21)+.36*sn(tone(t,533+790*(1-ex(-t*29))))*ex(-t*33)
y+=.24*rand(t,810,5675)*ex(-t*51)+.81*osc(89+133*ex(-t*13),t)*ex(-t*9.5)
put(.717,y*env(t,.002,.071),.275,-.01,.77)
for i in range(56):
 t=tim(.119);q=520+4100*rng.random()**2
 y=(.2*rand(t,1900,8400)+osc(q*(1+.71*ramp(0,.08,t)),t))*ex(-t*(62+q/94))
 put(.735+rng.random()**1.6*.68,y*env(t,.001,.013),rng.uniform(.006,.039),rng.uniform(-.61,.61),.61)
gust(.714,1.86,.025,820,7100,.095,-.29,.57)
gust(.93,2.94,.043,49,390,.39,.18,.29)
gust(1.24,2.61,.013,242,1170,.27,-.35)
qin(1.197,38,.227,-.18,1,3,.054)
qin(1.855,57,.134,.1,0)
qin(2.292,62,.178,-.30)
qin(2.69,69,.123,.21,2)
qin(2.95,74,.133,.28,2)
reed(2.84,[(0,64),(.105,69),(.55,69.1),(.7,67),(.98,67),(1.08,62),(1.62,62),(1.92,63),(2.20,62)],.098,.16)
crane(3.32,[(0,834),(.10,1071),(.19,1025),(.42,703)],.039,.43)
crane(3.89,[(0,740),(.056,992),(.15,869),(.29,691)],.033,-.12)
crane(4.14,[(0,674),(.061,824),(.19,690)],.022,-.33)
for i in range(3):gust(3.94+.28*i,4.26+.28*i,.018,153,1350,.44,-i*.22)
# first ascent
orch=np.load("orch.npy")
put(0,orch,.77,0,.39)
for at,f,l,v in [(4.52,26,3.57,.095),(4.91,33,2.90,.044),(8.54,26,1.57,.062),(9.63,24,1.62,.052),(10.83,26,1.8,.072),(13.88,34,1.23,.054),(14.76,36,1.24,.061),(15.85,38,1.39,.045)]:
 sus(at,f,l,v)
gust(4.10,4.978,.063,144,2303,.81,.17)
gust(4.58,6.14,.072,49,361,.36,-.25)
gust(4.73,5.63,.035,1100,6300,.31,-.24)
for a,q,v,pan in [(4.81,48,.329,0),(5.34,71,.138,-.34),(5.67,96,.092,.33),(5.82,51,.22,.13),(6.309,82,.148,-.44),(6.71,57,.238,0),(7.06,93,.152,.38),(7.245,53,.28,-.18),(7.524,70,.127,.24)]:
 drum(a,v,q,pan)
qin(4.86,50,.146,-.27)
qin(5.32,57,.161,-.13)
qin(5.67,62,.176,.15)
gong(4.82,100,.084,2.53)
reed(5.11,[(0,54),(.19,57),(.31,57),(.39,60),(.62,60),(.81,62),(1.25,62),(1.48,65),(1.78,65),(2.07,67),(2.44,69),(2.83,69)],.074,-.21,True)
def roar(at,amp,dur,base=1,pan=0):
 t=tim(dur);u=t/dur
 h=base*np.interp(u,[0,.16,.32,.50,.56,.68,.82,1],[39,52,66,89,83,69,46,27])*(1+.043*rand(t,3,36)+.027*sn(67*t))
 ph=tone(t,h)
 throat=norm(np.tanh(2.5*(sn(ph+.36*sn(.53*ph))+.63*sn(1.502*ph)+.32*sn(2.91*ph)+.28*rand(t,45,610))))
 grain=(1+.32*sn(.371*ph)+.13*rand(t,3,27))
 raw=throat*grain
 rumble=.47*norm(bp(raw,43,218))
 wind=.26*rand(t,89,388)*grain+.12*rand(t,330,1821)
 edge=.25*norm(bp(raw,289,526))+.14*norm(bp(raw,662,1130))+.08*norm(bp(raw,1380,2190))
 rasp=rand(t,819,3470)*(.21+.79*np.maximum(sn(ph*.333),0))
 y=rumble+wind+(edge+.29*rasp)*ramp(.17,.59,u)+.43*sn(ph*.51)
 shape=np.interp(u,[0,.09,.25,.39,.48,.56,.71,.9,1],[0,.106,.26,.46,.89,1,.81,.26,0])
 put(at,np.tanh(y*.98)*amp*env(t,.12,.16)*shape,1,pan,.52)
roar(4.93,.14,1.69,1.42,-.26)
gust(6.04,7.7,.037,120,900,.73,.41)
# cloud crossing and the intake of breath
for p in [1,-1]:
 gust(7.31,8.94,.052,163,980,.50+p*.08,p*.63,.16)
 gust(7.48,8.83,.034,560,5580,.45-p*.08,p*.69,.15)
gust(7.61,8.91,.071,39,170,.24,.0)
qin(8.614,81,.094,.09,2)
gong(8.59,218,.041,1.48)


for a,pitch,vol,pan in [(8.991,51,.244,-.02),(9.19,76,.112,.2),(9.51,70,.134,-.3),(9.99,53,.198,.15),(10.17,80,.119,-.38),(10.5,50,.251,-.07),(10.74,86,.18,.4),(10.99,68,.277,.2),(11.5,45,.405,0)]:
 drum(a,vol,pitch,pan)
for i in range(8):drum(10.89+.074*i,.047+.016*i,95+i*1.2,(-1)**i*.35,.45)
for i,n in enumerate([50,53,57,60,62,65,67,69,72]):
 qin(9.25+i*.25,n,.073+.012*i,-.28)
reed(9.16,[(0,57),(.21,62),(.41,62),(.82,65),(1.22,67),(1.55,69),(1.80,69),(2.2,72),(2.30,74),(2.635,74)],.061,-.19,True)
gust(9.03,11.63,.058,107,1684,.913,.35,.34)
gust(10.25,11.79,.053,815,7653,.779,-.29,.19)
roar(10.34,.61,2.177,1)
roar(10.65,.152,1.736,1.575,.35)
gong(11.51,74,.112,1.84)
gust(11.42,12.62,.104,39,298,.11,.09,.47)
def sub(at,f,am):
 t=tim(1.6)
 y=osc(f+58*ex(-11*t)-12*t,t)*ex(-t*2.9)*env(t,.012,.19)
 put(at,y,am,-.035,.19)
sub(11.48,49,.247)
sub(12.355,55,.223)
sub(13.773,62,.17)
# crest, close camera whoosh and scales
for tt0,lo,hi,vol,dur,pan in [(11.97,65,612,.085,.91,-.77),(12.16,571,6646,.062,.66,.66),(12.27,173,2230,.073,.55,-.63),(12.51,217,2114,.057,.53,.55),(12.36,1490,10234,.026,.33,-.77),(13.11,60,381,.067,.87,.53),(13.37,514,3717,.057,.71,-.4)]:
 gust(tt0,tt0+dur,vol,lo,hi,.51,pan,.18)
for i in range(31):
 at=12.53+.041*i-.00035*i**2
 freq=1250+1420*sn(.4*i)**2
 t=tim(.21);ph=tone(t,freq*(1.02-.117*ramp(0,.12,t)))
 y=.33*sn(ph)+.16*sn(ph*1.493)+.23*sn(ph*2.84)+.156*sn(ph*3.52)+.61*rand(t,2100,8300)
 put(at,y*env(t,.002,.07)*ex(-t*33),rng.uniform(.018,.056),.75*sn(.29*i+.56),.31)
# circular flourish, broad reprise, held final open fifth
for a,pitch,v,p in [(13.978,54,.29,-.06),(14.33,73,.127,-.32),(14.51,91,.123,.4),(14.974,58,.235,-.02),(15.53,81,.18,.41),(15.731,90,.11,-.27),(15.98,52,.293,0)]:
 drum(a,v,pitch,p)
gong(13.98,147,.097,2.82)
reed(13.93,[(0,60),(.17,62),(.49,62),(.64,65),(.92,67),(1.37,69),(1.57,72),(1.85,74),(2.21,74),(2.78,69),(2.97,69)],.079,-.25,True)
reed(14.24,[(0,67),(.23,69),(.72,69),(1.15,72),(1.64,74),(2.12,74),(2.58,74)],.057,.31)
for i,n in enumerate([50,57,62,65,67,69,72,74,81]):
 qin(14.003+.248*i,n,.125+.029*sn(i),.25*sn(i))
for i in range(2):
 gust(13.83+1.13*i,15.91+1.05*i,.026,266,2056,.52,(-1)**i*.66)
 gust(13.88+1.17*i,15.65+1.08*i,.033,79,726,.39,(-1)**i*-.42)
sus(15.66,26,1.68,.067)
# brush strokes on dry paper
def sweep(at,d,pan,a):
 t=tim(d)
 k=(.56+.21*rand(t,11,71)+.15*rand(t,33,231))
 y=(.71*rand(t,1630,6860)+.31*rand(t,910,2320)+.49*rand(t,3230,10540))*k
 put(at,y*env(t,.24*d,.53*d),a,pan,.12)
for o,d,a in [(0,.073,.039),(.06,.116,.038),(.177,.085,.029),(.269,.103,.047),(.381,.082,.024),(.433,.103,.04),(.52,.09,.031),(.593,.129,.053),(.732,.119,.045),(.846,.132,.047),(.951,.174,.051),(1.125,.086,.03),(1.197,.079,.026)]:
 sweep(16.91+o,d,.18*sn(o*12),a)
# the seal and its long answer
t=tim(.75)
impulse=.82*sn(tw*113*t)*ex(-t*32)+.37*sn(tw*308*t)*ex(-t*67)+.33*rand(t,214,907)*ex(-t*39)+.66*rand(t,1360,5270)*ex(-t*240)
put(18.35,impulse*env(t,.0004,.04),.39,.096,.34)
qin(18.383,50,.225,-.15,1,1.68)
qin(18.418,74,.136,.21,2,1.72)
# stereo early reflections and a diffuse, frequency-dependent late field
for j in [0,1]:
 source=send[:,j]*.62+send[:,1-j]*.38
 for j0,(delay,level) in enumerate([(.047,.38),(.082,.26),(.14,.31),(.239,.18),(.362,.14)]):
  i=int(S*(delay+j*.013*sn(j0)))
  mix[i:,j]+=level*source[:-i]
 t=tim(3.18)
 room=(rand(t,140,7600)*ex(-t*3.56)+.64*rand(t,89,2540)*ex(-t*2.43)+.31*rand(t,77,739)*ex(-t*2.57))*ramp(.032,.097,t)
 room=room/np.linalg.norm(room)
 mix[:,j]+=sig.fftconvolve(source,room,mode='full')[:N]*.71
mix=mix[:20*S]
for j in [0,1]:mix[:,j]=bp(mix[:,j],29,17800)
t=tim(20)
mix*=np.interp(t,[0,.6,1.2,2.82,3.9,4.63,5.02,7.5,8.27,8.97,10.03,11.12,11.52,12.5,13.72,14.24,15.98,16.7,16.96,18.27,18.43,20],[1.22,1.22,.94,1.11,.989,.97,.87,.97,1.,1.04,1.0,.89,.90,.94,1,.93,1.,.89,1.,1.4,1.24,1.19])[:,None]
mix*=env(t,.083,.39)[:,None]
print('rms before bus',np.round(20*np.log10(1e-9+np.sqrt(np.mean(mix.reshape(40,-1)**2,axis=1))),2))
peak=ndi.maximum_filter1d(abs(mix).max(axis=1),size=4800)
peak=ndi.uniform_filter1d(peak,1900)
level=ndi.uniform_filter1d(np.mean(mix**2,axis=1),size=15400)
target=np.interp(t,[0,.58,.71,1.05,1.24,2.8,3.3,4.4,4.85,5.5,7.51,8.1,8.62,9.04,10.8,11.23,12.5,13.0,13.7,14,15,16.25,17,18.27,18.46,20],[.74,.74,1.17,1.06,.94,.90,.83,.86,1.51,1.40,1.38,.74,.68,1.36,1.6,1.44,1.41,1.51,1.48,1.41,1.43,1.45,1.20,1.21,.95,.91])
gain=target/(1+np.maximum(0,level)**.74*6.1)
gain=np.minimum(gain,.97/np.maximum(peak,.02))
mix=np.tanh(mix*gain[:,None]*1.18)
mix*=.848/max(abs(mix).max(),.001)
print('rms',np.round(20*np.log10(1e-9+np.sqrt(np.mean(mix.reshape(20,-1)**2,axis=1))),2))
wavfile.write("score.wav",S,(mix*32767).astype('int16'))

