#ifndef BLACKHOLE_GEODESIC_MAIN_H
#define BLACKHOLE_GEODESIC_MAIN_H

static const char kBlackHoleGeodesicMain[] =
    "float4 PSMain(Output input) : SV_TARGET {\n"
    "  float time=scene.x, progress=saturate(scene.w);\n"
    "  float2 pixel=monitor.xy+input.uv*monitor.zw;\n"
    "  float3 original=desktop(pixel);\n"
    "  float fade=smoothstep(0,.10,progress)*(1-smoothstep(.90,1,progress));\n"
    "  if(fade<=0) return float4(original,1);\n"
    "  float growth=smoothstep(0,9,time), scale=min(monitor.z,monitor.w);\n"
    "  float2 center=holeCenter(time);\n"
    "  float2 p=(pixel-center)/scale;\n"
    "  DiskLook L=getLook(time);\n"
    "  float3 color=traceHole(p,scale,center,holeRadius(time),time,growth,L);\n"
    "  return float4(lerp(original,saturate(color),fade),1); }\n";

#endif /* BLACKHOLE_GEODESIC_MAIN_H */
