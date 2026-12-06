"""Reach Sword-only progressive ignition and skinned plasma surface program."""
from pathlib import Path
SHADERS=['reach_sword_plasma_r2.vs.hlsl','reach_sword_plasma_r2.ps.hlsl']

def extend(changed,replace):
 f='neo/renderer/RenderBackend.cpp';s=changed[f]
 anchor='                renderProgManager.BindProgram(surfaceProgram);\n'
 s=replace(s,anchor,'''                // Reach opt-in weapon projection / plasma stays attached to MD5 joints.
                if(!surf->space->isGuiSurface && !idStr::Icmpn(shader->GetName(),"reach/energy_sword/plasma_r2",sizeof("reach/energy_sword/plasma_r2")-1)) {
                    const bool skinned=surf->jointCache!=0;
                    idList<shaderMacro_t> macros={ {"USE_GPU_SKINNING",skinned ? "1" : "0"} };
                    const int vertex=renderProgManager.FindShader("reach_sword_plasma_r2",SHADER_STAGE_VERTEX,skinned ? "_skinned" : "_cpu",macros,false,LAYOUT_DRAW_VERT);
                    const int pixel=renderProgManager.FindShader("reach_sword_plasma_r2",SHADER_STAGE_FRAGMENT,"",{ {"USE_GPU_SKINNING","0"} },false,LAYOUT_DRAW_VERT);
                    surfaceProgram=renderProgManager.FindProgram("reach_sword_plasma_r2",vertex,pixel,skinned ? BINDING_LAYOUT_DEFAULT_SKINNED : BINDING_LAYOUT_DEFAULT);
                }
'''+anchor,f);changed[f]=s
 f='neo/shaders/shaders.cfg';s=changed[f]
 s+='\n// Reach opt-in weapon projection / length-revealed Sword plasma, CPU and GPU skinning.\n'
 s+='reach_sword_plasma_r2.vs.hlsl -T vs -D USE_GPU_SKINNING={0,1}\nreach_sword_plasma_r2.ps.hlsl -T ps -D USE_GPU_SKINNING=0\n'
 changed[f]=s
 f='neo/renderer/Image_load.cpp';s=changed[f]
 anchor='                    opts.gammaMips=false;\n                    opts.format=FMT_BC7;\n                }\n'
 s=replace(s,anchor,anchor+'''                if(!idStr::Icmpn(imgName.c_str(),"textures/reach/energy_sword/r2/",sizeof("textures/reach/energy_sword/r2/")-1)) {
                    opts.gammaMips=false;opts.format=FMT_BC7;
                }
''',f);changed[f]=s
 f='neo/d3xp/Player.cpp';s=changed[f]
 anchor='idStr::Cmp( reachMotionWeapon->spawnArgs.GetString( "model_view" ), "viewmodel_reach_m319" ) == 0'
 s=replace(s,anchor,'( '+anchor+' || idStr::Cmp( reachMotionWeapon->spawnArgs.GetString( "model_view" ), "viewmodel_reach_energy_sword" ) == 0 )',f);changed[f]=s
 f='neo/d3xp/Weapon.h';s=changed[f];s=replace(s,'    void ReachSwordUpdate(bool showViewModel);','    void ReachSwordUpdate(bool showViewModel);\n    void ReachSwordIgnitionEffects(bool showViewModel);',f);changed[f]=s
 f='neo/d3xp/Weapon.cpp';s=changed[f]
 anchor='void idWeapon::Event_PlayAnim( int channel, const char* animname )\n{\n'
 s=replace(s,anchor,anchor+'''    if(!common->IsMultiplayer() && spawnArgs.GetBool("reach_energy_sword") && channel==ANIMCHANNEL_ALL && idStr::Cmp(animname,"raise")==0) {
        // Always use the exposed-hilt draw and its matching ignition sequence.
        animname="raise_initial";
        spawnArgs.SetInt("_sword_ignitionStart",gameLocal.time);
        spawnArgs.SetBool("_sword_ignitionInitial",true);
        spawnArgs.SetInt("_sword_ignitionEmit",0);
    }
''',f);changed[f]=s
 s=changed['neo/d3xp/Weapon.cpp'];changed['neo/d3xp/Weapon.cpp']=replace(s,'\t// update animation\n\tUpdateAnimation();\n','\t// update animation\n\tUpdateAnimation();\n    ReachSwordIgnitionEffects(showViewModel);\n','neo/d3xp/Weapon.cpp')
 f='neo/d3xp/Weapon.cpp';s=changed[f]
 anchor='\t\tGetGlobalJointTransform( true, guiLightJointView, guiLight.origin, guiLight.axis );\n'
 s=replace(s,anchor,anchor+'''        if(spawnArgs.GetBool("reach_energy_sword")) {
            idVec3 hilt;idMat3 hiltAxis;GetGlobalJointTransform(true,barrelJointView,hilt,hiltAxis);
            guiLight.origin=hilt+(guiLight.origin-hilt)*(.12f+.53f*renderEntity.shaderParms[7]);
        }
''',f);changed[f]=s
 return changed

def install(root,source):
 for n in SHADERS:(Path(root)/'neo/shaders'/n).write_bytes((Path(source)/n).read_bytes())

