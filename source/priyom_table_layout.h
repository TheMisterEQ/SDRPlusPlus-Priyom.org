// ImGui 1.87 table flags and allocation-free persistence of column proportions.
#pragma once
namespace priyom { namespace table_layout {
constexpr int columns=6;
constexpr int horizontal_scroll=1<<24, vertical_scroll=1<<25;
constexpr int flags=(1<<0)|(1<<4)|(1<<6)|(1<<7)|(1<<8)|(1<<9)|(1<<10)|(3<<13)|vertical_scroll;
constexpr int column_flags=1<<3; // WidthStretch
static_assert(!(flags&horizontal_scroll),"Horizontal table scrolling must stay disabled");
inline float absf(float x){return x<0?-x:x;}
struct Capture {
    float previous[columns]={};
    float viewport=0,total=0;
    bool initialized=false,was_down=false;
    // A real column drag redistributes the same width budget. Window resize
    // or a newly appearing vertical scrollbar changes that budget; ignore it.
    bool observe(float width,const float actual[columns],bool down,float weights[columns]){
        float sum=0;bool valid=width>0;
        for(int i=0;i<columns;i++){valid=valid&&actual[i]>0&&actual[i]<1000000.0f;sum+=actual[i];}
        if(!valid){initialized=false;was_down=down;return false;}
        bool stable=initialized&&absf(width-viewport)<0.6f&&absf(sum-total)<1.6f;
        bool changed=false;for(int i=0;i<columns;i++)if(absf(actual[i]-previous[i])>0.6f)changed=true;
        bool capture=stable&&changed&&(down||was_down);
        if(capture){
            // Normalize to 1000 independent of window width; integer INI values
            // are sufficient and cannot grow through repeated dragging.
            for(int i=0;i<columns;i++){
                float value=actual[i]*1000.0f/sum;
                weights[i]=value<1.0f?1.0f:value;
            }
        }
        for(int i=0;i<columns;i++)previous[i]=actual[i];
        viewport=width;total=sum;initialized=true;was_down=down;
        return capture;
    }
};
}}
