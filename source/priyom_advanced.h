#pragma once
#include "priyom_filter.h"

namespace priyom {
struct ScheduleFilter {
    char station[24], country[48], mode[24];
    char low[16], high[16], from[8], to[8];
    double minKHz, maxKHz;
    int startMinute, endMinute;

    bool timed() const { return *from || *to; }
    bool active() const { return *station || *country || *mode || *low || *high || timed(); }

    static bool number(const char* p,double& value){
        value=0;
        return !*p || (filter_parse_number(p,value) && !*p);
    }
    static bool clock(const char* p,int& value,int fallback){
        value=fallback;
        return !*p || (filter_clock(p,value) && !*p);
    }
    bool validate(){
        return number(low,minKHz) && number(high,maxKHz)
            && (!*low || !*high || minKHz<=maxKHz)
            && clock(from,startMinute,0) && clock(to,endMinute,1439);
    }
    bool matches(const Event& e,const char* qth,int minute) const {
        if((*station && !eq(station,e.station)) || (*mode && !eq(mode,e.mode))
            || (*country && !eq(country,qth)))return false;
        if(*low || *high){
            if(e.search || e.hz<=0)return false;
            if((*low && e.hz+0.5<minKHz*1000) || (*high && e.hz-0.5>maxKHz*1000))return false;
        }
        if(!timed())return true;
        return startMinute<=endMinute ? minute>=startMinute && minute<=endMinute
                                     : minute>=startMinute || minute<=endMinute;
    }
};
}
