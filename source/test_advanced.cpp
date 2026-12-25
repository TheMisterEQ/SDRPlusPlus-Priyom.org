#include "priyom_advanced.h"
#include <cassert>
using namespace priyom;
int main(){
    Event e={0,10446500,"M12","CW",{},false};
    ScheduleFilter f={};
    assert(!f.active() && f.matches(e,nullptr,600));
    cp(f.station,24,"M12"); cp(f.country,48,"Russia"); cp(f.mode,24,"CW");
    cp(f.low,16,"10446.5"); cp(f.high,16,"10446.5");
    cp(f.from,8,"23:30"); cp(f.to,8,"01:00");
    assert(f.validate() && f.matches(e,"Russia",1410) && f.matches(e,"Russia",60));
    assert(!f.matches(e,"Russia",61) && !f.matches(e,nullptr,0));
    assert(!f.matches(e,"Poland",0));
    cp(e.station,24,"M12a"); assert(!f.matches(e,"Russia",0)); cp(e.station,24,"M12");
    cp(e.mode,24,"USB"); assert(!f.matches(e,"Russia",0)); cp(e.mode,24,"CW");
    e.search=true; assert(!f.matches(e,"Russia",0)); e.search=false;
    cp(f.high,16,"9000"); assert(!f.validate());
    f.high[0]=0; f.to[0]=0; assert(f.validate() && !f.matches(e,"Russia",0));
    cp(f.from,8,"24:00"); assert(!f.validate());
    f.from[0]=0; cp(f.low,16,"invalid"); assert(!f.validate());
}
