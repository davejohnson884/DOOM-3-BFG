"""Upgrade legacy held Soul Cube saves through the existing weapon constructor."""
def extend(changed,replace):
 f='neo/d3xp/Weapon.cpp';s=changed[f]
 anchor='void idWeapon::PresentWeapon( bool showViewModel )\n{\n'
 s=replace(s,anchor,anchor+'''    // Reach opt-in weapon projection / Soul Cube legacy presentation upgrade.
    // Legacy modelDef and its 60-joint clips remain available during Restore.
    // Upgrade after all entities exist; soul reserve and projectile logic stay native.
    if(!common->IsMultiplayer() && owner!=NULL && weaponDef!=NULL &&
       idStr::Cmp(weaponDef->GetName(),"weapon_soulcube")==0 &&
       weaponDef->dict.GetBool("reach_soulcube") && !spawnArgs.GetBool("reach_soulcube")) {
        const int loaded=ammoClip.Get();GetWeaponDef("weapon_soulcube",loaded);
        gameLocal.Printf("[ReachSoulCube] legacy held model refreshed; souls=%d\\n",owner->inventory.GetInventoryAmmoForType(ammoType));
    }
''',f);changed[f]=s
 anchor='    offset.Zero();angles.Zero();\n'
 camera=(__import__('pathlib').Path(__file__).with_name('SoulCubeCamera.cpp')).read_text()
 s=replace(s,anchor,anchor+camera,f);changed[f]=s
 return changed
