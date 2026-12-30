#!/usr/bin/python3 -B
"""绘梦。通过独立分镜表驱动 Metal 画面和 FFmpeg 输出。"""
import argparse
import json
import math
import os
from pathlib import Path
import shutil
import signal
import subprocess as sp
import sys
import tempfile
from fractions import Fraction

HERE = Path(__file__).resolve().parent
TEMPLATE = HERE.parent / 'assets' / 'studio'
if (HERE / '绘梦.mm').is_file():
    TEMPLATE = HERE
SCENES = {
    # scene id, start and end of the source movement, in seconds
    'lanterns': (6, 0, 8), 'custom': (7, 0, 7), 'star': (8, 0, 3), 'bloom': (9, 0, 2),
    'fall': (0, 0, 3.57), 'canal': (0, 3.57, 13.3),
    'child': (1, 13.3, 34.87), 'meadow': (2, 34.87, 41.42),
    'sunflowers': (3, 41.42, 50.32), 'ocean': (4, 50.32, 60.52),
    'whale': (4, 54.71, 59.71), 'planet': (5, 60.52, 73.77),
    'ending': (1, 73.77, 80.20)
}
LOOKS = ('original', 'jade', 'amber', 'indigo')
SHAPES = {'16:9':(16,9),'9:16':(9,16),'1:1':(1,1)}
RATES = (24,25,30,50,60)
CLASSIC = 'fall,canal,child,meadow,sunflowers,ocean,planet,ending'
DEFAULT_FPS = 60
TRANSITIONS = {'cut': -1, 'petals': 1, 'tide': 2, 'world': 3, 'paper': 17}

def entrance(before, after):
    # Only choose motifs that are already present in the action.
    if before == after or (before, after) == ('child', 'meadow'):
        return 'cut'
    if (before, after) == ('ocean', 'planet'):
        return 'world'
    if after in ('ocean', 'whale'):
        return 'tide'
    if after in ('sunflowers', 'meadow'):
        return 'petals'
    return 'cut'

def ensure(test, msg):
    if not test:
        raise ValueError(msg)

def num(value, name, lo=0, hi=86400):
    ensure(type(value) in (int,float) and math.isfinite(value) and lo <= value <= hi,
           f'{name} 必须是 {lo} 到 {hi} 之间的数')
    return value

def nearest(q):
    return int(q+Fraction(1,2))

def frames(seconds, fps):
    return nearest(Fraction(str(num(seconds,'时间')))*fps)

def schema(d, allowed, where):
    ensure(isinstance(d,dict),f'{where} 必须是 JSON 对象')
    extra=set(d)-set(allowed.split())
    ensure(not extra,f'{where} 含未知字段 {sorted(extra)}')

def plan(doc):
    schema(doc,'title fps aspect palette seed shots','工程')
    ensure(isinstance(doc.get('title'),str) and doc['title'].strip(),'请填写片名 title')
    fps = doc.get('fps',DEFAULT_FPS)
    ensure(type(fps) is int and fps in RATES, f'fps 可选 {RATES}')
    shape = doc.get('aspect','16:9')
    ensure(shape in SHAPES, f'画幅可选 {list(SHAPES)}')
    base = doc.get('palette','original')
    ensure(base in LOOKS, f'palette 可选 {LOOKS}')
    seed = doc.get('seed',83)
    ensure(type(seed) is int and 0<=seed<=2147480000,'seed 需为非负整数且不超过 2147480000')
    shots = doc.get('shots')
    ensure(isinstance(shots,list) and shots, 'shots 至少需要一个镜头')
    total = Fraction(0)
    rows = []
    for i,s in enumerate(shots):
        label=f'镜头 {i+1}'
        schema(s,'scene seconds trim palette transition zoom pan tilt seed',label)
        key=s.get('scene')
        ensure(isinstance(key,str) and key in SCENES,f'{label} 的场景无效，可选 {", ".join(SCENES)}')
        sid,a,b = SCENES[key]
        length=round(b-a,5)
        trim=s.get('trim',[0,length])
        ensure(isinstance(trim,list) and len(trim)==2, f'{label} trim 需要起止秒数')
        l,r=(num(v,'trim',0,length) for v in trim)
        ensure(l<r,f'{label} trim 的结束须晚于开始')
        first=nearest(total*fps)
        seconds=num(s.get('seconds',round(r-l,6)),label+' seconds',1/fps)
        total+=Fraction(str(seconds))
        last=nearest(total*fps)
        ensure(last>first and last<2**31, f'{label} 的帧数超出范围')
        look=s.get('palette',base)
        ensure(look in LOOKS, f'{label} 的 palette 无效')
        shotseed=s.get('seed',seed)
        ensure(type(shotseed) is int and 0<=shotseed<=2147480000,'镜头 seed 值无效')
        trans=s.get('transition','cut')
        ensure(isinstance(trans,str) and trans in TRANSITIONS and (i>0 or trans=='cut'), f'{label} 的入场转场无效')
        incoming=TRANSITIONS[trans]
        if trans!='cut':
            if trans=='world':
                ensure(shots[i-1]['scene']=='ocean' and key=='planet' and l==0 and
                       abs(rows[-1][8]-SCENES['ocean'][2])<.0001,
                       f'{label} 的 world 需要 ocean 保留末尾、planet 从头开始。其他组合可改用 tide 或 cut。')
            if trans=='paper':
                incoming+=(i*131+seed)%7919
            rows[-1][6]=incoming
        lens=[num(s.get(k,d),k,lo,hi) for k,d,lo,hi in [('zoom',1,.1,5),('pan',0,-2,2),('tilt',0,-2,2)]]
        rows.append([first,last,sid,LOOKS.index(look),shotseed,incoming,-1,
                     round(a+l,7),round(a+r,7),*lens])
    return fps,shape,rows

def project_doc(title,spec,fps=DEFAULT_FPS,aspect='16:9',palette='original',seed=83):
    if spec=='short':
        # Trim the actions instead of speeding 30 seconds of camera movement into six.
        shots=[{'scene':'bloom'}, {'scene':'ocean','trim':[8.5,10.2]},
               {'scene':'planet','trim':[0,3.06],'seconds':2.3,'zoom':1.03}]
    else:
        shots=[]
        for item in (CLASSIC if spec=='classic' else spec).split(','):
            name,sep,length=item.strip().partition(':')
            shot={'scene':name}
            if sep:
                shot['seconds']=float(length)
            shots.append(shot)
    for prev,shot in zip(shots,shots[1:]):
        effect=entrance(prev['scene'],shot['scene'])
        if effect!='cut':
            shot['transition']=effect
    doc=dict(title=title,fps=fps,aspect=aspect,palette=palette,seed=seed,shots=shots)
    plan(doc)
    return doc

def new_project(args):
    dest=args.project.absolute()
    ensure(not os.path.lexists(dest),'已有同名路径，未覆盖。请另选新目录或直接打开原工程。')
    doc=project_doc(args.title or dest.name,args.scenes,args.fps,args.aspect,args.palette,args.seed)
    ensure((TEMPLATE/'绘梦.mm').is_file(),'未找到渲染器源码')
    dest.mkdir(parents=True,exist_ok=False)
    for path in TEMPLATE.iterdir():
        if path.is_file() and path.suffix in {'.hpp','.metal','.mm'}:
            shutil.copyfile(path,dest/path.name)
    shutil.copy2(Path(__file__).resolve(),dest/'film.py')
    (dest/'分镜.json').write_text(json.dumps(doc,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    print('已新建',dest)
    show_plan(doc)

def show_plan(doc):
    fps,shape,rows=plan(doc)
    print(f"{doc['title']} · {shape} · {fps} fps · {rows[-1][1]} 帧 · {rows[-1][1]/fps:.3f} 秒")
    for s,row in zip(doc['shots'],rows):
        print(f"{row[0]/fps:8.3f} – {row[1]/fps:8.3f}  {s['scene']}  {LOOKS[row[3]]}  {s.get('transition','cut')}")

def tools():
    # Explicit paths take priority over PATH and common local install locations.
    home=Path.home()
    def command(binary,envname):
        override=os.environ.get(envname) or os.environ.get(binary.upper())
        paths=[Path('/opt/homebrew/bin')/binary,Path('/usr/local/bin')/binary,
               home/'.local/bin'/binary]
        found=shutil.which(binary)
        if found:
            paths.insert(0,Path(found))
        if override:
            paths=[Path(override).expanduser()]
        for p in paths:
            if p.is_file() and os.access(p,os.X_OK):
                return str(p.resolve())
        raise ValueError(f'没找到 {binary}，可用环境变量 {envname} 指定已有可执行文件的路径。')
    return command('ffmpeg','FF'),command('ffprobe','FP')

def build(root,work,doc):
    ensure(sys.platform=='darwin' and Path('/usr/bin/clang++').exists(), '需要支持 Metal 的 Mac 和现有 clang++')
    ensure(sp.run(['/usr/bin/xcode-select','-p'],stdout=sp.DEVNULL,stderr=sp.DEVNULL).returncode==0,'未找到已配置的开发工具')
    fps,shape,rows=plan(doc)
    table = ['struct Shot {int first,end,scene,grade,seed,inPaper,outPaper; float begin,stop,zoom,pan,tilt;};',
             f'constexpr int frameRate={fps};','constexpr Shot shots[]={']
    for r in rows:
        line=[str(int(x)) for x in r[:7]]+[f'{x:.9f}f' for x in r[7:]]
        table.append('{'+','.join(line)+'},')
    (work/'剪辑.inc').write_text('\n'.join(table+['};']),encoding='utf-8')
    binary=work/'film'
    cache=str(work/'clang')
    env=dict(os.environ,TMPDIR=str(work),CLANG_MODULE_CACHE_PATH=cache)
    sp.run(['/usr/bin/clang++','-std=c++20','-fobjc-arc','-O3','-ffast-math','-Wno-unused-value',
            '-fmodules-cache-path='+cache,'-I',str(work),'-framework','Metal','-framework','Foundation',
            str(root/'绘梦.mm'),'-o',str(binary)],cwd=root,env=env,check=True)
    return binary

def doctor():
    ff,fp=tools()
    for tool in (ff,fp):
        print(tool,sp.check_output([tool,'-version'],text=True).splitlines()[0])
    enc=sp.check_output([ff,'-v','error','-encoders'],text=True)
    ensure(' libx264 ' in enc, '现有 FFmpeg 缺少 libx264')
    with tempfile.TemporaryDirectory(prefix='paint-check-') as d:
        binary=build(TEMPLATE,Path(d),project_doc('预检','lanterns'))
        gpu=sp.check_output([str(binary),'probe'],cwd=TEMPLATE,text=True).strip()
        print('C++20 编译通过，Metal 设备',gpu,'，H.264 编码器可用。')

def probe(fp,path,*args):
    return json.loads(sp.check_output([fp,'-v','error',*args,'-of','json',str(path)]))

def audio_digest(ff,path):
    return sp.check_output([ff,'-nostdin','-v','error','-xerror','-i',str(path),
                           '-map','0:a:0','-c','copy','-f','hash','-hash','sha256','pipe:'])

def packets(fp,path,track):
    data=probe(fp,path,'-select_streams',track,'-show_packets','-show_streams',
               '-show_entries','packet=pts,duration:stream=time_base')
    base=Fraction(data['streams'][0]['time_base'])
    return [(p['pts']*base,p['duration']*base) for p in data['packets']]

def verify(ff,fp,path,target=None,source=None):
    streams=probe(fp,path,'-show_streams')['streams']
    videos=[s for s in streams if s['codec_type']=='video']
    audios=[s for s in streams if s['codec_type']=='audio']
    ensure(len(videos)==1,'应有一条视频流')
    v=videos[0]
    fps=Fraction(v['r_frame_rate'])
    events=sorted(packets(fp,path,'v:0'))
    ensure(events and all(p==i/fps and d==1/fps for i,(p,d) in enumerate(events)), '画面时间戳不连续或帧率不恒定')
    count=len(events)
    if target:
        ensure((v['width'],v['height'],fps,count,len(audios))==target, '分辨率、帧率、帧数或音轨数量与计划不一致')
        ensure(v['codec_name']=='h264' and v['color_space']=='bt709' and v['pix_fmt']=='yuv420p','色彩或编码与计划不一致')
    if audios:
        a=audios[0]
        ensure(abs(float(a['duration'])-float(count/fps))<=max(.05,1/float(fps)),'音频与画面长度偏差过大')
        ensure(abs(float(a.get('start_time',0)))<.05,'音频起点与视频不同')
        sp.run([ff,'-nostdin','-xerror','-v','error','-i',str(path),'-map','0:a:0','-f','null','-'],check=True)
    if source:
        ensure(audio_digest(ff,source)==audio_digest(ff,path),'复制的音频内容有变化')
        ensure(packets(fp,source,'a:0')==packets(fp,path,'a:0'),'复制的音频时间戳有变化')
        print('音频数据及时间戳与来源相同')
    cmd=[ff,'-nostdin','-v','error','-xerror','-i',str(path),'-map','0:v:0','-vf',
         'scale=80:46:flags=area,format=gray','-fps_mode','passthrough','-f','rawvideo','pipe:']
    size=80*46
    with sp.Popen(cmd,stdout=sp.PIPE) as p:
        last=None
        dark=still=n=0
        marks=[]
        changes=[]
        with p.stdout:
            while True:
                frame=p.stdout.read(size)
                if not frame:
                    break
                ensure(len(frame)==size,'视频末帧不完整')
                dark=dark+1 if sum(frame)<6*size else 0
                still=still+1 if frame==last else 0
                if dark==1 or still==max(3,round(fps/4)):
                    marks.append((round(float(n/fps),3),'黑场' if dark==1 else '静止'))
                if last is not None and frame!=last:
                    change=sum(abs(x-y) for x,y in zip(frame,last))/size
                    if change>10:
                        changes.append((change,n))
                last=frame
                n+=1
        ensure(p.wait()==0 and n==count, '视频解码失败或总帧数有误')
    print(f"解码通过 · {v['width']}×{v['height']} · {fps} fps · {count} 帧 · {float(count/fps):.3f} 秒 · "
          f"{'有声' if audios else '无声'} · {path.stat().st_size/1e6:.2f} MB")
    if marks:
        print('复核这些黑场或静止是否符合分镜（秒）',marks[:30])

    if changes:
        review=[]
        for _,n in sorted(changes,reverse=True):
            if all(abs(other-n)>fps/2 for other in review):
                review.append(n)
                if len(review)==5:
                    break
        print('可抽看帧间亮度变化较大的位置（秒）',[round(float(n/fps),3) for n in sorted(review)])

def sample_points(rows, first, stop, limit=32):
    """Choose output-frame indices, with both sides of cuts and each shot's interior."""
    count=stop-first
    if count<=limit:
        return list(range(first,stop))
    cuts=[row[0] for row in rows if first<row[0]<stop]
    if len(cuts)>limit//2:
        cuts=[cuts[i*len(cuts)//(limit//2)] for i in range(limit//2)]
    points={f for cut in cuts for f in (cut-1,cut)}
    for row in rows:
        lo,hi=max(first,row[0]),min(stop,row[1])
        if lo<hi and len(points)<limit:
            points.add((lo+hi)//2)
    # Fill the largest uncovered interval next. Do not assume a full-length export.
    while len(points)<limit:
        bounds=[first-1,*sorted(points),stop]
        a,b=max(zip(bounds,bounds[1:]),key=lambda pair:pair[1]-pair[0])
        points.add((a+b)//2)
    return sorted(points)

def compare_samples(ff,binary,root,temp,env,rows,first,stop,fps,rw,rh,samples,scale):
    """Re-render a small, deterministic sample. Never save uncompressed frame sequences."""
    if ' ssim ' not in sp.check_output([ff,'-nostdin','-v','error','-filters'],text=True):
        print('当前 FFmpeg 没有 ssim，已跳过压缩对照，请用静帧与成片对照。')
        return
    points=sample_points(rows,first,stop)
    select='+'.join(r'eq(n\,%d)'%(k-first) for k in points)
    clock=f'settb=1/{fps},setpts=N'
    graph=(f'[0:v]{scale},{clock}[ref];[1:v]select={select},{clock}[encoded];'
           '[encoded][ref]ssim=stats_file=compare.log:eof_action=endall:shortest=1[score]')
    cmd=[ff,'-nostdin','-v','error','-xerror','-f','rawvideo','-pix_fmt','bgra','-s',f'{rw}x{rh}',
         '-framerate',str(fps),'-i','pipe:','-threads','4','-i',str(temp),
         '-filter_complex_threads','2','-filter_complex',graph,'-map','[score]','-an','-f','null','-']
    with sp.Popen([str(binary),str(rw),str(rh),str(samples),'frames',*map(str,points)],
                  cwd=root,env=env,stdout=sp.PIPE) as p:
        with p.stdout:
            sp.run(cmd,cwd=temp.parent,env=env,stdin=p.stdout,check=True)
        ensure(p.wait()==0,'抽样帧重新绘制失败')
    scores=[float(line.partition('All:')[2].partition(' ')[0])
            for line in (temp.parent/'compare.log').read_text().splitlines() if 'All:' in line]
    ensure(len(scores)==len(points) and all(map(math.isfinite,scores)), 'SSIM 对照帧数或分值异常')
    worst=scores.index(min(scores))
    print(f'压缩对照 · {len(scores)} 帧 · 平均 SSIM {sum(scores)/len(scores):.5f} · '
          f'最低 {scores[worst]:.5f}，位于导出视频 {(points[worst]-first)/fps:.3f} 秒')


def soundtrack(ff,fp,args,start,frames_out,fps):
    if not args.audio:
        ensure(args.audio_offset==0 and not args.copy_audio, '--audio-offset 或 --copy-audio 需指定 --audio')
        return [],['-an'],None
    path=args.audio.expanduser().resolve()
    ensure(path.is_file(),'未找到音频来源')
    items=probe(fp,path,'-select_streams','a:0','-show_streams')['streams']
    ensure(items,'输入文件没有音轨')
    a=items[0]
    duration=frames_out/fps
    offset=start/fps+num(args.audio_offset,'音频起点')
    if args.copy_audio:
        ensure(a['codec_name']=='aac' and offset==0 and abs(float(a.get('start_time',0)))<1e-6
               and abs(float(a.get('duration',-1))-duration)<=max(.025,1/fps),
               '直接复制需从 0 秒开始、时长差不超过一帧或 25 毫秒（取较大值）的 AAC。剪辑或其他格式请去掉 --copy-audio。')
        return ['-i',str(path)],['-map','1:a:0','-c:a','copy'],path
    if 'duration' in a:
        ensure(offset<float(a['duration']),'音频起点已超过音轨末尾')
        if offset+duration>float(a['duration'])+.05:
            print('音频长度不足，结尾用静音补足，没有循环或变速。')
    filt=f'atrim=start={offset:.9f},asetpts=PTS-STARTPTS,apad,atrim=duration={duration:.9f}'
    return ['-i',str(path)],['-map','1:a:0','-af',filt,'-c:a','aac','-b:a','192k'],None

def publish(src,dst):
    # Atomic no-clobber commit on the destination volume.
    ensure(not os.path.lexists(dst),'已有同名文件，未覆盖')
    os.link(src,dst)

def dimensions(shape,edge):
    x,y=SHAPES[shape]
    return tuple(round(edge*n/min(x,y)/2)*2 for n in (x,y))

def render(args,doc):
    root=args.project.resolve()
    fps,shape,rows=plan(doc)
    total=rows[-1][1]
    still=args.cmd=='still'
    if args.edge is not None:
        ensure(96<=args.edge<=2160 and args.edge%2==0,'短边需为 96 至 2160 的偶数')
    if args.samples is not None:
        ensure(1<=args.samples<=32,'采样次数需为 1 到 32')
    if still and args.columns is not None:
        ensure(args.columns>0,'列数必须大于 0')
    dst=args.out.expanduser().absolute()
    ensure(dst.suffix.lower() in (('.jpg','.jpeg') if still else ('.mp4',)), '静帧请输出 .jpg，视频请输出 .mp4')
    ensure(not os.path.lexists(dst), '已存在同名文件，未覆盖。请另选输出路径。')
    ff,fp=tools()
    if still:
        at=[frames(t,fps) for t in args.at]
        ensure(1<=len(at)<=36 and all(t<total for t in at),'静帧需 1 至 36 个有效时间点，取整后须在最后一帧以内')
        cols=min(args.columns or math.ceil(math.sqrt(len(at))),len(at))
        grid=f'{cols}x{math.ceil(len(at)/cols)}'
        lens=['frames',*map(str,at)]
        edge=args.edge or (720 if len(at)==1 else 324)
        samples=args.samples or 4
        inputs=[]
        options=['-vf',f'tile={grid}:nb_frames={len(at)}:padding=2:color=0xf6f2e8',
                 '-frames:v','1','-q:v','1','-pix_fmt','yuvj444p']
        w,h=dimensions(shape,edge)
        ensure(max(w*cols,h*math.ceil(len(at)/cols))<16000,'拼图太大，请减小 --edge 或拆分批次')
    else:
        first=frames(args.start,fps)
        stop=total if args.seconds is None else first+frames(args.seconds,fps)
        ensure(0<=first<stop<=total,'导出区间超出时间线，请检查起点和时长')
        lens=['range',str(first),str(stop)]
        edge=args.edge or (360 if args.draft else 1080)
        samples=args.samples or (2 if args.draft else 8)
        w,h=dimensions(shape,edge)
        inputs,aopts,copyfrom=soundtrack(ff,fp,args,first,stop-first,fps)
        bitrate=max(8,round(38*(edge/1080)**1.55*(fps/30)**.38))
        scale=f'scale={w}:{h}:flags=lanczos:out_color_matrix=bt709,setsar=1,format=yuv420p'
        options=[*aopts,'-map_metadata','-1','-map_chapters','-1',
                 '-vf',scale,
                 '-colorspace','bt709','-color_primaries','bt709','-color_trc','bt709',
                 '-c:v','libx264','-threads','5','-preset','veryfast' if args.draft else 'slow',
                 '-crf','19' if args.draft else '17','-maxrate',f'{bitrate}M','-bufsize',f'{2*bitrate}M',
                 '-g',str(3*fps),'-metadata','title='+doc['title'],'-movflags','+faststart']
    rw,rh=dimensions(shape,edge if still or args.draft else min(2160,2*round(edge*2/3)))
    dst.parent.mkdir(parents=True,exist_ok=True)
    with tempfile.TemporaryDirectory(prefix='.paint-',dir=dst.parent) as tmp:
        work=Path(tmp)
        binary=build(root,work,doc)
        temp=work/('board.jpg' if still else 'master.mp4')
        encode=[ff,'-nostdin','-hide_banner','-v','error','-xerror','-f','rawvideo','-pix_fmt','bgra',
                '-s',f'{rw}x{rh}','-framerate',str(fps),'-i','pipe:',*inputs,'-map','0:v:0',*options,str(temp)]
        env=dict(os.environ,TMPDIR=tmp)
        with sp.Popen([str(binary),str(rw),str(rh),str(samples),*lens],cwd=root,env=env,stdout=sp.PIPE) as proc:
            try:
                sp.run(encode,stdin=proc.stdout,env=env,check=True)
            finally:
                proc.stdout.close()
            ensure(proc.wait()==0, '渲染器异常退出')
        ensure(temp.is_file() and temp.stat().st_size>0,'没有输出有效文件')
        if not still:
            verify(ff,fp,temp,(w,h,fps,stop-first,int(bool(inputs))),copyfrom)
            if not args.draft and not args.no_compare:
                try:
                    compare_samples(ff,binary,root,temp,env,rows,first,stop,fps,rw,rh,samples,scale)
                except (ValueError,OSError,sp.CalledProcessError) as exc:
                    # Decoding and integrity checks already passed. Keep the verified export.
                    print(f'抽样对照未完成，请人工复核画质。{exc}',file=sys.stderr)
        publish(temp,dst)
    print('已输出',dst,flush=True)

def main():
    cli=argparse.ArgumentParser(description='绘梦 · 线稿上色动画')
    sub=cli.add_subparsers(dest='cmd',required=True)
    sub.add_parser('doctor',help='检查编译、GPU 与编码工具')
    n=sub.add_parser('new',help='新建独立可修改工程')
    n.add_argument('project',type=Path)
    n.add_argument('--title')
    n.add_argument('--scenes',default='lanterns:8',help='场景名和可选秒数，如 meadow,sunflowers,ocean,planet。classic 重建精修版分镜，short 试拍 6 秒花田、海面和星球')
    n.add_argument('--aspect',choices=SHAPES,default='16:9')
    n.add_argument('--fps',type=int,choices=RATES,default=DEFAULT_FPS,help='新工程默认每秒 60 帧，可另选帧率')
    n.add_argument('--seed',type=int,default=83)
    n.add_argument('--palette',choices=LOOKS,default='original')
    check=sub.add_parser('check',help='检查已渲染的恒帧率视频')
    check.add_argument('file',type=Path)
    for cmd,helptext in [('plan','显示时间线'),('still','渲染一张静帧或拼图'),('render','渲染视频并校验')]:
        s=sub.add_parser(cmd,help=helptext)
        s.add_argument('project',type=Path)
        if cmd=='plan':
            continue
        s.add_argument('--out',required=True,type=Path)
        s.add_argument('--edge',type=int,help='输出短边像素数')
        s.add_argument('--samples',type=int,help='每帧采样次数')
        if cmd=='still':
            s.add_argument('--at',nargs='+',required=True,type=float,help='从整片开始的秒数列表')
            s.add_argument('--columns',type=int)
        else:
            s.add_argument('--draft',action='store_true',help='低成本样片')
            s.add_argument('--no-compare',action='store_true',help='跳过正式导出的 SSIM 抽样，保留整片解码和时码检查')
            s.add_argument('--start',type=float,default=0)
            s.add_argument('--seconds',type=float)
            s.add_argument('--audio',type=Path,help='本次指定的本地音频或视频')
            s.add_argument('--audio-offset',type=float,default=0,help='完整时间线从音轨何处开始（秒）')
            s.add_argument('--copy-audio',action='store_true',help='逐包复制匹配的 AAC 音轨')
    args=cli.parse_args()
    if args.cmd=='doctor':
        return doctor()
    if args.cmd=='new':
        args.project=args.project.expanduser()
        return new_project(args)
    if args.cmd=='check':
        return verify(*tools(),args.file.expanduser().resolve())
    args.project=args.project.expanduser()
    doc=json.loads((args.project/'分镜.json').read_text(encoding='utf-8'))
    if args.cmd=='plan':
        return show_plan(doc)
    return render(args,doc)

def interrupted(*_):
    raise KeyboardInterrupt

if __name__=='__main__':
    signal.signal(signal.SIGTERM,interrupted)
    try:
        main()
    except KeyboardInterrupt:
        sys.exit('已取消，本次临时目录已退出。')
    except (ValueError,OSError,sp.CalledProcessError,KeyError,TypeError,ArithmeticError) as e:
        sys.exit(f'绘梦无法继续。{e}')
