#include <cassert>
#include <cmath>
#include <iostream>
#include "priyom_table_layout.h"
#include "imgui.h"
#include "imgui_internal.h"
using namespace priyom::table_layout;
static_assert(flags&ImGuiTableFlags_Resizable);
static_assert(!(flags&ImGuiTableFlags_ScrollX));
static_assert(flags&ImGuiTableFlags_ScrollY);
static_assert(column_flags==ImGuiTableColumnFlags_WidthStretch);
static_assert((flags&ImGuiTableFlags_SizingMask_)==ImGuiTableFlags_SizingStretchProp);
static float weights[6]={100,125,145,70,80,40};
static void frame(float width,bool queue_resize=false,int col=0,float delta=0){
    auto& io=ImGui::GetIO();io.DeltaTime=1.0f/60.0f;
    ImGui::NewFrame();
    ImGui::SetNextWindowPos(ImVec2(10,10),ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(width,300),ImGuiCond_Always);
    ImGui::Begin("Test",nullptr,ImGuiWindowFlags_NoSavedSettings);
    float avail=ImGui::GetContentRegionAvail().x;
    assert(ImGui::BeginTable("grid",6,flags,ImVec2(avail,180),0));
    const char*labels[6]={"Station","kHz / mode","QTH","UTC","Starts in","Auto"};
    for(int i=0;i<6;i++)ImGui::TableSetupColumn(labels[i],column_flags,weights[i]);
    ImGui::TableHeadersRow();
    for(int row=0;row<20;row++){ImGui::TableNextRow();for(int i=0;i<6;i++){ImGui::TableNextColumn();ImGui::TextUnformatted(labels[i]);}}
    ImGuiTable* table=ImGui::GetCurrentTable();
    assert(table&&table->ColumnsCount==6);
    assert(!(table->Flags&ImGuiTableFlags_ScrollX));
    assert(!table->InnerWindow->ScrollbarX);
    assert(table->RightMostEnabledColumn==5);
    float outer=table->Columns[5].MaxX-table->Columns[0].MinX;
    assert(outer<=avail+2.0f);
    assert(outer>=avail-ImGui::GetStyle().ScrollbarSize-4.0f);
    for(int i=0;i<6;i++)assert(table->Columns[i].WidthGiven>0.0f);
    if(queue_resize){
        table->ResizedColumn=(ImGuiTableColumnIdx)col;
        table->ResizedColumnNextWidth=table->Columns[col].WidthGiven+delta;
    }
    ImGui::EndTable();ImGui::End();ImGui::Render();
}
int main(){
    Capture c;
    float orig[6]={100,125,145,70,80,40},m[6]={100,125,145,70,80,40},out[6]={100,125,145,70,80,40};
    assert(!c.observe(600,m,false,out));
    m[1]+=40;m[2]-=40;
    assert(c.observe(600,m,true,out));
    float total=0;for(float v:out)total+=v;assert(std::abs(total-1000)<0.1);
    assert(!c.observe(600,m,false,out));
    for(float&v:m)v*=1.5f;
    assert(!c.observe(900,m,true,out));assert(!c.observe(900,m,false,out));
    ImGui::CreateContext();auto&io=ImGui::GetIO();io.IniFilename=nullptr;io.DisplaySize=ImVec2(1920,1080);
    unsigned char*p;int a,b;io.Fonts->GetTexDataAsRGBA32(&p,&a,&b);
    frame(730);frame(730);frame(730,true,1,25);frame(730);frame(1100);frame(730);
    for(int col=0;col<5;col++){frame(730,true,col,10);frame(730);frame(900);frame(730);}
    ImGui::DestroyContext();std::cout<<"Six-column ImGui 1.87 layout: bounded table, Auto at right, no horizontal scrollbar; resize and persistence checks passed.\n";
}
