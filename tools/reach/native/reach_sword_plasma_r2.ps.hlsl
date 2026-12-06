// SPDX-License-Identifier: GPL-3.0-or-later
#include "global_inc.hlsl"
Texture2D BladeField:register(t0 VK_DESCRIPTOR_SET(1));
SamplerState BladeSampler:register(s0 VK_DESCRIPTOR_SET(2));
struct PS_IN {float4 position:SV_Position;float2 uv:TEXCOORD0;};
struct PS_OUT {float4 color:SV_Target0;};
float hash(float2 p){return frac(sin(dot(p,float2(127.1,311.7)))*43758.5453);}
float noise(float2 p){float2 i=floor(p),f=frac(p);f=f*f*(3-2*f);return lerp(lerp(hash(i),hash(i+float2(1,0)),f.x),lerp(hash(i+float2(0,1)),hash(i+1),f.x),f.y);}
float filament(float2 uv,float t,float seed) {
 float x=uv.x*15;
 float cell=floor(x),f=frac(x);
 float offset=lerp(hash(float2(cell,seed+floor(t*9))),hash(float2(cell+1,seed+floor(t*9))),f);
 float path=seed*.173+offset*.12+.025*sin(uv.x*37+t*2+seed);
 float d=abs(frac(uv.y-path+.5)-.5);
 float width=max(fwidth(uv.y)*.75,.0012);
 float energyLine=1-smoothstep(width,width*2.3,d);
 return energyLine*smoothstep(.02,.14,uv.x)*(1-.5*noise(float2(uv.x*11,t*6+seed)));
}
void main(PS_IN f,out PS_OUT result) {
 float extension=saturate(rpUser0.x),t=rpUser0.y,presence=saturate(rpUser0.z);
 // UV.x is actual longitudinal distance from the hilt. Unformed blade pixels
 // do not exist: this is a travelling ignition front, never a whole-mesh fade.
 clip(extension-.0001);clip(extension-f.uv.x);
 float4 field=BladeField.Sample(BladeSampler,f.uv);
 float fine=noise(f.uv*float2(34,18)+float2(-t*2,t*.7));
 float veil=noise(f.uv*float2(8,5)+float2(-t*.45,t*.21));
 float edge=field.r*(.83+.17*fine);
 float arcs=filament(f.uv,t,1)+filament(f.uv,t+.15,2)+filament(f.uv,t+.4,4);
 arcs*=.45+.55*noise(float2(f.uv.x*5,t*3));
 float active=1-step(.995,extension);
 float front=exp(-pow((extension-f.uv.x)/.018,2))*active;
 float body=(.028+.065*veil)*field.b;
 float3 color=float3(.055,.18,.65)*body*rpUser1.z+float3(.36,.67,1.0)*edge*rpUser1.x;
 color+=float3(.35,.63,1.0)*arcs*rpUser1.y+float3(.8,.88,1.0)*front*rpUser1.w;
 float2 veinUV=frac(f.uv*float2(1.15,1.0)+float2(t*.027,-t*.046));
 veinUV.y+=.012*sin(f.uv.x*23+t*1.7);
 float veins=BladeField.Sample(BladeSampler,veinUV).g*(.45+.55*veil);
 color+=float3(.38,.67,1.0)*veins*.8;
 float coverage=saturate(body*.12+edge*.22+arcs*.15+veins*.08+front*.24)*presence;
 // Premultiplied HDR energy: no opaque depth prepass, no solid white interior.
 result.color=float4(color*presence*rpUser2.xyz,coverage*rpUser2.w);
}
