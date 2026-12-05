#include "SwordPolicy.h"
#include <cassert>
#include <limits>
int main() {
    using namespace ReachSword;
    assert(!CanLunge(70,true,true));assert(CanLunge(130,true,true));
    assert(!CanLunge(170,true,true));assert(!CanLunge(130,false,true));
    assert(!CanLunge(130,true,false));assert(!CanLunge(std::numeric_limits<float>::quiet_NaN(),true,true));
    assert(Speed(60)==0 && Speed(160)<=420 && Speed(90)<Speed(160));
    assert(!ContactDue(100,false,true));assert(ContactDue(SlashContact,false,true));
    assert(!ContactDue(100,true,false));assert(ContactDue(100,true,true));
    assert(ContactDue(LungeEnd,true,false));assert(!MayMove(LungeEnd,true,true));
    assert(!MayMove(0,false,true));assert(!MayMove(0,true,false));
    assert(Cooldown>1000 && Cooldown>LungeEnd);
}
