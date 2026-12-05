    // Reach opt-in weapon projection / Soul Cube authored camera.
    // Separate from the firearm controller: no quick-action or ammo changes.
    if(owner!=NULL && owner->health>0 && !common->IsMultiplayer() &&
       spawnArgs.GetBool("reach_soulcube") && spawnArgs.GetBool("reach_camera_motion","1")) {
        SetTimeState cameraClock(timeGroup);
        ReachCamera::Motion target;
        const jointHandle_t camera=animator.GetJointHandle("camera_control");
        idVec3 localOrigin;idMat3 localAxis;
        if(camera!=INVALID_JOINT && animator.GetJointLocalTransform(camera,gameLocal.time,localOrigin,localAxis)) {
            const idAngles localAngles=localAxis.ToAngles();
            for(int i=0;i<3;++i) {
                target.p[i]=localOrigin[i]*.55f;
                target.a[i]=idMath::AngleNormalize180(localAngles[i])*.65f;
            }
        }
        const ReachCamera::Motion motion=reachCamera.Evaluate(gameLocal.time,target,0);
        for(int i=0;i<3;++i) {offset[i]=motion.p[i];angles[i]=motion.a[i];}
        if(g_debugWeapon.GetBool()) {
            const idAnimBlend* blend=animator.CurrentAnim(ANIMCHANNEL_ALL);
            gameLocal.Printf("[ReachSoulCubeCamera] t=%d anim=%s pos=%.4f %.4f %.4f ang=%.4f %.4f %.4f\n",
                gameLocal.time,blend!=NULL ? blend->AnimFullName() : "",offset.x,offset.y,offset.z,angles.pitch,angles.yaw,angles.roll);
        }
        return true;
    }
