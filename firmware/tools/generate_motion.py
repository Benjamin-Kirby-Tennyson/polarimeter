"""V3.3 assumed-installed Python quantitative oracle; outputs small shared summaries."""
from dataclasses import replace,asdict
import itertools,json,math,sys
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from polarimeter_rotation import simulated_demo
from polarimeter_controller import SimulatedReference
from polarimeter_protocol import FrameDecoder,encode_frame

CASES=[dict(name='forward',direction=1),dict(name='reverse',direction=-1),
 dict(name='load',direction=1,load=.3),dict(name='saturation',direction=1,load=.75),
 dict(name='backlash',direction=1,backlash=1),dict(name='reverse-backlash',direction=-1,backlash=1),
 dict(name='noise',direction=1,noise=40),dict(name='stall',direction=1,stall=True),
 dict(name='stop',direction=1,action='STOP'),dict(name='reset',direction=1,action='HELLO'),
 dict(name='lease',direction=1,lease_loss=True),dict(name='feedback',direction=1,feedback_loss=True),
 dict(name='missed-tick',direction=1,missed=True),dict(name='overspeed',direction=1,overspeed=True)]


def run_case(case):
    ids=itertools.count(100);h,config,plan=simulated_demo(id_factory=lambda:f'{next(ids):032x}',direction=case['direction'])
    c=h.controller;h.plant.parameters=replace(h.plant.parameters,backlash_qwp_deg=case.get('backlash',0))
    parser=FrameDecoder(frame_timeout_s=.05,preserve_payload=True)
    rid=hb=0;now=0;terminal=None;done=None;initial_coast=None;coast=0
    speed_sum=speed_n=0;vmin=math.inf;vmax=-math.inf;max_duty=0;saturated=0;error=0;stop_angle=None
    checkpoints=[];faults=set();final_state=None
    def frame(kind,**extra):
        nonlocal rid,hb
        if kind=='HEARTBEAT':hb+=1;request=str(hb)
        else:rid+=1;request=str(rid)
        m=dict(v=1,mode='SIMULATED',type=kind,request_id=request,boot_id=c.boot_id,session_id=c.session_id)
        if kind=='HELLO':m.update(boot_id=None,session_id=None,host_nonce='4'*32)
        elif kind not in ('STOP','GET_STATUS'):m['not_after_us']=str(now+(200000 if kind=='HEARTBEAT' else 150000))
        if kind=='HEARTBEAT':m.update(heartbeat_seq=request,arm_generation=str(c.arm_generation))
        m.update(extra);return encode_frame(m)
    for index in range(11000):
        if case.get('missed') and now==1500000:now+=30000
        frames=[]
        if now==0:frames.append(frame('HELLO'))
        if now==25000:frames.append(frame('CONFIGURE',config_generation='0',config=config))
        if now==65000:frames.append(frame('GET_STATUS'))
        if now==70000:frames.append(frame('ARM',config_id=config['config_id'],challenge=c.challenge[0]))
        if now==75000:frames.append(frame('SCAN',arm_generation=str(c.arm_generation),**plan))
        if now==1500000 and case.get('action'):frames.append(frame(case['action']))
        if now%50000==0 and c.state in ('ARMED','RUNNING') and not(case.get('lease_loss') and now>=1500000):frames.append(frame('HEARTBEAT'))
        if now>=1000000:
            h.plant.load_duty=-case['direction']*case.get('load',0)
            h.plant.parameters=replace(h.plant.parameters,count_noise=case.get('noise',0))
            h.plant.stalled=case.get('stall',False)
        if now==1500000 and case.get('overspeed'):h.plant.gearbox_velocity_deg_s=-300
        events=[]
        for f in frames:
            for start in range(0,len(f),256):events.extend(parser.feed(f[start:start+256],now=now/1e6))
        try:
            r=h.step(now,events,encoder_valid=not(case.get('feedback_loss') and now>=1500000))
            if now==45000:c.establish_reference(SimulatedReference('6'*32,config['calibration_id'],0,0,-1))
        except ValueError:
            done=now;final_state=c.state;faults=set(c.faults)
            error=None if c.feedback is None or c.feedback.angle_deg is None else c.feedback.angle_deg-plan['end_deg']
            stop_angle=h.plant.qwp_mechanical_deg
            for _ in range(200):h.plant.step(.005,0)
            coast=h.plant.qwp_mechanical_deg-stop_angle
            break
        if r['terminal'] and r['terminal']['session_id']==c.session_id:terminal=r['terminal']['outcome']
        if c.state=='RUNNING' and c.feedback and c.feedback.angle_deg is not None:
            angle=c.feedback.angle_deg;v=c.feedback.velocity_deg_s
            if 200<=abs(angle)<=850:
                speed_sum+=v;speed_n+=1;vmin=min(vmin,v);vmax=max(vmax,v)
            max_duty=max(max_duty,abs(c.output.duty));saturated+=h.pi.saturated
        if now in (100000,500000,1000000,1500000,2000000,5000000,10000000):
            checkpoints.append(dict(time=now,angle=c.snapshot()['angle_deg'],velocity=None if c.feedback is None else c.feedback.velocity_deg_s,duty=c.output.duty,truth=h.plant.qwp_mechanical_deg,integral=h.pi.integral))
        if done is None and now>=75000 and c.state not in ('RUNNING','ARMED'):
            done=now;final_state=c.state;faults=set(c.faults);stop_angle=h.plant.qwp_mechanical_deg
            error=None if c.feedback is None or c.feedback.angle_deg is None else c.feedback.angle_deg-plan['end_deg']
        if done is not None and now-done>=1000000:
            coast=h.plant.qwp_mechanical_deg-stop_angle;break
        now+=5000
    return dict(name=case['name'],fixture=case,assumption='ASSUMED_INSTALLED_SIMULATION',design=asdict(h.design),
        plant=asdict(h.plant.parameters),config=config,plan=plan,phase=final_state,terminal=terminal,
        terminal_time_us=done,mean_speed=None if not speed_n else speed_sum/speed_n,
        speed_ripple=None if not speed_n else vmax-vmin,position_error=error,max_motor_duty=max_duty,
        saturated_cycles=saturated,coast_deg=coast,faults=sorted(faults),checkpoints=checkpoints)


def header(rows):
    lines=['#pragma once','namespace qwp {',
        'struct ExpectedCheckpoint {std::uint64_t time;double angle,velocity,duty,truth,integral;};',
        'struct ExpectedMotionCase {const char* name;int direction;double load,backlash;int noise;bool stall,lease_loss,feedback_loss,missed,overspeed;const char* action;const char* state;const char* terminal;std::uint64_t end_time;double mean_speed,ripple,position_error,max_duty,coast;unsigned saturated;const ExpectedCheckpoint* checkpoints;std::size_t checkpoint_count;const char* faults;};']
    value=lambda x:'NAN' if x is None else str(x)
    for i,r in enumerate(rows):
        lines.append(f'inline const ExpectedCheckpoint checkpoints_{i}[]={{')
        for c in r['checkpoints']:lines.append('{'+str(c['time'])+'ULL,'+','.join(value(c[k]) for k in ('angle','velocity','duty','truth','integral'))+'},')
        lines.append('};')
    lines.append('inline const ExpectedMotionCase motion_cases[]={')
    for i,r in enumerate(rows):
        c=r['fixture'];q=json.dumps
        values=[q(c['name']),str(c['direction']),str(c.get('load',0)),str(c.get('backlash',0)),str(c.get('noise',0))]+[str(c.get(k,False)).lower() for k in ('stall','lease_loss','feedback_loss','missed','overspeed')]+[q(c.get('action','')),q(r['phase'] or ''),q(r['terminal'] or ''),str(r['terminal_time_us'] or 0)+'ULL']
        values += [value(r[k]) for k in ('mean_speed','speed_ripple','position_error','max_motor_duty','coast_deg')]+[str(r['saturated_cycles']),f'checkpoints_{i}',f'sizeof(checkpoints_{i})/sizeof(ExpectedCheckpoint)',q('|'.join(r['faults']))]
        lines.append('{'+','.join(values)+'},')
    return '\n'.join(lines+['};','} // namespace qwp',''])

if __name__=='__main__':
    def normalized(value):
        # Numerical oracle summaries are rounded for ARM/x86 libm reproducibility;
        # native comparisons retain explicit count/step-based tolerances.
        if isinstance(value,float):return round(value,8)
        if isinstance(value,dict):return {k:normalized(v) for k,v in value.items()}
        if isinstance(value,list):return [normalized(v) for v in value]
        return value
    rows=normalized([run_case(c) for c in CASES])
    (ROOT/'firmware/shared/motion-fixtures.json').write_text(json.dumps(rows,indent=2,allow_nan=False)+'\n')
    (ROOT/'firmware/shared/motion-fixtures.hpp').write_text(header(rows))
    print(json.dumps([{k:r[k] for k in ('name','phase','terminal','terminal_time_us','mean_speed','speed_ripple','position_error','max_motor_duty','coast_deg')} for r in rows],indent=2))
