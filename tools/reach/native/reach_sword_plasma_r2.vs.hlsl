// SPDX-License-Identifier: GPL-3.0-or-later
#include "global_inc.hlsl"
#if USE_GPU_SKINNING
StructuredBuffer<float4> matrices : register(t11);
#endif
struct VS_IN {
 float4 position:POSITION; float2 texcoord:TEXCOORD0;
 float4 normal:NORMAL; float4 tangent:TANGENT; float4 color:COLOR0; float4 color2:COLOR1;
};
struct VS_OUT { float4 position:SV_Position; float2 uv:TEXCOORD0; float3 normal:TEXCOORD1; float3 eye:TEXCOORD2; };
void main(VS_IN vertex,out VS_OUT result) {
 float4 modelPosition=vertex.position;
 float3 modelNormal=vertex.normal.xyz*2.0-1.0;
#if USE_GPU_SKINNING
 float4 x=0,y=0,z=0;
 [unroll] for(int i=0;i<4;i++) {
  int joint=int(vertex.color[i]*255.1*3.0);
  x+=matrices[joint]*vertex.color2[i];
  y+=matrices[joint+1]*vertex.color2[i];
  z+=matrices[joint+2]*vertex.color2[i];
 }
 modelPosition=float4(dot(x,vertex.position),dot(y,vertex.position),dot(z,vertex.position),1);
 modelNormal=float3(dot(x.xyz,modelNormal),dot(y.xyz,modelNormal),dot(z.xyz,modelNormal));
#endif
 result.position=float4(dot(modelPosition,rpMVPmatrixX),dot(modelPosition,rpMVPmatrixY),dot(modelPosition,rpMVPmatrixZ),dot(modelPosition,rpMVPmatrixW));
 result.uv=vertex.texcoord;
 result.normal=normalize(modelNormal);
 result.eye=rpLocalViewOrigin.xyz-modelPosition.xyz;
}
