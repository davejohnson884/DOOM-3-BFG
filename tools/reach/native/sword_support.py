"""Energy Sword chainsaw replacement, sharing existing script and save interfaces."""
from pathlib import Path
def extend(changed,replace):
 f='neo/d3xp/Weapon.cpp';s=changed[f]
 s=replace(s,'#include "ReachQuickActions.h"','#include "ReachQuickActions.h"\n#include "ReachSwordPolicy.h"\nstatic void ReachSwordStopMotion(idPlayer* player);',f)
 anchor='void idWeapon::Clear()\n{\n';s=replace(s,anchor,anchor+'    if(spawnArgs.GetBool("reach_energy_sword") && spawnArgs.GetBool("_sword_moving")) ReachSwordStopMotion(owner);\n',f)
 for prefix in ['spawnArgs','args']:
  expr='idStr::Cmp( '+prefix+'.GetString( "model_view" ), "viewmodel_reach_m319" ) == 0'
  assert expr in s;s=s.replace(expr,'( '+expr+' || '+expr.replace('reach_m319','reach_energy_sword')+' )')
 anchor='\tassert( modelname );\n';s=replace(s,anchor,anchor+'    if(!common->IsMultiplayer() && spawnArgs.GetBool("reach_energy_sword") && idStr::Cmp(modelname,"viewmodel_reach_ar_present")==0) modelname="viewmodel_reach_energy_sword_present";\n',f)
 anchor='void idWeapon::PresentWeapon( bool showViewModel )\n{\n'
 methods=Path(__file__).with_name('SwordCombat.cpp').read_text()
 s=replace(s,anchor,methods+'\n'+anchor+'''    if(!common->IsMultiplayer() && owner!=NULL && weaponDef!=NULL &&
       idStr::Cmp(weaponDef->GetName(),"weapon_chainsaw")==0 &&
       weaponDef->dict.GetBool("reach_energy_sword") && !spawnArgs.GetBool("reach_energy_sword")) {
        GetWeaponDef("weapon_chainsaw",0);
        gameLocal.Printf("[ReachSword] legacy chainsaw upgraded\\n");
    }
''',f)
 s=replace(s,'\tUpdateScript();\n','\tUpdateScript();\n    ReachSwordUpdate(showViewModel);\n',f)
 anchor='void idWeapon::Event_AmmoInClip()\n{\n';s=replace(s,anchor,anchor+'    if(!common->IsMultiplayer() && spawnArgs.GetBool("reach_energy_sword")) {idThread::ReturnInt(1);return;}\n',f)
 anchor='void idWeapon::Event_CreateProjectile()\n{\n';s=replace(s,anchor,anchor+'    if(!common->IsMultiplayer() && spawnArgs.GetBool("reach_energy_sword")) {idThread::ReturnEntity(NULL);return;}\n',f)
 anchor='void idWeapon::Event_LaunchProjectiles( int num_projectiles, float spread, float fuseOffset, float launchPower, float dmgPower )\n{\n';s=replace(s,anchor,anchor+'    if(!common->IsMultiplayer() && spawnArgs.GetBool("reach_energy_sword")) {ReachSwordBeginAttack();return;}\n',f)
 anchor='void idWeapon::Event_Melee()\n{\n';s=replace(s,anchor,anchor+'    if(!common->IsMultiplayer() && spawnArgs.GetBool("reach_energy_sword") && !spawnArgs.GetBool("_sword_contact")) {idThread::ReturnInt(0);return;}\n',f)
 anchor='void idWeapon::Event_PlayAnim( int channel, const char* animname )\n{\n';s=replace(s,anchor,anchor+'''    if(!common->IsMultiplayer() && spawnArgs.GetBool("reach_energy_sword") && channel==ANIMCHANNEL_ALL &&
       (idStr::Cmp(animname,"fire")==0 || idStr::Cmp(animname,"melee")==0)) {
        if(idStr::Cmp(animname,"melee")==0) ReachSwordBeginAttack();
        if(spawnArgs.GetBool("_sword_playPending")) {
            animname=spawnArgs.GetBool("_sword_lunge") ? (owner!=NULL && !owner->GetPhysics()->HasGroundContacts() ? "lunge_air" : "lunge") : spawnArgs.GetInt("_sword_variant")==1 ? "slash_a" : "slash_b";
            spawnArgs.SetBool("_sword_playPending",false);
        } else animname="idle";
    }
''',f)
 anchor='\t\tidThread::ReturnInt( hit );\n';s=replace(s,anchor,'''        if(spawnArgs.GetBool("reach_energy_sword") && ent!=NULL) {
            spawnArgs.SetInt("_sword_impactTime",gameLocal.time);
            strikeSmokeStartTime=gameLocal.time;strikePos=tr.c.point;strikeAxis=-tr.endAxis;
        }
        if(spawnArgs.GetBool("reach_energy_sword") && g_debugWeapon.GetBool()) gameLocal.Printf("[ReachSword] result hit=%d entity=%s\\n",hit,ent!=NULL ? ent->GetEntityDefName() : "none");
'''+anchor,f)
 anchor='void idWeapon::Event_AnimDone( int channel, int blendFrames )\n{\n';s=replace(s,anchor,anchor+'''    if(!common->IsMultiplayer() && spawnArgs.GetBool("reach_energy_sword") && channel==ANIMCHANNEL_ALL && WEAPON_ATTACK) {
        const idAnimBlend* a=animator.CurrentAnim(channel);
        if(a!=NULL && (strstr(a->AnimFullName(),"raise")!=NULL || strstr(a->AnimFullName(),"ready")!=NULL) && a->AnimTime(gameLocal.time)>=500) {idThread::ReturnInt(1);return;}
    }
''',f)
 s=s.replace('const bool authored=fuelrod ||','const bool sword=spawnArgs.GetBool("reach_energy_sword");\n    const bool authored=sword || fuelrod ||')
 s=s.replace('if(fuelrod || needle || shotgunAction ||','if(sword || fuelrod || needle || shotgunAction ||')
 # Sword tracks are authored in final units, independent of firearm tuning.
 s=replace(s,'    ReachCamera::Motion target=ReachCamera::ScaleMotion(', '    if(sword) gain=1;\n    ReachCamera::Motion target=ReachCamera::ScaleMotion(',f)
 changed[f]=s
 f='neo/d3xp/Weapon.h';s=changed[f];s=replace(s,'\tvoid Event_ReachQuickAction();','\tvoid Event_ReachQuickAction();\n    void ReachSwordBeginAttack();\n    void ReachSwordUpdate(bool showViewModel);',f);changed[f]=s
 return changed
