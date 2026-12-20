#pragma once
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#define UNICODE
#define _UNICODE
#define _WIN32_WINNT 0x0A00
#include <windows.h>
#include <windowsx.h>
#include <dwmapi.h>
#include <d2d1.h>
#include <dwrite.h>
#include <wincodec.h>
#include <mmsystem.h>
#include <shlobj.h>
#include <commdlg.h>
#include <filesystem>
#include <map>
#include <fstream>
#include <functional>
#include "engine.hpp"
using namespace aim;
using namespace D2D1;
namespace fs=std::filesystem;
using Pt=D2D1_POINT_2F;
using Box=D2D1_RECT_F;
using Str=wstring;
using Col=unsigned;
const Col BACK=0x0e0e14, PANEL=0x191920, EDGE=0x2d2c37, INK=0xf6f5fa, MUTED=0xb6b5c5,
    DIM=0x9593a8, MINT=0x74e5be, HOT=0xff7867, WHITE=0xffffff;
inline Col PURPLE=0xb39aff;
constexpr float W=1160,H=740;
Str nstr(int n){return to_wstring(n);}
Str nn(int n){return (n<10?L"0":L"")+nstr(n);}
Str number(double v,int places=1){wostringstream os;os<<fixed<<setprecision(places)<<v;return os.str();}
Str sensText(int s){return number(s*.001,3);}
Str percent(double rate){return nstr((int)lround(rate))+L"%";}
Str msec(double ms){return ms>0?nstr(int(lround(ms)))+L" ms":L"—";}
float frac(double v){return float(v-floor(v));}
template<typename T>void drop(T*&o){if(o){o->Release();o=nullptr;}}
ID2D1Factory *factory=nullptr;
IDWriteFactory *fonts=nullptr;
IWICImagingFactory *images=nullptr;
map<tuple<float,int,int,int>,IDWriteTextFormat*> formats;
IDWriteTextFormat *font(float sz,int weight,int align,int family){
    auto &fmt=formats[{sz,weight,align,family}];
    if(!fmt && fonts){
        LPCWSTR face=family==1?L"Consolas":family==2?L"Bahnschrift":L"Segoe UI";
        fonts->CreateTextFormat(face,nullptr,(DWRITE_FONT_WEIGHT)weight,DWRITE_FONT_STYLE_NORMAL,
            DWRITE_FONT_STRETCH_NORMAL,sz,L"pt-PT",&fmt);
        if(fmt){
            fmt->SetTextAlignment(align==1?DWRITE_TEXT_ALIGNMENT_CENTER:align==2?DWRITE_TEXT_ALIGNMENT_TRAILING:DWRITE_TEXT_ALIGNMENT_LEADING);
            fmt->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            fmt->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        }
    }
    return fmt;
}
Box box(float x,float y,float w,float h){return RectF(x,y,x+w,y+h);}
struct Draw {
    ID2D1RenderTarget *r;
    ID2D1SolidColorBrush *b=nullptr;
    Draw(ID2D1RenderTarget *rt):r(rt){r->CreateSolidColorBrush(ColorF(WHITE),&b);}
    ~Draw(){drop(b);}
    ID2D1SolidColorBrush* ink(Col c,float opacity=1){b->SetColor(ColorF(c,opacity));return b;}
    void rect(float x,float y,float w,float h,Col c,float a=1,float rad=0){
        if(rad)r->FillRoundedRectangle(RoundedRect(box(x,y,w,h),rad,rad),ink(c,a));
        else r->FillRectangle(box(x,y,w,h),ink(c,a));
    }
    void edge(float x,float y,float w,float h,Col c,float a=1,float rad=0,float thick=1){
        r->DrawRoundedRectangle(RoundedRect(box(x,y,w,h),rad,rad),ink(c,a),thick);
    }
    void line(float x,float y,float x2,float y2,Col c,float thick=1,float a=1){
        r->DrawLine({x,y},{x2,y2},ink(c,a),thick);
    }
    void disc(float x,float y,float radius,Col c,float a=1){
        r->FillEllipse(Ellipse({x,y},radius,radius),ink(c,a));
    }
    void ring(float x,float y,float radius,Col c,float thick=1,float a=1){
        r->DrawEllipse(Ellipse({x,y},radius,radius),ink(c,a),thick);
    }
    void txt(float x,float y,float w,float h,const Str&msg,float sz,Col c=INK,int wt=400,int align=0,int family=0,float a=1){
        auto f=font(sz,wt,align,family);
        if(f)r->DrawText(msg.c_str(),(UINT)msg.size(),f,box(x,y,w,h),ink(c,a));
    }
    void middle(float y,const Str&s,float sz,Col c=INK,int weight=500,int family=0){
        txt(0,y-sz,W,sz*2,s,sz,c,weight,1,family);
    }
    void poly(initializer_list<Pt> pts,Col c,float a=1){
        if(pts.size()<3)return;
        ID2D1PathGeometry *path=nullptr;ID2D1GeometrySink *sink=nullptr;
        if(SUCCEEDED(factory->CreatePathGeometry(&path))&&SUCCEEDED(path->Open(&sink))){
            sink->BeginFigure(*pts.begin(),D2D1_FIGURE_BEGIN_FILLED);
            sink->AddLines(pts.begin()+1,UINT(pts.size()-1));sink->EndFigure(D2D1_FIGURE_END_CLOSED);
            if(SUCCEEDED(sink->Close()))r->FillGeometry(path,ink(c,a));
        }
        drop(sink);drop(path);
    }
    void grad(float x,float y,float w,float h,Col c,Col d,bool horiz=false,float a=1,float e=1,float rad=0){
        ID2D1GradientStopCollection* stops=nullptr;ID2D1LinearGradientBrush* brush=nullptr;
        D2D1_GRADIENT_STOP st[2]={{0,ColorF(c,a)},{1,ColorF(d,e)}};
        if(SUCCEEDED(r->CreateGradientStopCollection(st,2,&stops))&&SUCCEEDED(r->CreateLinearGradientBrush(
            LinearGradientBrushProperties({x,y},horiz?Pt{x+w,y}:Pt{x,y+h}),stops,&brush))){
            if(rad)r->FillRoundedRectangle(RoundedRect(box(x,y,w,h),rad,rad),brush);
            else r->FillRectangle(box(x,y,w,h),brush);
        }
        drop(brush);drop(stops);
    }
    void halo(float x,float y,float w,float h,Col c,float a){
        ID2D1GradientStopCollection* stops=nullptr;ID2D1RadialGradientBrush* brush=nullptr;
        D2D1_GRADIENT_STOP st[3]={{0,ColorF(c,a)},{.46f,ColorF(c,a*.45f)},{1,ColorF(c,0)}};
        if(SUCCEEDED(r->CreateGradientStopCollection(st,3,&stops))&&SUCCEEDED(r->CreateRadialGradientBrush(
            RadialGradientBrushProperties({x,y},{0,0},w,h),stops,&brush))){
            r->FillEllipse(Ellipse({x,y},w,h),brush);
        }
        drop(brush);drop(stops);
    }
    void clip(float x,float y,float w,float h){r->PushAxisAlignedClip(box(x,y,w,h),D2D1_ANTIALIAS_MODE_ALIASED);}
    void pop(){r->PopAxisAlignedClip();}
    void plus(float x,float y,float radius,Col c,float thick=1,float a=1){
        line(x-radius,y,x+radius,y,c,thick,a);line(x,y-radius,x,y+radius,c,thick,a);
    }
    void arrow(float x,float y,float size,Col c,float thick=1.7){
        line(x-size,y,x+size,y,c,thick);
        line(x+size*.23f,y-.78f*size,x+size,y+.5f,c,thick);
        line(x+size*.23f,y+.78f*size,x+size,y-.5f,c,thick);
    }
    void mouse(float x,float y,Col c){
        edge(x-7,y-10,14,20,c,1,7,1.6);line(x,y-6,x,y-1,c,1.6);
    }
    void clockIcon(float x,float y,Col c){
        ring(x,y,8,c,1.5);line(x,y-4.8f,x,y+.5f,c,1.6);line(x,y,x+3.8f,y+2,c,1.5);
    }
    void symbol(float x,float y,float s){
        auto p=[&](float a,float z){return Pt{x+a*s,y+z*s};};
        poly({p(0,0),p(10,0),p(20,18),p(30,0),p(40,0),p(20,35)},PURPLE);
        poly({p(14,0),p(26,0),p(20,11)},INK);
    }
    void sound(float x,float y,bool on,Col c){
        poly({{x-10,y-3},{x-6,y-3},{x,y-8},{x,y+8},{x-6,y+3},{x-10,y+3}},c);
        if(on){
            for(float q:{5.f,9.f})for(int i=-5;i<5;i++){
                double a=i*.14;
                line(x+q*cos(a),y+q*sin(a),x+q*cos(a+.14),y+q*sin(a+.14),c,1.65f);
            }
        }else{line(x+4,y-3,x+10,y+3,c,1.6);line(x+4,y+3,x+10,y-3,c,1.6);}
    }
    void target(float x,float y,float r,Col c){
        halo(x,y,r*3.1,r*3.1,c,.25);
        disc(x,y,r,c);ring(x,y,r,0xffeee6,1.3f);disc(x-.2f*r,y-.26f*r,r*.46f,WHITE,.14);
    }
};

