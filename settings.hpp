#pragma once
#include "app.hpp"
void trainingRoom(Draw&,const Camera&,float,float,float,bool);
void App::visualAction(int a){
    auto tint=[&](int p)->Col&{
        if(p==0)return prefs.sight;
        if(p==1)return prefs.stroke;
        return prefs.highlights[min(3,prefs.enemy)];
    };
    if(a==BackSettings){go(settingsReturn);return;}
    if(a>=DrawPanel&&a<=DisplayPanel){panel=a-DrawPanel;dirty=true;return;}
    if(a==CancelPixel){sample.clear();go(Settings);return;}
    if(a==ApplyPixel){
        if(!sample.pixels.empty())tint(samplePart)=sample.selected();
        sample.clear();go(Settings);
    }else if(a==SampleEnemy||a==SampleSight||a==SampleStroke){
        if(testing)return;
        wchar_t file[4096]{};OPENFILENAMEW dialog{};dialog.lStructSize=sizeof(dialog);dialog.hwndOwner=h;
        dialog.lpstrTitle=L"Seleciona uma captura do jogo";
        dialog.lpstrFilter=L"Imagem (PNG, JPG, BMP)\0*.png;*.jpg;*.jpeg;*.bmp\0\0";dialog.lpstrFile=file;dialog.nMaxFile=4096;
        dialog.Flags=OFN_FILEMUSTEXIST|OFN_NOCHANGEDIR|OFN_PATHMUSTEXIST;
        if(!GetOpenFileNameW(&dialog))return;
        if(!sample.load(file)){message(L"Usa uma imagem PNG, JPG ou BMP até 8192 × 8192 e 34 MP.");return;}
        samplePart=a==SampleEnemy?2:a==SampleStroke?1:0;go(Picker);return;
    }else if(a==CustomSight||a==CustomStroke||a==CustomEnemy){
        if(testing)return;
        Col &color=tint(a==CustomEnemy?2:a==CustomStroke?1:0);
        static COLORREF custom[16]{};
        auto swapRedBlue=[](DWORD c){return RGB(GetBValue(c),GetGValue(c),GetRValue(c));};
        CHOOSECOLORW dlg{};dlg.lStructSize=sizeof(dlg);dlg.hwndOwner=h;
        dlg.lpCustColors=custom;dlg.rgbResult=swapRedBlue(color);dlg.Flags=CC_FULLOPEN|CC_RGBINIT;
        if(!ChooseColorW(&dlg))return;
        color=swapRedBlue(dlg.rgbResult);
    }else if(a>=Shape&&a<Shape+4)prefs.shape=a-Shape;
    else if(a>=Swatch&&a<Swatch+8)prefs.sight=swatches[a-Swatch];
    else if(a>=Enemy&&a<Enemy+5)prefs.enemy=a-Enemy;
    else if(a>=Fill&&a<Fill+5)prefs.body=a-Fill;
    else if(a>=Theme&&a<Theme+5)prefs.theme=a-Theme;
    else if(a>=Aspect&&a<Aspect+3)prefs.aspect=a-Aspect;
    else if(a>=Hud&&a<Hud+3)prefs.hud=a-Hud;
    else switch(a){
        case CenterDot:prefs.center^=1;break;
        case LenLess:case LenMore:prefs.len=clamp(prefs.len+(a==LenLess?-1:1),1,15);break;
        case GapLess:case GapMore:prefs.gap=clamp(prefs.gap+(a==GapLess?-1:1),0,10);break;
        case ThickLess:case ThickMore:prefs.thick=clamp(prefs.thick+(a==ThickLess?-1:1),1,6);break;
        case BorderLess:case BorderMore:prefs.border=clamp(prefs.border+(a==BorderLess?-1:1),0,3);break;
        case DefaultEnemy:if(prefs.enemy<4)prefs.highlights[prefs.enemy]=enemyPresets[prefs.enemy];break;
        case Flash:prefs.flash^=1;break;
        case Glow:prefs.glow^=1;break;
        case Grid:prefs.grid^=1;break;
        case ResetVisual:prefs=Preferences{};break;
        default:return;
    }
    PURPLE=themes[prefs.theme];dirty=true;
    if(!writeData(L"visual.txt",prefs.serialize()))message(L"Alterações ativas apenas até fechares a app.");
}
void App::picker(Draw&d){
    auto &im=sample;
    d.txt(50,27,1050,50,L"Capturar uma cor",31,INK,700);
    d.txt(50,81,1040,32,L"Clica no contorno e usa as setas para escolher o píxel exato. Usa PNG para evitar a compressão de cor do JPEG.",16,MUTED);
    d.rect(50,148,776,510,0x080910,1,10);
    ID2D1Bitmap *bitmap=nullptr;
    auto bp=BitmapProperties(PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,D2D1_ALPHA_MODE_IGNORE),96,96);
    if(SUCCEEDED(d.r->CreateBitmap(SizeU(im.w,im.h),im.pixels.data(),im.w*4,bp,&bitmap))){
        d.r->DrawBitmap(bitmap,im.area,1,D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);drop(bitmap);
        buttons.push_back({im.area,PickPixel});
        float x=im.area.left+(im.x+.5f)*(im.area.right-im.area.left)/im.w;
        float y=im.area.top+(im.y+.5f)*(im.area.bottom-im.area.top)/im.h;
        d.ring(x,y,8,BACK,3);d.ring(x,y,8,WHITE,1);
    }else d.txt(72,380,724,40,L"Não foi possível mostrar a imagem nesta placa gráfica.",17,HOT,600,1);
    d.rect(848,148,262,510,PANEL,1,12);
    d.txt(870,164,218,30,L"Píxel selecionado",18,INK,650,1);
    for(int i=-7;i<=7;i++)for(int j=-7;j<=7;j++)
        d.rect(972+i*14,301+j*14,14.2f,14.2f,im.at(im.x+i,im.y+j));
    d.edge(971,300,16,16,0,1,0,3);d.edge(971,300,16,16,WHITE,1,0,1);
    Col c=im.selected();
    d.rect(887,433,36,36,c,1,7);d.txt(944,429,150,44,hexColor(c),23,INK,650,0,1);
    d.txt(853,484,252,31,L"RGB   "+nstr(c>>16)+L"   "+nstr(c>>8&255)+L"   "+nstr(c&255),16,MUTED,550,1,1);
    button(d,ApplyPixel,872,535,214,44,L"Usar esta cor",true);
    button(d,CancelPixel,872,589,214,44,L"Cancelar");
    d.txt(50,677,1030,28,L"A imagem só é lida neste PC. O Vetor guarda apenas a cor selecionada.",14,DIM);
}
void App::settings(Draw&d){
    auto choice=[&](int a,float x,float y,float w,Str label,bool on,float h=38){
        d.rect(x,y,w,h,on?PURPLE:hover==a?0x343342:0x24242f,on?.14f:1,7);
        d.edge(x+.5,y+.5,w-1,h-1,on?PURPLE:hover==a?DIM:0x363543,on?.85:1,7);
        d.txt(x,y-1,w,h,label,15,on?PURPLE:INK,on?650:500,1);
        buttons.push_back({box(x,y,w,h),a});
    };
    auto toggle=[&](int act,float x,float y,Str label,bool on,float w=514){
        d.txt(x,y,w-52,36,label,16,INK,500);
        d.rect(x+w-42,y+6,42,24,on?PURPLE:0x484753,1,12);
        d.disc(x+w-(on?12:30),y+18,8,on?BACK:WHITE);
        if(hover==act)d.edge(x+w-44,y+4,46,28,PURPLE,.7,14);
        buttons.push_back({box(x,y,w,36),act});
    };
    auto color=[&](int act,float x,float y,Col c,bool selectedColor){
        d.disc(x,y,12,c);d.ring(x,y,16,selectedColor?INK:hover==act?PURPLE:EDGE,selectedColor?1.7:1.1);
        if(selectedColor){d.disc(x,y,3,0x191927);d.ring(x,y,3,WHITE,1);}
        buttons.push_back({box(x-18,y-18,36,36),act});
    };
    auto spin=[&](int act,float y,Str label,int value){
        d.txt(77,y,310,36,label,16,INK,500);
        choice(act,448,y,38,L"−",false,35);choice(act+1,550,y,38,L"+",false,35);
        d.txt(486,y,64,35,nstr(value),17,INK,600,1,1);
    };
    d.txt(50,101,300,50,L"Definições",31,INK,700);
    button(d,BackSettings,940,106,170,41,settingsReturn==Home?L"Concluído":L"Voltar",true);
    choice(DrawPanel,50,169,117,L"Mira",panel==0,44);
    choice(ColorPanel,177,169,165,L"Contornos",panel==1,44);
    choice(DisplayPanel,352,169,263,L"Ecrã e interface",panel==2,44);
    d.rect(50,229,565,470,PANEL,1,13);
    if(panel==0){
        Str shapes[]={L"Cruz",L"Ponto",L"T",L"Círculo"};
        for(int i=0;i<4;i++)choice(Shape+i,77+130*i,254,121,shapes[i],prefs.shape==i);
        d.txt(77,309,146,29,L"Cor da mira",16,INK,600);
        d.txt(212,309,131,29,hexColor(prefs.sight),15,DIM,400,0,1);
        for(int i=0;i<8;i++)color(Swatch+i,93+40*i,365,swatches[i],prefs.sight==swatches[i]);
        choice(CustomSight,409,345,73,L"RGB",false);
        choice(SampleSight,492,345,96,L"Captura",false);
        d.line(77,405,588,405,EDGE);
        spin(LenLess,423,prefs.shape==1?L"Diâmetro do ponto":prefs.shape==3?L"Raio do círculo":L"Comprimento",prefs.len);
        if(prefs.shape==0||prefs.shape==2)spin(GapLess,474,L"Espaço ao centro",prefs.gap);
        if(prefs.shape!=1)spin(ThickLess,525,L"Espessura",prefs.thick);
        spin(BorderLess,576,L"Contorno da mira",prefs.border);
        if(prefs.shape!=1)toggle(CenterDot,77,632,L"Ponto central",prefs.center,511);
        else d.txt(77,622,498,59,L"No modo Ponto só se usam o diâmetro e o contorno.",14,MUTED);
    }else if(panel==1){
        d.txt(77,243,488,33,L"Contorno dos alvos",19,INK,650);
        d.txt(77,278,520,26,L"Tons aproximados. Usa uma captura para copiar um RGB exato.",15,MUTED);
        for(int j=0;j<4;j++){
            float x=77+261*(j%2),y=316+(j/2)*50;bool on=prefs.enemy==j;
            choice(Enemy+j,x,y,250,L"",on,42);
            d.disc(x+20,y+21,8,prefs.highlights[j]);
            d.txt(x+38,y,210,41,outlines[j],15,on?PURPLE:INK,550);
        }
        choice(Enemy+4,77,417,161,L"Sem contorno",prefs.enemy==4);
        if(prefs.enemy!=4){
            d.txt(252,417,103,38,hexColor(prefs.highlights[prefs.enemy]),15,INK,550,1,1);
            choice(CustomEnemy,358,417,69,L"RGB",false);choice(SampleEnemy,437,417,151,L"Usar captura",false);
            if(prefs.highlights[prefs.enemy]!=enemyPresets[prefs.enemy])choice(DefaultEnemy,395,464,193,L"Repor este tom",false,30);
        }
        toggle(Glow,77,463,L"Brilho à volta do alvo",prefs.glow,299);
        d.line(77,515,588,515,EDGE);
        d.txt(77,528,188,39,L"Interior do alvo",16,INK,550);
        for(int i=0;i<5;i++)color(Fill+i,394+44*i,548,fills[i],i==prefs.body);
        d.line(77,583,588,583,EDGE);
        d.txt(77,598,256,33,L"Contorno da mira",17,INK,600);
        d.disc(87,658,10,prefs.stroke);d.ring(87,658,10,DIM,1);
        d.txt(109,638,210,40,hexColor(prefs.stroke),16,MUTED,450,0,1);
        choice(CustomStroke,358,638,69,L"RGB",false);choice(SampleStroke,437,638,151,L"Usar captura",false);
        if(!prefs.border)d.txt(274,598,313,33,L"Ativa a espessura no separador Mira.",14,HOT);
    }else{
        d.txt(77,244,506,30,L"Formato da arena",18,INK,650);
        for(int i=0;i<3;i++)choice(Aspect+i,77+173*i,287,165,aspects[i],prefs.aspect==i);
        d.txt(77,335,520,29,resume()||settingsReturn==Pause?L"A mudança de formato só se aplica a novos testes.":L"Só a imagem muda. A rotação por movimento mantém-se.",14,MUTED);
        d.txt(77,375,500,28,L"Informação durante o teste",17,INK,600);
        Str hudNames[]={L"Completa",L"Compacta",L"Mínima"};
        for(int i=0;i<3;i++)choice(Hud+i,77+173*i,416,165,hudNames[i],prefs.hud==i);
        d.txt(77,472,180,35,L"Cor da interface",16,INK,550);
        for(int i=0;i<5;i++)color(Theme+i,394+44*i,490,themes[i],prefs.theme==i);
        d.line(77,524,588,524,EDGE);
        toggle(Grid,77,539,L"Grelha da arena",prefs.grid,511);
        toggle(Flash,77,591,L"Marcador de acerto e de falha",prefs.flash,511);
        toggle(Audio,77,643,L"Som dos disparos",audio,511);
    }
    // The preview and live renderer share the same sight, profile and projection code.
    d.rect(637,169,473,530,PANEL,1,13);
    d.txt(663,184,400,39,L"Pré-visualização",20,INK,650);
    d.txt(904,186,178,36,aspects[prefs.aspect],14,MUTED,500,2);
    auto r=d.r;D2D1_MATRIX_3X2_F savedMatrix;r->GetTransform(&savedMatrix);
    d.clip(637,239,473,266);
    Viewport view(473,266,prefs.aspect);
    r->SetTransform(Matrix3x2F::Scale(view.sx,1)*Matrix3x2F::Translation(637,239)*savedMatrix);
    Camera camera;camera.set(-4,-4);trainingRoom(d,camera,view.w,view.h,view.f,prefs.grid!=0);
    float mid=view.w*.5f;
    prefs.target(d,mid+75,113,12,1.3);
    prefs.crosshair(d,mid,133,1);
    if(!prefs.hud)d.txt(14,7,100,28,L"Ronda 01",12,INK,600);
    if(prefs.hud!=2)for(int j=0;j<12;j++)d.rect(mid-47+8*j,20,6,2,j<3?MINT:DIM);
    r->SetTransform(savedMatrix);d.pop();
    d.rect(659,525,206,95,0x32304a,1,9);d.rect(880,525,206,95,0x32304a,1,9);
    float magnification=min(2.4f,41.f/(prefs.len+prefs.gap+prefs.border+prefs.thick));
    prefs.crosshair(d,762,572,magnification);prefs.target(d,983,572,27,2.4);
    d.txt(659,624,206,28,L"Mira ampliada",14,MUTED,500,1);
    d.txt(880,624,206,28,L"Alvo ampliado",14,MUTED,500,1);
    d.txt(660,661,428,23,L"As alterações ficam guardadas neste PC.",14,DIM,500,1);
    button(d,ResetVisual,706,106,217,41,L"Repor aspeto inicial");
}

