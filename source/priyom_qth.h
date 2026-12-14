// Country catalog from Priyom's own /number-stations/{category} HTML tables.
// Unknown countries remain unknown; never infer country from language or prefix.
// SPDX-License-Identifier: MIT
#ifndef PRIYOM_QTH_H
#define PRIYOM_QTH_H
namespace priyom { namespace qth {
struct Entry {char station[24];char country[48];};
static bool white(char c){return c==' '||c=='\t'||c=='\r'||c=='\n';}
static char lower(char c){return c>='A'&&c<='Z'?c+('a'-'A'):c;}
static bool equals(const char*a,const char*b){if(!a||!b)return false;while(*a&&*b&&lower(*a)==lower(*b)){++a;++b;}return !*a&&!*b;}
static bool tag_match(const char*p,const char*end,const char*tag){
    if(p>=end||*p!='<')return false;++p;
    while(*tag&&p<end){if(lower(*p)!=*tag)return false;++p;++tag;}
    if(*tag)return false;
    return p<end&&(white(*p)||*p=='>'||*p=='/');
}
static const char*seek_tag(const char*p,const char*end,const char*tag){
    for(;p<end;p++)if(*p=='<'&&tag_match(p,end,tag))return p;
    return end;
}
static const char*after_tag(const char*p,const char*end){while(p<end&&*p!='>')++p;return p<end?p+1:end;}
static bool alpha(char c){return (c>='A'&&c<='Z')||(c>='a'&&c<='z');}
static bool digit(char c){return c>='0'&&c<='9';}
static void strip_cell(const char*start,const char*end,char*out,unsigned cap){
    unsigned n=0;bool pending=false;
    for(const char*p=start;p<end&&n+1<cap;){
        if(*p=='<'){p=after_tag(p,end);pending=n>0;continue;}
        if(*p=='&'){
            if(end-p>=6&&p[1]=='n'&&p[2]=='b'&&p[3]=='s'&&p[4]=='p'&&p[5]==';'){p+=6;pending=n>0;continue;}
            if(end-p>=5&&p[1]=='a'&&p[2]=='m'&&p[3]=='p'&&p[4]==';')p+=5;
            else if(end-p>=4&&p[1]=='#'){
                const char*q=p+2;int v=0;while(q<end&&digit(*q)){v=v*10+*q++-'0';if(v>255)break;}
                if(q<end&&*q==';'&&v>=32&&v<=127){p=q+1;if(pending&&n+1<cap){out[n++]=' ';pending=false;}out[n++]=(char)v;continue;}
                ++p;continue;
            }else {++p;continue;}
            if(pending&&n+1<cap){out[n++]=' ';pending=false;}out[n++]='&';continue;
        }
        char c=*p++;
        if(white(c)){pending=n>0;continue;}
        if(pending&&n+1<cap){out[n++]=' ';pending=false;}
        out[n++]=c;
    }
    while(n&&out[n-1]==' ')--n;
    out[n]=0;
}
static bool station_id(const char*s){
    int n=0;bool number=false;
    for(;*s;s++,n++){if(n>=20||(!n&&!alpha(*s))||!((alpha(*s))||digit(*s)))return false;if(digit(*s))number=true;}
    // Digital modes XPA/XPB/XP do not contain digits but are valid IDs.
    return (n>=2&&number)||(n>=2&&n<=4&&lower(s[-n])=='x');
}
static bool valid_country(const char*country){
    // Priyom tables sometimes omit a Country cell entirely: then the HTML
    // next cell contains counterpart station IDs, NOT a country. Reject those.
    unsigned letters=0;bool has_lowercase=false;
    if(!country||!country[0])return false;
    for(const char*p=country;*p;p++){
        const char ch=*p;
        if(digit(ch)||ch==','||ch=='/'||ch==';'||ch=='<'||ch=='>')return false;
        if(alpha(ch)){++letters;if(ch>='a'&&ch<='z')has_lowercase=true;}
        else if(!white(ch)&&ch!='-'&&ch!='\''&&ch!='('&&ch!=')'&&ch!='?'&&ch!='*')return false;
    }
    return letters>=3 && has_lowercase && !equals(country,"Unknown")&&!equals(country,"N/A");
}
static void set(Entry*out,int&count,int cap,const char*station,const char*country){
    if(!station_id(station)||!country[0])return;
    char clean[48];int n=0;
    for(;country[n]&&n<46;n++)clean[n]=country[n];clean[n]=0;
    while(n&&(clean[n-1]=='*'||white(clean[n-1])))clean[--n]=0;
    if(!n||n>=46||!valid_country(clean))return;
    for(int i=0;i<count;i++)if(equals(out[i].station,station)){
        // Last nonempty value wins only if it is supplied by Priyom.
        for(int j=0;j<=n;j++)out[i].country[j]=clean[j];return;
    }
    if(count>=cap)return;
    unsigned j=0;for(;station[j]&&j<23;j++)out[count].station[j]=(station[j]>='a'&&station[j]<='z')?station[j]-32:station[j];out[count].station[j]=0;
    for(j=0;clean[j]&&j<47;j++)out[count].country[j]=clean[j];out[count].country[j]=0;
    ++count;
}
static bool starts_cell(const char*p,const char*end){return tag_match(p,end,"td")||tag_match(p,end,"th");}
// Small bounded HTML row decoder; honors both rowspan and colspan.
static void copy_text(char*out,unsigned cap,const char*s){unsigned i=0;for(;s&&s[i]&&i+1<cap;i++)out[i]=s[i];out[i]=0;}
static int attr_number(const char*p,const char*end,const char*name){
    for(;p<end;p++){
        if(!white(*p))continue;
        const char*a=p+1,*b=name;while(a<end&&*b&&lower(*a)==*b){++a;++b;}
        if(*b)continue;while(a<end&&white(*a))++a;if(a==end||*a++!='=')continue;
        while(a<end&&white(*a))++a;if(a<end&&(*a=='"'||*a=='\''))++a;
        int n=0;while(a<end&&digit(*a)&&n<64)n=n*10+*a++-'0';
        return n>0&&n<=64?n:1;
    }return 1;
}
struct Row {char cell[8][256];bool present[8];};
struct Span {char cell[256];int left;};
struct TableReader{
    Span span[8];
    const char*p,*end;
    void init(const char*start,const char*finish){p=start;end=finish;for(int i=0;i<8;i++)span[i].left=0;}
    bool next(Row&r){
        const char*row=seek_tag(p,end,"tr");if(row==end)return false;
        const char*cell=after_tag(row,end);const char*rowend=seek_tag(cell,end,"/tr");if(rowend==end)return false;
        p=after_tag(rowend,end);
        for(int i=0;i<8;i++){r.present[i]=span[i].left>0;r.cell[i][0]=0;if(r.present[i]){copy_text(r.cell[i],256,span[i].cell);--span[i].left;}}
        int col=0;
        while(cell<rowend){
            while(cell<rowend&&(*cell!='<'||!starts_cell(cell,rowend)))++cell;
            if(cell>=rowend)break;
            const char*body=after_tag(cell,rowend);const char*close=seek_tag(body,rowend,"/td");
            const char*th=seek_tag(body,rowend,"/th");if(th<close)close=th;
            if(close>=rowend)break;
            while(col<8&&r.present[col])++col;
            if(col>=8)break;
            int rs=attr_number(cell,body,"rowspan"),cs=attr_number(cell,body,"colspan");
            char value[256]={0};strip_cell(body,close,value,sizeof(value));
            for(int j=0;j<cs&&col+j<8;j++){
                int k=col+j;r.present[k]=true;copy_text(r.cell[k],256,value);
                if(rs>1){span[k].left=rs-1;copy_text(span[k].cell,256,value);}
            }
            col+=cs;cell=after_tag(close,rowend);
        }return true;
    }
};
static const char*find(const Entry*entries,int count,const char*station){
    for(int i=0;i<count;i++)if(equals(entries[i].station,station))return entries[i].country;
    return 0;
}
static void add_modes(Entry*out,int&count,int cap,const char*list,const char*country,bool overwrite=false){
    for(const char*p=list;*p;){
        while(*p&&!alpha(*p))++p;if(!*p)break;
        char token[24]={0};int n=0;
        while((alpha(*p)||digit(*p))&&n<23)token[n++]=*p++;
        bool overflow=alpha(*p)||digit(*p);
        while(alpha(*p)||digit(*p))++p;
        if(!overflow&&station_id(token)&&(overwrite||!find(out,count,token)))set(out,count,cap,token,country);
    }
}
static int parse_catalog(const char*html,unsigned length,Entry*out,int&count,int cap,bool operators){
    if(!html||!out||length>2*1024*1024)return 0;
    const char*end=html+length,*table=html;int before=count;
    // The parser runs exclusively on the network worker (or single-threaded tests).
    static TableReader reader;static Row r;
    while((table=seek_tag(table,end,"table"))<end){
        const char*start=after_tag(table,end),*finish=seek_tag(start,end,"/table");
        if(finish==end)break;
        reader.init(start,finish);int ci=-1;char previous[256]={0};
        while(reader.next(r)){
            if(equals(r.cell[0],operators?"Operator":"ID")){
                ci=-1;previous[0]=0;
                for(int i=1;i<8;i++)if(equals(r.cell[i],"Country")){ci=i;break;}
                continue;
            }
            if(ci<1||!r.present[ci])continue;
            const char*country=r.cell[ci];
            if(equals(country,"^"))country=previous;
            else copy_text(previous,sizeof(previous),country);
            if(!valid_country(country))continue;
            if(!operators){
                if(station_id(r.cell[0]))set(out,count,cap,r.cell[0],country);
                // Only parse grouped IDs when explicitly separated by / or comma.
                else {bool group=false;for(const char*p=r.cell[0];*p;p++)if(*p==','||*p=='/')group=true;
                    if(group)add_modes(out,count,cap,r.cell[0],country,true);}
            }else for(int i=ci+1;i<8;i++)if(r.present[i])add_modes(out,count,cap,r.cell[i],country);
        }
        table=after_tag(finish,end);
    }return count-before;
}
static int parse_index(const char*html,unsigned length,int,Entry*out,int&count,int cap){return parse_catalog(html,length,out,count,cap,false);}
static int parse_operators(const char*html,unsigned length,Entry*out,int&count,int cap){return parse_catalog(html,length,out,count,cap,true);}
// The ISO code is only for flag display. Country text ALWAYS comes from Priyom.
struct Code {const char*country;const char*iso;};
static const Code countries[]={
        {"Poland","PL"},{"Russia","RU"},{"Ukraine","UA"},{"United States","US"},
        {"United Kingdom(?)","GB"},{"Czechia","CZ"},
        {"United Kingdom","GB"},{"Germany","DE"},{"Austria","AT"},{"Romania","RO"},
        {"Taiwan","TW"},{"China","CN"},{"North Korea","KP"},{"South Korea","KR"},
        {"Vietnam","VN"},{"Egypt","EG"},{"Cuba","CU"},{"Israel","IL"},
        {"Bulgaria","BG"},{"Sweden","SE"},{"France","FR"},{"Spain","ES"},
        {"Italy","IT"},{"Belarus","BY"},{"Serbia","RS"},{"Czech Republic","CZ"},
        {"Moldova","MD"},{"Hungary","HU"},{"Australia","AU"},{"Canada","CA"},
        {"Iran","IR"},{"India","IN"},{"Turkey","TR"},{"Japan","JP"},
        {"Slovakia","SK"},{"Lithuania","LT"},{"Latvia","LV"},{"Estonia","EE"},{"Belgium","BE"},{"Switzerland","CH"},{"Colombia","CO"},{"Denmark","DK"},{"Finland","FI"},{"Greece","GR"},{"Croatia","HR"},{"Indonesia","ID"},{"Ireland","IE"},{"Luxembourg","LU"},{"Netherlands","NL"},{"Norway","NO"},{"Slovenia","SI"},{"Thailand","TH"},{"Portugal","PT"},{"Mexico","MX"},{"Brazil","BR"},{"Argentina","AR"},{"South Africa","ZA"},{"Pakistan","PK"},{"Philippines","PH"}
    };
static bool country_equal(const char*a,const char*b){
    if(!a||!b)return false;while(*a&&*b&&lower(*a)==lower(*b)){++a;++b;}
    if(*b)return false;
    while(white(*a))++a;
    return !*a||equals(a,"(?)")||equals(a,"?");
}
static const char*country_code(const char*country){
    for(const Code& c:countries)if(country_equal(country,c.country))return c.iso;
    return 0;
}
// Accept a station detail Location only if it explicitly names a single country.
// Match words, not substrings; multiple distinct countries remain ambiguous.
static bool word_match(const char*text,const char*word){
    for(const char*p=text;*p;p++){
        if(p!=text&&alpha(p[-1]))continue;
        const char*a=p,*b=word;while(*a&&*b&&lower(*a)==lower(*b)){++a;++b;}
        if(!*b&&!alpha(*a))return true;
    }return false;
}
static const char*location_country(const char*html,unsigned len){
    if(!html||len>2*1024*1024)return 0;
    const char*end=html+len,*table=html;static TableReader reader;static Row r;
    while((table=seek_tag(table,end,"table"))<end){
        const char*start=after_tag(table,end),*finish=seek_tag(start,end,"/table");if(finish==end)break;
        reader.init(start,finish);
        while(reader.next(r)){
            if(!equals(r.cell[0],"Location")&&!equals(r.cell[0],"Country"))continue;
            const char*chosen=0,*iso=0;
            for(const Code&c:countries)if(word_match(r.cell[1],c.country)){
                if(iso&&!equals(iso,c.iso))return 0;
                if(!chosen){chosen=c.country;iso=c.iso;}
            }
            return chosen;
        }
        table=after_tag(finish,end);
    }return 0;
}
static void parse_variants(const char*html,unsigned len,Entry*out,int&count,int cap){
    const char*country=location_country(html,len);if(!country)return;
    const char*end=html+len,*table=html;static TableReader reader;static Row r;
    while((table=seek_tag(table,end,"table"))<end){
        const char*start=after_tag(table,end),*finish=seek_tag(start,end,"/table");if(finish==end)break;
        reader.init(start,finish);bool variants=false;
        while(reader.next(r)){
            if(equals(r.cell[0],"Variant")){variants=true;continue;}
            if(variants&&station_id(r.cell[0])&&!find(out,count,r.cell[0]))set(out,count,cap,r.cell[0],country);
        }table=after_tag(finish,end);
    }
}
// Text fallback for platforms without graphical flags. No unsupported emoji.
static void label(const char*country,bool compact,char*out,unsigned cap){
    if(!cap)return;
    const char*iso=country_code(country);
    const char*value=(country&&country[0])?(compact&&iso?iso:country):"-";
    unsigned n=0;while(value[n]&&n+1<cap){out[n]=value[n];++n;}out[n]=0;
}
}} // namespace priyom::qth
#endif
