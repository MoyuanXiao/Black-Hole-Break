#ifndef BLACKHOLE_GEODESIC_DISK_H
#define BLACKHOLE_GEODESIC_DISK_H

static const char kBlackHoleGeodesicDisk[] =
    /* One physical disk-plane crossing, including higher-order ray crossings. */
    "void accumulateDisk(float3 xc,float3 ray,float3 normal,float3 axis,\n"
    "    float time,DiskLook L,inout float3 emission,inout float trans) {\n"
    "  float rin=max(L.inner,1.6), rout=max(L.outer,rin+.5);\n"
    "  float rc=length(xc);\n"
    "  if(rc<=rin || rc>=rout) return;\n"
    "  float band=smoothstep(rin,rin*1.25,rc)*(1-smoothstep(rout*.70,rout,rc));\n"
    "  float phi=atan2(dot(xc,axis),xc.x), turns=phi/TAU;\n"
    "  float ratio=rin/rc;\n"
    "  float kep=pow(ratio,1.5);\n"
    "  float gloc=sqrt(max(1-1.5/rc,.02));\n"
    "  float direction=L.speed<0 ? -1 : 1;\n"
    "  float swirl=rc*L.wind*.12-time*kep*abs(L.speed)*gloc*direction;\n"
    "  float streaks=noiseWrap(float2(rc*2.8,turns*19+swirl*3),19)*.65+\n"
    "    noiseWrap(float2(rc,turns*9+swirl*1.5+7),9)*.35;\n"
    "  streaks=.35+L.contr*streaks*streaks;\n"
    "  float3 gasdir=normalize(cross(normal,xc))*direction;\n"
    "  float beta=clamp(rsqrt(max(2*(rc-1),.2)),0,.99);\n"
    "  float g=gloc/max(1+beta*dot(gasdir,normalize(ray)),.05);\n"
    "  g=lerp(1,g,L.dopp);\n"
    "  float xpr=max(1-sqrt(ratio),0);\n"
    "  float tprof=pow(ratio,.75)*pow(xpr,.25)/.488;\n"
    "  float3 light=blackbody(L.temp*tprof*g);\n"
    "  float density=band*streaks;\n"
    "  emission+=trans*light*(L.gain*2.2*density*tprof*tprof*pow(g,L.beam));\n"
    "  trans*=1-clamp(L.opac*density,0,1); }\n";

#endif /* BLACKHOLE_GEODESIC_DISK_H */
