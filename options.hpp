#pragma once
#include "graphics.hpp"
const Col themes[]={0xb39aff,0x88cffc,0x79e8bc,0xffac89,0xfba3cd};
const Col swatches[]={WHITE,0x00ff00,0x80ff00,0xffff00,0x00ffff,0xff00ff,0xff0000,0x75ffdd};
const Col enemyPresets[]={0xff404f,0xcb56ff,0xfff233,0xffe627};
const Col fills[]={0xd44745,0x4c455f,0xe5e5ea,0x2989af,0xe6739b};
const Str outlines[]={L"Vermelho · Padrão",L"Roxo · Tritanopia",L"Amarelo · Deuteranopia",L"Amarelo · Protanopia",L"Sem contorno"};
const Str aspects[]={L"16∶9",L"16∶10 esticado",L"4∶3 esticado"};
Str hexColor(Col c){wostringstream t;t<<L"#"<<uppercase<<hex<<setw(6)<<setfill(L'0')<<c;return t.str();}
struct Preferences {
    int shape=0,len=5,gap=3,thick=2,border=1,center=0,enemy=0,body=0,aspect=0,theme=0,hud=0,flash=1,grid=1,glow=1;
    Col sight=0x75ffdd,stroke=0x000000;
    array<Col,4> highlights{enemyPresets[0],enemyPresets[1],enemyPresets[2],enemyPresets[3]};
    string serialize()const{
        ostringstream s;s<<"OPTIONS1 "<<shape<<" "<<len<<" "<<gap<<" "<<thick<<" "<<border<<" "<<center<<" "<<enemy
         <<" "<<body<<" "<<aspect<<" "<<theme<<" "<<hud<<" "<<flash<<" "<<grid<<" "<<glow<<" "<<sight<<" "<<stroke;
        for(auto c:highlights)s<<" "<<c;return s.str();
    }
    bool read(istream &f){
        string key;Preferences p;
        if(!(f>>key>>p.shape>>p.len>>p.gap>>p.thick>>p.border>>p.center>>p.enemy>>p.body>>p.aspect>>p.theme
             >>p.hud>>p.flash>>p.grid>>p.glow>>p.sight>>p.stroke)||key!="OPTIONS1")return false;
        for(auto &c:p.highlights)if(!(f>>c)||c>WHITE)return false;
        auto good=[](int x,int m,int a=0){return x>=a&&x<=m;};
        if(!good(p.shape,3)||!good(p.len,15,1)||!good(p.gap,10)||!good(p.thick,6,1)||!good(p.border,3)||
           !good(p.center,1)||!good(p.enemy,4)||!good(p.body,4)||!good(p.aspect,2)||!good(p.theme,4)||
           !good(p.hud,2)||!good(p.flash,1)||!good(p.grid,1)||!good(p.glow,1)||p.sight>WHITE||p.stroke>WHITE)return false;
        *this=p;return true;
    }
    void crosshair(Draw&d,float x,float y,float scale)const{
        float gapPx=gap*scale,outer=gapPx+len*scale;
        float weight=max(1.f,thick*scale);
        for(int pass=0;pass<2;pass++){
            if(!pass&&!border)continue;
            float ext=pass?0:max(.8f,border*scale);
            Col c=pass?sight:stroke;
            if(shape==0||shape==2)for(int j:{-1,1}){
                d.line(x+j*(gapPx-ext),y,x+j*(outer+ext),y,c,weight+2*ext);
                if(shape!=2||j>0)d.line(x,y+j*(gapPx-ext),x,y+j*(outer+ext),c,weight+2*ext);
            }
            if(shape==3)d.ring(x,y,max(weight*.5f+.5f,len*scale),c,weight+2*ext);
            if(shape==1||center)d.disc(x,y,(shape==1?max(.85f,len*scale*.5f):weight*.65f)+ext,c);
        }
    }
    void target(Draw&d,float x,float y,float radius,float scale)const{
        Col color=enemy==4?fills[body]:highlights[enemy];
        if(glow&&enemy!=4)d.halo(x,y,radius*2.7f,radius*2.7f,color,.30f);
        d.disc(x,y,radius,fills[body]);
        d.disc(x-radius*.21f,y-radius*.23f,radius*.46f,WHITE,.10f);
        if(enemy!=4){
            float line=min(2.2f*scale,radius*.5f);
            if(glow)d.ring(x,y,radius-line,color,line*2,.24);
            d.ring(x,y,radius-line*.5f,color,line);
        }
    }
};
struct Viewport {
    float w,h,sx,sy,f,scale;
    Viewport(float outputW,float outputH,int mode){
        const float standard=16.f/9.f;
        if(mode==0){
            w=min(outputW,outputH*standard);h=w/standard;sx=sy=1;
        }else{
            h=outputH;w=h*(mode==1?1.6f:4.f/3);
            sx=outputW/w;sy=1;
        }
        f=h*standard*.5f/tanf(FOV*RAD*.5f);scale=h/1080.f;
    }
};
// Decode only the image explicitly chosen via the file dialog. Never capture the desktop.
struct SampleImage {
    UINT w=0,h=0;
    int x=0,y=0;
    vector<UINT> pixels;
    Box area{};
    bool load(const wchar_t*path){
        IWICBitmapDecoder *source=nullptr;IWICBitmapFrameDecode *frame=nullptr;IWICFormatConverter *convert=nullptr;
        bool ok=SUCCEEDED(images->CreateDecoderFromFilename(path,nullptr,GENERIC_READ,WICDecodeMetadataCacheOnDemand,&source))
            && SUCCEEDED(source->GetFrame(0,&frame)) && SUCCEEDED(frame->GetSize(&w,&h)) && w>0&&h>0&&w<=8192&&h<=8192&&uint64_t(w)*h<=34000000
            && SUCCEEDED(images->CreateFormatConverter(&convert))
            && SUCCEEDED(convert->Initialize(frame,GUID_WICPixelFormat32bppBGRA,WICBitmapDitherTypeNone,nullptr,0,WICBitmapPaletteTypeCustom));
        if(ok){
            try{pixels.resize(size_t(w)*h);}catch(...){ok=false;}
            if(ok)ok=SUCCEEDED(convert->CopyPixels(nullptr,w*4,w*h*4,(BYTE*)pixels.data()));
        }
        drop(convert);drop(frame);drop(source);
        if(!ok){clear();return false;}
        x=w/2;y=h/2;
        float k=min(776.f/w,510.f/h);
        area=box(438.f-k*w/2,403.f-k*h/2,w*k,h*k);
        return true;
    }
    void clear(){w=h=0;vector<UINT>().swap(pixels);}
    void point(float u,float v){
        x=clamp(int((u-area.left)*w/(area.right-area.left)),0,int(w)-1);
        y=clamp(int((v-area.top)*h/(area.bottom-area.top)),0,int(h)-1);
    }
    void nudge(int dx,int dy){x=clamp(x+dx,0,int(w)-1);y=clamp(y+dy,0,int(h)-1);}
    Col at(int i,int j)const{
        if(i<0||j<0||i>=(int)w||j>=(int)h)return BACK;
        return pixels[size_t(j)*w+i]&WHITE;
    }
    Col selected()const{return at(x,y);}
};

