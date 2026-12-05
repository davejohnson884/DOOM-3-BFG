#ifndef REACH_SWORD_POLICY_H
#define REACH_SWORD_POLICY_H
#include <cmath>
namespace ReachSword {
constexpr int Cooldown=1334;
constexpr int SlashContact=167;
constexpr int LungeContact=67;
constexpr int LungeEnd=340;
constexpr float Reach=80.0f;
constexpr float LungeRange=168.0f;
inline bool CanLunge(float distance,bool hostile,bool visible) {
    return std::isfinite(distance) && hostile && visible && distance>Reach && distance<=LungeRange;
}
inline float Speed(float remaining) {
    if(!std::isfinite(remaining) || remaining<=Reach-8) return 0;
    return remaining>140 ? 420.0f : remaining>110 ? 360.0f : 280.0f;
}
inline bool ContactDue(int age,bool lunge,bool close) {
    return age>=(lunge ? LungeContact : SlashContact) &&
        (!lunge || close || age>=LungeEnd);
}
inline bool MayMove(int age,bool alive,bool unobstructed) {
    return age>=0 && age<LungeEnd && alive && unobstructed;
}
}
#endif
