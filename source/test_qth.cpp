#include <cassert>
#include <cstring>
#include <iostream>
#include <fstream>
#include <sstream>
#include "priyom_qth.h"
#include "priyom_language.h"
#include "priyom_filter.h"
#include "priyom_links.h"
#include "priyom_flags.h"
using namespace priyom::qth;
static Entry data[1024];static int count=0;
static void check(const char*id,const char*country){const char*got=find(data,count,id);if(!got||std::strcmp(got,country)){std::cerr<<id<<": expected "<<country<<", got "<<(got?got:"missing")<<"\n";std::exit(1);}}
static void index(const char*html){parse_index(html,std::strlen(html),1,data,count,1024);}
static const char* expected[][2]={
{"E07","Russia"},{"E11","Poland"},{"S06","Russia"},{"S06c","Russia"},{"S11a","Poland"},
{"F01","Russia"},{"F03","Poland"},{"F06","Russia"},{"F06a","Russia"},{"F07","Russia"},{"P03","Poland"},{"P07","Russia"},{"XPA","Russia"},{"XPA2","Russia"},{"XPB","Russia"},
{"V07","Russia"},{"V13","Taiwan"},{"V28","North Korea"},{"V32","United States"},
{"M01","Russia"},{"M01a","Russia"},{"M12","Russia"},{"M14","Russia"},{"M23","France"},
{"F03f","Poland"},{"F03i","Poland"},{"F03j","Poland"},{"F03l","Poland"},{"P03e","Poland"},{"P03f","Poland"},{"P03g","Poland"},{"P03h","Poland"},{"P03i","Poland"},{"P03j","Poland"},{"P03k","Poland"},{"P03l","Poland"}
};
int main(int argc,char**argv){
 if(argc==2){
    std::string root=argv[1];
    for(const char* page:{"english","german","slavic","other","morse","digital","operators","variants"}){
      std::ifstream in(root+"/"+page+".html");if(!in){std::cerr<<"Missing live fixture "<<page<<"\n";return 2;}std::ostringstream o;o<<in.rdbuf();std::string h=o.str();
      if(!std::strcmp(page,"operators"))parse_operators(h.c_str(),h.size(),data,count,1024);
      else if(!std::strcmp(page,"variants"))parse_variants(h.c_str(),h.size(),data,count,1024);
      else parse_index(h.c_str(),h.size(),1,data,count,1024);
    }
    for(auto& e:expected)check(e[0],e[1]);
    std::cout<<"Live catalog audit: all "<<sizeof(expected)/sizeof(expected[0])<<" currently listed active IDs and digital variants match, "<<count<<" total catalog records.\n";return 0;
 }
 index("<table><tr><th>ID</th><th>Name</th><th>Country</th></tr><tr><td>E07</td><td>name</td><td>Russia</td></tr><tr><td>E11</td><td>x</td><td>Poland</td></tr><tr><td>S06</td><td>x</td><td rowspan='2'>Russia</td></tr><tr><td>S06c</td><td>x</td></tr><tr><td><a>S11a</a></td><td>x</td><td>Poland</td></tr></table>");
 index("<table><tr><th>ID</th><th>Country</th></tr><tr><td>F01</td><td>Russia</td></tr><tr><td>F03</td><td>Poland</td></tr><tr><td>F06</td><td>Russia</td></tr><tr><td>F06a</td><td>^</td></tr><tr><td>F07</td><td>Russia</td></tr><tr><td>P03</td><td>Poland</td></tr><tr><td>P07</td><td>Russia</td></tr><tr><td>XPA</td><td>Russia</td></tr><tr><td>XPA2</td><td>^</td></tr><tr><td>XPB</td><td>^</td></tr></table>");
 index("<table><tr><th>ID</th><th>Country</th></tr><tr><td>V07</td><td>Russia</td></tr><tr><td>V13</td><td>Taiwan</td></tr><tr><td>V28</td><td>North Korea</td></tr><tr><td>V32</td><td>United States*</td></tr><tr><td>M01</td><td>Russia</td></tr><tr><td>M01a</td><td>^</td></tr><tr><td>M12</td><td>^</td></tr><tr><td>M14</td><td>^</td></tr><tr><td>M23</td><td>France</td></tr><tr><td>G99</td><td>?</td></tr><tr><td>G98</td><td>^</td></tr></table>");
 const char* v="<table><tr><td>Location</td><td>Warsaw, Poland</td></tr></table><table><tr><th>Variant</th><th>Modulation</th></tr><tr><td>F03f</td></tr><tr><td>F03i</td></tr><tr><td>F03j</td></tr><tr><td>F03l</td></tr><tr><td>P03e</td></tr><tr><td>P03f</td></tr><tr><td>P03g</td></tr><tr><td>P03h</td></tr><tr><td>P03i</td></tr><tr><td>P03j</td></tr><tr><td>P03k</td></tr><tr><td>P03l</td></tr></table>";
 parse_variants(v,std::strlen(v),data,count,1024);
 for(auto&e:expected)check(e[0],e[1]);
 check("s11A","Poland");check("f06A","Russia");assert(!find(data,count,"G98"));assert(!find(data,count,"G99"));
 const char* op="<table><tr><th>Operator</th><th>Country</th><th>Active modes</th></tr><tr><td>test</td><td>Russia</td><td>S11a, XPB, XPH</td></tr></table>";
 parse_operators(op,std::strlen(op),data,count,1024);check("S11a","Poland");check("XPH","Russia");
 const char* ambiguous="<table><tr><td>Location</td><td>Russia or Poland</td></tr></table>";
 assert(!location_country(ambiguous,std::strlen(ambiguous)));
 assert(!std::strcmp(country_code("United Kingdom (?)"),"GB"));
 for(auto&e:expected)assert(priyom::flags::get(country_code(e[1])));
 for(int i=0;i<6;i++){priyom_language=i;assert(priyom::flags::get(priyom_language_flags[i]));assert(std::strlen(PRIYOM_SCHEDULE)>0);assert(std::strlen(priyom_display_country("Poland"))>0);}
 assert(priyom_system_language(0x0415)==5);assert(priyom_system_language(0x0419)==1);assert(priyom_system_language(0x0422)==2);assert(priyom_system_language(0x0411)==0);
 assert(priyom::filter_contains("Польша","ПОЛЬША"));
 assert(priyom::filter_contains("Україна","УКРАЇНА"));
 char url[256];assert(priyom::build_station_url("p03I",false,url,sizeof(url)));assert(std::strstr(url,"polish-11/digital-modes"));
 std::cout<<"QTH regression: 36 active IDs/variants, mixed case, rowspan, repeated country, operator precedence, unknown/ambiguous, all language flags and Unicode search passed.\n";
}
