import numpy as np,ctypes as ct
S=48000
lib=ct.CDLL("libfluidsynth.so.3")
P=ct.c_void_p
lib.new_fluid_settings.restype=P
lib.new_fluid_synth.restype=P
s=P(lib.new_fluid_settings())
lib.fluid_settings_setnum(s,b'synth.sample-rate',ct.c_double(S))
lib.fluid_settings_setnum(s,b'synth.gain',ct.c_double(.35))
for k in (b'synth.reverb.active',b'synth.chorus.active'):lib.fluid_settings_setint(s,k,0)
synth=P(lib.new_fluid_synth(s))
sfid=lib.fluid_synth_sfload(synth,b'/usr/share/sounds/sf2/TimGM6mb.sf2',1)
print('sfid',sfid)
events=[]
for ch,pg in enumerate([48,49,42,60,57,61,45,46,47,116,44,52,50,41,70,111]):
 lib.fluid_synth_program_select(synth,ch,sfid,0,pg)
 lib.fluid_synth_cc(synth,ch,10,[42,81,67,40,60,84,78,43,50,64,68,85,74,48,94,71][ch])
 lib.fluid_synth_cc(synth,ch,91,0)
def play(t,ch,notes,loud,dur):
 if type(notes)==int:notes=[notes]
 for k,n in enumerate(notes):
  dt=t+.008*(k%3)
  events.append((int(dt*S),ch,n,loud))
  events.append((int((dt+dur)*S),ch,n,0))
# Five-note theme D F G A C over a moving open-fifth bass
for t,chord,high,dur,intensity in [
 (1.20,[26,33],[50,57],1.71,33),(2.94,[26,33],[50,57,64],1.70,41),
 (4.735,[26,33],[50,57,65],.97,76),(5.73,[24,31],[48,55,64],.95,79),
 (6.72,[22,29],[46,53,62],.47,95),(7.22,[24,31],[48,55,64],.53,104),
 (8.94,[26,33],[50,57,65],.97,74),(9.933,[24,31],[48,55,64],.48,86),
 (10.435,[22,29],[46,53,62],.47,99),(10.925,[24,31],[48,55,64],.45,112),
 (11.434,[26,33],[50,57,65,69],.93,121),(12.47,[26,33],[50,57],.71,62),
 (13.92,[22,29],[46,53,62,69],.94,111),(14.935,[24,31],[48,55,64,67],.90,116),
 (15.93,[26,33],[50,57,62,65],.93,114)]:
 play(t,1,chord,intensity,dur);play(t+.017,0,high,int(intensity*.78),dur)
 if intensity>=69:
  play(t,2,[chord[0]+12,chord[1]+12],intensity,dur*.98)
  play(t+.012,3,[high[-1]-12,high[0]],intensity,dur-.03)
  if intensity>92:play(t+.03,4,[chord[0]+12,high[1]-12],int(intensity*.70),dur*.88)
 if intensity>=109:play(t,5,[high[0],high[1]],int(intensity*.61),dur*.88)
for t,notes,vol in [(4.83,[38,45,50,57,38,45,50,53,36,43,48,55,36,43,48,55,34,41,46,53,36,43,48,55],63),
 (9.00,[38,45,50,57,38,45,50,53,36,43,48,55,34,41,46,53,36,43,48,55],87),
 (14.00,[34,41,46,53,46,53,58,65,36,43,48,55,48,55,60,67,38,45,50,57,50,57],85)]:
 for i,n in enumerate(notes):
  play(t+i*.125,10,[n,n+12],min(124,int(vol*(1 if i%4==0 else .73)+i)),.105)
  if i%4==0:play(t+i*.125,8,n,int(vol*.86),.28)
for t,notes,vel in [(5,[57,62,65,67,69,67],75),(9.5,[53,60,62,65,67,69,72,74],96),(13.98,[65,67,69,72,74,77,79,81],106)]:
 for i,n in enumerate(notes):
  play(t+.25*i,13,n,vel,.28)
  play(t+.25*i,3,n-12,int(vel*.72),.26)
play(11.45,0,[74,81],90,.65)
play(15.88,0,[74,81],94,.93)
play(15.933,3,[62,69],101,.92)
for t,pitch,vel in [(4.82,38,87),(6.75,34,83),(7.241,36,98),(9,38,92),(10,36,105),(10.5,34,105),(11,36,118),(11.5,38,125),(14,34,108),(15,36,111),(16,38,115)]:
 play(t,9,pitch+6,vel,.35)
 play(t,8,pitch,vel,.49)
for t in [4.67,7.3,10.91,13.72,15.78]:
 for i,v in enumerate([50,57,62,65,69,74,77,81]):
  play(t+i*.031,7,v,76+i*4,.69)
events.sort()
out=np.zeros((S*21,2),dtype='float32')
k=0
for f,ch,p,v in events+[(len(out),1,55,0)]:
 if f>k:
  ptr=P(out.ctypes.data+k*8)
  lib.fluid_synth_write_float(synth,f-k,ptr,0,2,ptr,1,2)
  k=f
 if v:lib.fluid_synth_noteon(synth,ch,p,v)
 else:lib.fluid_synth_noteoff(synth,ch,p)
print(np.abs(out).max(),np.sqrt(np.mean(out**2)))
np.save('orch.npy',out)

