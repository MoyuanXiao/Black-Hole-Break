#ifndef BLACKHOLE_GEODESIC_MOTION_H
#define BLACKHOLE_GEODESIC_MOTION_H

static const char kBlackHoleGeodesicMotion[] =
    "struct DiskLook {\n"
    "  float temp,incl,roll,inner,outer,opac,dopp,beam,gain,contr,wind,speed,expo; };\n"
    "DiskLook mixLook(DiskLook a,DiskLook b,float f) {\n"
    "  DiskLook o;\n"
    "  o.temp=lerp(a.temp,b.temp,f); o.incl=lerp(a.incl,b.incl,f);\n"
    "  o.roll=lerp(a.roll,b.roll,f); o.inner=lerp(a.inner,b.inner,f);\n"
    "  o.outer=lerp(a.outer,b.outer,f); o.opac=lerp(a.opac,b.opac,f);\n"
    "  o.dopp=lerp(a.dopp,b.dopp,f); o.beam=lerp(a.beam,b.beam,f);\n"
    "  o.gain=lerp(a.gain,b.gain,f); o.contr=lerp(a.contr,b.contr,f);\n"
    "  o.wind=lerp(a.wind,b.wind,f); o.speed=lerp(a.speed,b.speed,f);\n"
    "  o.expo=lerp(a.expo,b.expo,f); return o; }\n"
    "DiskLook getLook(float time) {\n"
    /* temp, inclination, roll, inner/outer, opacity, Doppler, beam,
     * gain, contrast, winding, speed and exposure. */
    "  DiskLook inferno={5500,1.50,.35,1.8,8.0,.90,.60,2.5,2.2,1.6,7,5,1.40};\n"
    "  DiskLook gargantua={4500,1.52,.10,2.2,7.0,.85,.35,2.0,1.4,.5,7,5,1.20};\n"
    "  DiskLook quasar={15000,1.30,.55,2.4,8.3,.35,1.0,4.0,1.2,1.3,8,5,.80};\n"
    "  DiskLook ember={6500,.30,0,3.0,7.8,.50,.80,2.5,1.0,1.1,7,5,1.0};\n"
    "  DiskLook L=mixLook(inferno,gargantua,smoothstep(6,10,time));\n"
    "  L=mixLook(L,quasar,smoothstep(14,18,time));\n"
    "  L=mixLook(L,ember,smoothstep(22,26,time));\n"
    "  L.roll+=.035*sin(time*.12+seed.x*TAU);\n"
    "  L.temp*=1+.025*sin(time*.13+seed.y*TAU); return L; }\n"
    "float2 holeCenter(float time) {\n"
    "  float2 phase=seed.xy*TAU;\n"
    "  float2 home=.5+float2(.13*sin(phase.x),.09*cos(phase.y));\n"
    "  float2 incoming=float2(seed.z>.5 ? .58 : -.58,seed.w>.5 ? .24 : -.24);\n"
    "  float travel=smoothstep(0,12,time);\n"
    "  float2 center=home+incoming*(1-travel);\n"
    /* A bounded, slowly emerging drift: no perpetual screen-wide oscillation. */
    "  float idle=max(time-12,0);\n"
    "  center+=.008*(1-exp(-idle*.12))*sin(float2(idle*.13,idle*.11)+phase);\n"
    "  return monitor.xy+center*monitor.zw; }\n"
    "float holeRadius(float time) {\n"
    "  float growth=smoothstep(0,9,time);\n"
    "  return lerp(.035,.20,growth)*(1+.012*sin(time*.45+seed.z*TAU)); }\n";

#endif /* BLACKHOLE_GEODESIC_MOTION_H */
