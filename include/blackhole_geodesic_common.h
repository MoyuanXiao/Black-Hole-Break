#ifndef BLACKHOLE_GEODESIC_COMMON_H
#define BLACKHOLE_GEODESIC_COMMON_H

/* Adapted from ghostty-blackhole-main (MIT); see THIRD_PARTY_NOTICES.md. */
static const char kBlackHoleGeodesicCommon[] =
    "Texture2D snapshot : register(t0);\n"
    "SamplerState linearClamp : register(s0);\n"
    "cbuffer BlackHole : register(b0) { float4 scene; float4 monitor; float4 seed; };\n"
    "struct Output { float4 position : SV_POSITION; float2 uv : TEXCOORD0; };\n"
    "Output VSMain(uint id : SV_VertexID) {\n"
    "  float2 p[3] = { float2(-1,-1), float2(-1,3), float2(3,-1) };\n"
    "  Output o; o.position=float4(p[id],0,1); o.uv=p[id]*float2(.5,-.5)+.5; return o; }\n"
    "static const float TAU=6.2831853;\n"
    "static const float B_CRIT=2.5980762;\n"
    "static const float LENS_DEPTH=13.0;\n"
    "float hash21(float2 p) {\n"
    "  p=frac(p*float2(234.34,435.345)); p+=dot(p,p+34.23); return frac(p.x*p.y); }\n"
    "float noiseWrap(float2 p,float period) {\n"
    "  float2 i=floor(p), f=frac(p); f=f*f*(3-2*f);\n"
    "  float y0=i.y-period*floor(i.y/period), y1=y0+1;\n"
    "  if(y1>=period) y1-=period;\n"
    "  float a=lerp(hash21(float2(i.x,y0)),hash21(float2(i.x+1,y0)),f.x);\n"
    "  float b=lerp(hash21(float2(i.x,y1)),hash21(float2(i.x+1,y1)),f.x);\n"
    "  return lerp(a,b,f.y); }\n"
    "float2 rotate2(float2 v,float a) {\n"
    "  float c=cos(a), s=sin(a); return float2(c*v.x-s*v.y,s*v.x+c*v.y); }\n"
    "float3 blackbody(float temperature) {\n"
    "  float t=clamp(temperature,1500,40000)/100;\n"
    "  float r=t<=66 ? 1 : saturate(1.292936*pow(max(t-60,1e-4),-.1332047));\n"
    "  float g=t<=66 ? saturate(.3900816*log(t)-.6318414) :\n"
    "    saturate(1.1298909*pow(max(t-60,1e-4),-.0755148));\n"
    "  float b=t>=66 ? 1 : (t<=19 ? 0 : saturate(.5432068*log(t-10)-1.1962540));\n"
    "  return float3(r,g,b); }\n"
    "float3 desktop(float2 pixel) {\n"
    "  pixel=clamp(pixel,monitor.xy+.5,monitor.xy+monitor.zw-.5);\n"
    "  return snapshot.SampleLevel(linearClamp,pixel/scene.yz,0).rgb; }\n"
    "float lensWindow(float radius,float holeRadius) {\n"
    "  float d=radius/max(7*holeRadius,1e-4); return exp(-d*d); }\n"
    "float localShade(float radius,float holeRadius,float growth) {\n"
    "  float d=radius/max(4.5*holeRadius,1e-4);\n"
    "  return 1-.18*exp(-d*d)*growth; }\n";

#endif /* BLACKHOLE_GEODESIC_COMMON_H */
