// Reach opt-in weapon projection / discrete sword attacks on the shared controller.
static void ReachSwordStopMotion(idPlayer* player) {
    if(player==NULL) return;
    const idVec3 gravity=player->GetPhysics()->GetGravityNormal();
    const idVec3 velocity=player->GetPhysics()->GetLinearVelocity();
    idVec3 horizontal=velocity-gravity*(velocity*gravity);
    const float speed=horizontal.Length();
    if(speed>140) player->GetPhysics()->SetLinearVelocity(horizontal*(140/speed)+gravity*(velocity*gravity));
}
void idWeapon::ReachSwordBeginAttack() {
    if(owner==NULL || owner->health<=0 || common->IsMultiplayer() || gameLocal.inCinematic ||
       gameLocal.time<spawnArgs.GetInt("_sword_nextAttack")) return;
    // An early attack interrupts inspection; its existing contact timing stays responsive.
    const int activationStart=spawnArgs.GetInt("_sword_ignitionStart","-10000");
    if(spawnArgs.GetBool("_sword_ignitionInitial") && gameLocal.time-activationStart<800) {
        spawnArgs.SetInt("_sword_ignitionStart",gameLocal.time-1000);
        StartSoundShader(declManager->FindSound("reach_sword_activate"),SND_CHANNEL_WEAPON,0,false,NULL);
    }
    trace_t aim;
    gameLocal.clip.TracePoint(aim,playerViewOrigin,playerViewOrigin+playerViewAxis[0]*ReachSword::LungeRange,MASK_SHOT_RENDERMODEL,owner);
    idEntity* target=aim.fraction<1 ? gameLocal.GetTraceEntity(aim) : NULL;
    const bool hostile=target!=NULL && target->IsType(idAI::Type) && target->health>0 &&
        static_cast<idAI*>(target)->team!=owner->team;
    const bool lunge=ReachSword::CanLunge((aim.endpos-playerViewOrigin).Length(),hostile,aim.fraction<1);
    spawnArgs.Set("_sword_target",lunge ? target->name.c_str() : "");
    spawnArgs.SetInt("_sword_start",gameLocal.time);
    spawnArgs.SetInt("_sword_nextAttack",gameLocal.time+ReachSword::Cooldown);
    spawnArgs.SetBool("_sword_pending",true);spawnArgs.SetBool("_sword_contact",false);
    spawnArgs.SetBool("_sword_lunge",lunge);spawnArgs.SetBool("_sword_playPending",true);
    spawnArgs.SetInt("_sword_variant",spawnArgs.GetInt("_sword_variant")==1 ? 2 : 1);
    if(g_debugWeapon.GetBool()) gameLocal.Printf("[ReachSword] begin t=%d lunge=%d target=%s trace=%s distance=%.2f hostile=%d\n",gameLocal.time,lunge,spawnArgs.GetString("_sword_target"),target!=NULL ? target->GetEntityDefName() : "none",(aim.endpos-playerViewOrigin).Length(),hostile);
}

void idWeapon::ReachSwordUpdate(bool showViewModel) {
    if(!spawnArgs.GetBool("reach_energy_sword") || common->IsMultiplayer()) return;
    const idAnimBlend* blend=animator.CurrentAnim(ANIMCHANNEL_ALL);
    const char* anim=blend!=NULL ? blend->AnimFullName() : "";
    const float age=blend!=NULL ? blend->AnimTime(gameLocal.time)*.001f : 0;
    const bool lowering=strstr(anim,"putaway")!=NULL || strstr(anim,"put_away")!=NULL;
    const bool equipped=owner!=NULL && owner->health>0 && !IsHidden();
    const bool present=equipped && !gameLocal.inCinematic;
    // Remove the shared rifle's script-only anchor, leaving every source arm,
    // finger and hilt transform intact. Player.cpp applies this weapon's pose.
    const jointHandle_t root=animator.GetJointHandle("origin");
    if(root!=INVALID_JOINT) animator.ClearJoint(root);
    if(weaponDef!=NULL) spawnArgs.SetVector("reach_view_offset",weaponDef->dict.GetVector("reach_view_offset"));
    const float ignitionAge=MS2SEC(gameLocal.time-spawnArgs.GetInt("_sword_ignitionStart","-10000"));
    const bool initial=spawnArgs.GetBool("_sword_ignitionInitial");
    const float delay=initial ? .80f : .10f;
    const float duration=initial ? .40f : .28f;
    float power=equipped ? idMath::ClampFloat(0,1,(ignitionAge-delay)/duration) : 0;
    if(lowering) power*=idMath::ClampFloat(0,1,1-age/.23f);
    renderEntity.shaderParms[7]=power;
    renderEntity.shaderParms[8]=equipped ? idMath::ClampFloat(0,1,(ignitionAge-delay)/.07f) : 0;
    if(lowering) renderEntity.shaderParms[8]*=idMath::ClampFloat(0,1,1-age/.23f);
    renderEntity.shaderParms[9]=equipped ? 1 : 0;
    if(g_debugWeapon.GetBool() && ignitionAge>=0 && ignitionAge<1.35f && gameLocal.isNewFrame)
        gameLocal.Printf("[ReachSwordVisual] draw initial=%d age=%.3f extension=%.3f\n",initial,ignitionAge,power);
    renderEntity.shaderParms[11]=weaponDef!=NULL ? weaponDef->dict.GetFloat("reach_weapon_fov","60") : 60;
    if(worldModel.GetEntity()!=NULL) {
        worldModel.GetEntity()->GetRenderEntity()->shaderParms[7]=power;
        worldModel.GetEntity()->GetRenderEntity()->shaderParms[8]=renderEntity.shaderParms[8];
        worldModel.GetEntity()->GetRenderEntity()->shaderParms[9]=equipped ? 1 : 0;
        worldModel.GetEntity()->UpdateVisuals();
    }
    // Use the existing serialized and lifecycle-managed weapon-light slot.
    const float ignitionPulse=ignitionAge>=delay && ignitionAge<delay+.1f ? .22f*(1-(ignitionAge-delay)/.1f) : 0;
    const float lightPower=showViewModel && !pm_thirdPerson.GetBool() && present ? power*.65f+ignitionPulse : 0;
    const int impactAge=gameLocal.time-spawnArgs.GetInt("_sword_impactTime","-1000");
    const float impact=impactAge>=0 && impactAge<90 ? (1-impactAge/90.0f)*lightPower : 0;
    guiLight.noShadows=true;
    for(int i=0;i<3;++i) guiLight.lightRadius[i]=lightPower>0 ? 100 : 0;
    guiLight.shaderParms[SHADERPARM_RED]= .16f*lightPower+.16f*impact;
    guiLight.shaderParms[SHADERPARM_GREEN]= .32f*lightPower+.24f*impact;
    guiLight.shaderParms[SHADERPARM_BLUE]= .95f*lightPower+.3f*impact;
    guiLight.shaderParms[SHADERPARM_ALPHA]=1;
    if(lightPower<=0 && guiLightHandle!=-1) {gameRenderWorld->FreeLightDef(guiLightHandle);guiLightHandle=-1;}
    const bool swing=strstr(anim,"slash")!=NULL || strstr(anim,"lunge")!=NULL;
    if(!present || lowering || !swing || WEAPON_LOWERWEAPON) {
        if(spawnArgs.GetBool("_sword_moving")) ReachSwordStopMotion(owner);
        spawnArgs.SetBool("_sword_moving",false);
        spawnArgs.SetBool("_sword_pending",false);spawnArgs.Set("_sword_target","");return;
    }
    if(!spawnArgs.GetBool("_sword_pending")) return;
    const int elapsed=gameLocal.time-spawnArgs.GetInt("_sword_start");
    const bool lunge=spawnArgs.GetBool("_sword_lunge");bool close=!lunge;
    idEntity* target=gameLocal.FindEntity(spawnArgs.GetString("_sword_target"));
    if(lunge && target!=NULL && target->IsType(idAI::Type) && target->health>0) {
        const idVec3 center=target->GetPhysics()->GetAbsBounds().GetCenter();
        trace_t clear;gameLocal.clip.TracePoint(clear,playerViewOrigin,center,MASK_SHOT_RENDERMODEL,owner);
        const bool visible=gameLocal.GetTraceEntity(clear)==target || clear.fraction>=1;
        idVec3 delta=center-playerViewOrigin;
        // Collision remains owned by idPhysics_Player; only horizontal velocity
        // is requested. No teleport, vertical boost or through-wall target snap.
        delta-=owner->GetPhysics()->GetGravityNormal()*(delta*owner->GetPhysics()->GetGravityNormal());
        const float distance=delta.Normalize();close=distance<=ReachSword::Reach;
        if(ReachSword::MayMove(elapsed,true,visible) && !close) {
            idVec3 velocity=owner->GetPhysics()->GetLinearVelocity();
            const idVec3 gravity=owner->GetPhysics()->GetGravityNormal();
            velocity=delta*ReachSword::Speed(distance)+gravity*(velocity*gravity);
            owner->GetPhysics()->SetLinearVelocity(velocity);
            spawnArgs.SetBool("_sword_moving",true);
        } else if(spawnArgs.GetBool("_sword_moving")) {
            ReachSwordStopMotion(owner);spawnArgs.SetBool("_sword_moving",false);
        }
    }
    if(ReachSword::ContactDue(elapsed,lunge,close)) {
        // Commit before applying damage: saves and repeated view queries cannot
        // repeat a strike. The stock damage/powerup/boss rules still apply.
        spawnArgs.SetBool("_sword_pending",false);spawnArgs.SetBool("_sword_contact",true);
        if(spawnArgs.GetBool("_sword_moving")) ReachSwordStopMotion(owner);
        spawnArgs.SetBool("_sword_moving",false);
        Event_Melee();spawnArgs.SetBool("_sword_contact",false);
        if(g_debugWeapon.GetBool()) gameLocal.Printf("[ReachSword] contact t=%d age=%d\n",gameLocal.time,elapsed);
    }
}

// Emit after the current hand/hilt transforms and view origin have been updated.
// Keeping this out of the earlier gameplay update avoids a detached spark trail
// when the initial draw moves the hand rapidly across the screen.
void idWeapon::ReachSwordIgnitionEffects(bool showViewModel) {
    if(!spawnArgs.GetBool("reach_energy_sword") || common->IsMultiplayer() || owner==NULL) return;
    const bool initial=spawnArgs.GetBool("_sword_ignitionInitial");
    const bool present=owner->health>0 && !IsHidden() && !gameLocal.inCinematic;
    const float ignitionAge=MS2SEC(gameLocal.time-spawnArgs.GetInt("_sword_ignitionStart","-10000"));
    auto emitAtFlare=[&](const idDeclParticle* particle,int start,int side,float seed) {
        idVec3 flare;idMat3 hiltAxis;GetGlobalJointTransform(true,barrelJointView,flare,hiltAxis);
        // Owned fx_handleflare sockets relative to the existing fx_handle joint.
        flare+=hiltAxis*idVec3(-1.7948035f,0,side*6.0f);
        const idVec3 direction=hiltAxis[0]*.98480775f+hiltAxis[2]*(side*.17364818f);
        const idMat3 forward=direction.ToMat3();idMat3 flareAxis;
        flareAxis[0]=forward[1];flareAxis[1]=forward[2];flareAxis[2]=forward[0];
        const renderView_t* view=owner->GetRenderView();
        if(view!=NULL) {
            const float scale=ReachMuzzle::WorldSmokeScale(weaponDef->dict.GetFloat("reach_weapon_fov","60"),view->fov_y);
            const idVec3 delta=flare-playerViewOrigin;
            flare=playerViewOrigin+(delta*playerViewAxis[0])*playerViewAxis[0]+scale*((delta*playerViewAxis[1])*playerViewAxis[1]+(delta*playerViewAxis[2])*playerViewAxis[2]);
        }
        gameLocal.smokeParticles->EmitSmoke(particle,start,seed,flare,flareAxis,timeGroup);
    };
    // The exposed hilt sparks only once activation begins, with the plasma front.
    // The saved start timestamp also prevents retriggering this burst on load.
    if(initial && present && showViewModel && !pm_thirdPerson.GetBool() &&
       ignitionAge>=.80f && ignitionAge<1.05f && renderEntity.shaderParms[7]>.001f && gameLocal.isNewFrame) {
        int emit=spawnArgs.GetInt("_sword_ignitionEmit");
        if(emit==0) {
            emit=gameLocal.time;spawnArgs.SetInt("_sword_ignitionEmit",emit);
            if(g_debugWeapon.GetBool()) gameLocal.Printf("[ReachSwordIgnition] start age=%.3f extension=%.3f\n",ignitionAge,renderEntity.shaderParms[7]);
        }
        idVec3 origin;idMat3 axis;GetGlobalJointTransform(true,barrelJointView,origin,axis);
        // Particle cones use local Z; the source hilt marker points along X.
        const idMat3 handleAxis=axis;axis[0]=handleAxis[1];axis[1]=handleAxis[2];axis[2]=handleAxis[0];
        const renderView_t* view=owner->GetRenderView();
        if(view!=NULL) {
            const float scale=ReachMuzzle::WorldSmokeScale(weaponDef->dict.GetFloat("reach_weapon_fov","60"),view->fov_y);
            const idVec3 delta=origin-playerViewOrigin;
            origin=playerViewOrigin+(delta*playerViewAxis[0])*playerViewAxis[0]+
                scale*((delta*playerViewAxis[1])*playerViewAxis[1]+(delta*playerViewAxis[2])*playerViewAxis[2]);
        }
        const idDeclParticle* sparks=static_cast<const idDeclParticle*>(declManager->FindType(DECL_PARTICLE,"reach_sword_ignition.prt"));
        gameLocal.smokeParticles->EmitSmoke(sparks,emit,.37f,origin,axis,timeGroup);
        const idDeclParticle* flares=static_cast<const idDeclParticle*>(declManager->FindType(DECL_PARTICLE,"reach_sword_emitter_ignition.prt"));
        emitAtFlare(flares,emit,-1,.21f);emitAtFlare(flares,emit,1,.73f);
    }
    if(present && showViewModel && !pm_thirdPerson.GetBool() && renderEntity.shaderParms[7]>.99f && ignitionAge>1.25f && gameLocal.isNewFrame) {
        const idDeclParticle* motes=static_cast<const idDeclParticle*>(declManager->FindType(DECL_PARTICLE,"reach_sword_emitter_motes.prt"));
        const int base=spawnArgs.GetInt("_sword_ignitionStart")+1250;
        for(int i=0;i<2;++i) {
            const int elapsed=gameLocal.time-base-i*180,period=i==0 ? 910 : 1270;
            if(elapsed<0 || elapsed%period>=180) continue;
            const int cycle=elapsed/period;
            emitAtFlare(motes,base+i*180+cycle*period,i==0 ? -1 : 1,.13f+.01f*((cycle*17+i*31)%70));
        }
    }
}
