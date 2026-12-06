// SPDX-License-Identifier: GPL-3.0-or-later
// Source-derived cloud plasma, channel-masked hilt emission and blade electricity.
#include "global_inc.hlsl"
Texture2D PlasmaField:register(t0 VK_DESCRIPTOR_SET(1));
SamplerState PlasmaSampler:register(s0 VK_DESCRIPTOR_SET(2));
struct PS_IN {float4 position:SV_Position;float2 uv:TEXCOORD0;float3 normal:TEXCOORD1;float3 eye:TEXCOORD2;};
struct PS_OUT {float4 color:SV_Target0;};
float PlasmaHash(float2 p){return frac(sin(dot(p,float2(127.1,311.7)))*43758.5453);}
float PlasmaNoise(float2 p){float2 i=floor(p),f=frac(p);f=f*f*(3-2*f);return lerp(lerp(PlasmaHash(i),PlasmaHash(i+float2(1,0)),f.x),lerp(PlasmaHash(i+float2(0,1)),PlasmaHash(i+1),f.x),f.y);}
float2 FlowNoise(float2 uv,float t,float speed) {
 // U is hilt-to-tip distance: negative sampling time transports details upward.
 float2 a=frac(uv*float2(4,2)+float2(-t*speed,.07*sin(t*.43)));
 float2 b=frac(uv*float2(5.37,2.71)+float2(-t*speed*1.27,.12));
 return float2(PlasmaField.Sample(PlasmaSampler,a).b,PlasmaField.Sample(PlasmaSampler,b).a);
}
void main(PS_IN f,out PS_OUT result) {
 float extension=saturate(rpUser0.x),t=rpUser0.y,presence=saturate(rpUser0.z),mode=rpUser0.w;
 clip(presence-.001);
 float2 uv=f.uv;float4 field=PlasmaField.Sample(PlasmaSampler,uv);
 float speed=max(.02,rpUser3.x);float3 radiance=0;float opacity=0;
 if(mode>2.5 && mode<3.5) {
  // Original sword_illum RGB channel colours; source self_illum intensity = 10.
  float3 palette=field.r*float3(.180392,.341176,1)+field.g*float3(.121569,.396078,1)+field.b*float3(.121569,.149020,1);
  float mask=max(field.r,max(field.g,field.b));
  float turbulence=PlasmaField.Sample(PlasmaSampler,frac(uv*float2(3,2)+float2(-t*.28,0))).a;
  float breathing=.95+.05*sin(t*3.1+uv.x*5);float energy=saturate(rpUser2.w)*presence;
  radiance=palette*rpUser1.x*(.72+.48*turbulence)*breathing;
  radiance+=float3(.45,.65,1)*pow(mask,3)*pow(turbulence,5)*rpUser1.y;
  radiance*=energy;opacity=mask*.3*energy;
 } else if(mode>1.5 && mode<2.5) {
  // Soft, crossed patches follow the source fx_handleflare locations.
  float energy=saturate(rpUser2.w);clip(energy-.001);
  float2 q=(uv-float2(.18,.5))*float2(4,2.4);float2 n=FlowNoise(uv,t,speed);
  float radius=length(q),angle=atan2(q.y,q.x);
  float jagged=radius-.7-.11*(PlasmaNoise(float2(angle*4,t*5))-.5);
  float aa=max(fwidth(radius),.012);
  float corona=exp(-pow(jagged/(aa*1.6),2))*(.25+.75*pow(n.x,2));
  float wisp=pow(saturate(1-abs(n.x-n.y)*5),5)*exp(-radius*radius*1.6);
  float sheath=exp(-radius*radius*2)*(.2+.8*n.x*n.y);
  float longitudinal=smoothstep(0,.08,uv.x)*(1-smoothstep(.65,1,uv.x));
  radiance=(float3(.12,.26,.9)*sheath*.24+float3(.5,.72,1)*(corona*.35+wisp*.55))*rpUser1.x*longitudinal*energy;
  opacity=(sheath*.025+wisp*.05)*longitudinal*energy;
 } else if(mode>.5 && mode<1.5) {
  // A separate surface supplies fine bridges across the empty fork.
  clip(extension-.001);clip(extension-uv.x);clip(field.r-.01);
  float across=field.g,arcEnergy=0,arcHalo=0;
  [unroll] for(int k=0;k<3;k++) {
   float phase=frac(t*speed*.65+k*.337),center=.10+phase*.84;
   float2 boltNoise=FlowNoise(float2(across,uv.x*3+k*.19),t,speed);
   float bend=(boltNoise.x-boltNoise.y)*.014;
   float d=abs(uv.x-center-bend),width=max(fwidth(uv.x)*.65,.0007);
   float envelope=pow(sin(phase*3.14159265),.7);
   float active=exp(-pow(d/width,2))*envelope;
   arcEnergy+=active;arcHalo+=exp(-pow(d/(width*4),2))*envelope;
  }
  radiance=(float3(.5,.72,1)*arcEnergy+float3(.15,.25,.8)*arcHalo*.12)*rpUser1.x*field.r;
  opacity=saturate(arcEnergy*.12)*field.r;
 } else if(mode>3.5) {
  // Low-opacity silhouette sheath and a travelling ignition-front halo.
  clip(extension-.001);float u=lerp(-.04,1.04,uv.x);
  float formed=1-smoothstep(extension-.005,extension+.025,u);float2 n=FlowNoise(uv,t,speed);
  float aura=field.r*(.55+.45*n.x);
  float front=exp(-pow((u-extension)/.025,2))*(1-step(.995,extension))*field.g;
  radiance=(float3(.12,.3,1)*aura+float3(.55,.8,1)*front*.75)*rpUser1.x*formed;
  opacity=(aura*.015+front*.025)*formed;
 } else {
  clip(extension-.0001);clip(extension-uv.x);
  float2 n=FlowNoise(uv,t,speed);
  float flowing=pow(saturate(1-abs(n.x-n.y)*3.8),3);
  float fine=PlasmaNoise(uv*float2(47,23)+float2(-t*speed*11,0));
  float profile=field.r,rim=field.g;
  float grazing=pow(saturate(1-abs(dot(normalize(f.normal),normalize(f.eye)))),2);
  float density=saturate(profile*.9+.18+.22*n.x*n.y),root=smoothstep(.02,.65,uv.x);
  float3 plasmaColor=lerp(float3(.16,.19,.8),float3(.60,.85,1),saturate(root*.7+profile*.55));
  float bulk=(.16+profile*.88)*(.75+.5*n.x*n.y);
  radiance=plasmaColor*bulk*rpUser1.x;
  radiance+=float3(.55,.8,1)*(flowing*.5+.1*fine)*density*rpUser1.z;
  radiance+=float3(.58,.82,1)*rim*(.9+.2*fine+grazing*.3)*rpUser1.y;
  float front=exp(-pow((extension-uv.x)/.018,2))*(1-step(.995,extension));
  radiance+=float3(.8,.9,1)*front*2.5;
  opacity=saturate((.22+profile*.62+flowing*.14)*rpUser1.w+rim*.1);
 }
 result.color=float4(radiance*rpUser2.xyz,presence*opacity);
}
