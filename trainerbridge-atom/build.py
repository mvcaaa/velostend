import re,os,subprocess,sys,glob,hashlib
from concurrent.futures import ThreadPoolExecutor
R=os.environ.get('TB_BUILD','/tmp/bld'); src,out=map(os.path.abspath,sys.argv[1:3]); os.makedirs(out,exist_ok=True)
core=glob.glob(R+'/x_esp32-core*/esp32-core*')[0]; libs=glob.glob(R+'/x_esp32-libs*/esp32-libs')[0]
P={}
for l in open(core+'/platform.txt'):
    l=l.rstrip('\n')
    if l and l[0]!='#' and '=' in l: k,v=l.split('=',1); P[k]=v
menus={}
for l in open(core+'/boards.txt'):
    if l.startswith('esp32.'):
        k,v=l.rstrip('\n')[6:].split('=',1)
        m=re.match(r'menu\.([^.]+)\.([^.]+)(?:\.(.+))?$',k)
        if m:
            a,b,c=m.groups(); menus.setdefault(a,b)
            if c and menus[a]==b: P[c]=v
        else: P[k]=v
P.update({'build.path':out,'build.project_name':'TrainerBridge.ino','build.source.path':src,'build.arch':'ESP32','build.core.path':core+'/cores/esp32',
 'build.variant.path':core+'/variants/esp32','build.fqbn':'esp32:esp32:esp32','runtime.os':'linux','runtime.ide.version':'10607','runtime.platform.path':core,
 'compiler.path':R+'/gcc/xtensa-esp-elf/bin/','compiler.sdk.path':libs,'tools.esp32-arduino-libs.path':libs,'file_opts.path':out+'/file_opts'})
print({k:P[k] for k in('build.flash_mode','build.boot','build.flash_freq','build.partitions','build.memory_type')},menus)
def X(s,**k):
    d={**P,**k}
    for _ in range(12):
        n=re.sub(r'\{([^{}]+)\}',lambda m:d.get(m[1],m[0]),s)
        if n==s: break
        s=n
    return s
def run(c):
    c=re.sub(r'(-D\w+)="([^"]*)"',r"""\1='"\2"'""",c)
    r=subprocess.run(c,shell=True,capture_output=True,text=True)
    if r.returncode: print(c[:300]);print(r.stderr[-5000:]);sys.exit(1)
    return r.stderr+r.stdout
open(out+'/build_opt.h','w').close(); open(out+'/file_opts','w').close()
shut=f'cp -f {core}/tools/partitions/{P["build.partitions"]}.csv {out}/partitions.csv'; run(shut)
nim=R+'/nimble/src'
inc=f'-I{core}/cores/esp32 -I{core}/variants/esp32 -I{core}/libraries/Preferences/src -I{nim}'
nf='-DCONFIG_BT_NIMBLE_MSYS1_BLOCK_COUNT=32'
P['compiler.c.extra_flags']=nf;P['compiler.cpp.extra_flags']=nf
def srcs(d): return [f for e in('c','cpp','S') for f in glob.glob(d+'/**/*.'+e,recursive=True)]
ino=out+'/TrainerBridge.ino.cpp'; open(ino,'w').write(f'#include <Arduino.h>\n#line 1 "{src}/TrainerBridge.ino"\n'+open(src+'/TrainerBridge.ino').read())
groups=[('sk',[ino]+glob.glob(src+'/*.cpp')),('lib',srcs(core+'/libraries/Preferences/src')+srcs(nim)),('core',srcs(core+'/cores/esp32')+srcs(core+'/variants/esp32'))]
jobs=[]
for g,fs in groups:
    for f in fs:
        o=f'{out if g=="sk" else R+"/cache"}/{g}_{hashlib.md5(f.encode()).hexdigest()[:8]}_{os.path.basename(f)}.o'
        os.makedirs(os.path.dirname(o),exist_ok=True); jobs.append((g,f,o))
co=R+'/cache/core_opts'; os.makedirs(R+'/cache',exist_ok=True); open(co,'w').write('-DARDUINO_CORE_BUILD')
def comp(j):
    g,f,o=j
    if g!='sk' and os.path.exists(o): return ''
    rec={'c':'c','cpp':'cpp','S':'S'}[f.rsplit('.',1)[1]]
    k={'includes':inc,'source_file':f,'object_file':o}
    if g=='core': k['file_opts.path']=co
    if g=='sk': k['compiler.warning_flags']='-Wall -Wextra'
    c=X(P[f'recipe.{rec}.o.pattern'],**k)
    w=run(c); return w if g=='sk' else ''
with ThreadPoolExecutor(4) as ex:
    for w in ex.map(comp,jobs):
        if w: print(w)
a=out+'/core.a'
if os.path.exists(a): os.remove(a)
for i in ['core']:
    run(X('"{compiler.path}{compiler.ar.cmd}" cr '+a+' ')+' '.join(o for g,f,o in jobs if g=='core'))
run(X(P['recipe.c.combine.pattern'],object_files=' '.join(o for g,f,o in jobs if g!='core'),archive_file_path=a))
E='python3 -m esptool '
b=f'{libs}/bin/bootloader_{P["build.boot"]}_{X("{build.boot_freq}")}.elf'
run(X(f'{E} --chip esp32 elf2image --flash-mode {{build.flash_mode}} --flash-freq {{build.img_freq}} --flash-size {{build.flash_size}} -o {out}/bootloader.bin {b}'))
run(f'python3 {core}/tools/gen_esp32part.py -q {out}/partitions.csv {out}/partitions.bin')
run(X(f'{E} --chip esp32 elf2image --flash-mode {{build.flash_mode}} --flash-freq {{build.img_freq}} --flash-size {{build.flash_size}} --elf-sha256-offset 0xb0 -o {out}/app.bin {out}/TrainerBridge.ino.elf'))
run(f'cp {core}/tools/partitions/boot_app0.bin {out}/')
print({f:os.path.getsize(out+'/'+f) for f in('bootloader.bin','partitions.bin','boot_app0.bin','app.bin')})
