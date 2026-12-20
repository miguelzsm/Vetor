#pragma once
#include "ui.hpp"

void App::step(Draw &d){
    bool first=page==Intro||(page==Pause&&reference);
    int startSens=page==Intro?entered():s.baseline;
    bool paused=page==Pause;
    bool initial=s.done==0 && !first;
    int index=phase();
    d.halo(580,258,525,423,0x513594,.2f);
    d.symbol(50,37,.79);d.txt(91,26,118,47,L"VETOR",25,INK,700,0,2);
    button(d,Leave,924,29,186,43,(first&&page==Intro)?L"Voltar":L"Sair para o menu");
    Str stage=stageNames[index];
    if(index==1)stage+=s.done<MID?L" inicial":L" fina";
    d.middle(146,first?L"ANTES DO TESTE":L"FASE  "+nstr(index+1)+L"   /   3     •     "+stage,16,PURPLE,650);
    Str title=paused?L"Em pausa":first?(startSens?L"Aquece com a tua sens":L"Oito movimentos naturais"):initial?L"Agora, acerta nos alvos":L"Ronda "+nn(s.done+1)+L" de "+nstr(total());
    d.middle(208,title,43,INK,700);
    if(first&&startSens){
        d.middle(306,sensText(startSens),58,PURPLE,700);
        d.middle(380,L"Move o rato para alinhar a mira com o alvo e clica uma vez.",19,INK,550);
        d.middle(421,L"Os oito alvos de aquecimento usam a tua sens e não valem pontos.",18,MUTED);
        d.middle(463,L"Depois testas esse valor e mais quatro, por ordem aleatória.",17,MUTED);
    }else if(first){
        d.line(443,313,719,313,0x44385f);
        d.ring(468,313,22,PURPLE,1.3,.65);d.plus(468,313,10,MINT,2);
        for(int i=0;i<18;i++)d.line(509+8*i,313,513+8*i,313,PURPLE,1.4);
        d.arrow(665,313,8,PURPLE);d.target(704,313,14,HOT);
        d.middle(389,L"Imagina que estás no jogo. Aponta ao alvo num só movimento e clica uma vez.",19,INK,550);
        d.middle(428,L"Nesta fase, a mira fica fixa e não precisas de acertar.",20,PURPLE,650);
        d.middle(475,L"O movimento serve para estimar por onde começar. Mantém o DPI que usas no jogo.",16,MUTED);
    }else{
        float each=650.f/total();
        for(int j=0;j<total();++j)d.rect(255+j*each,284,each-4,7,j<s.done?PURPLE:j==s.done?INK:0x363448,1,3);
        d.middle(349,initial?L"A mira continua ao centro. Move o rato para trazer o alvo até à mira.":L"Centra o rato no tapete. A sensibilidade pode mudar nesta ronda.",19,INK,550);
        d.middle(388,L"Clica uma vez por alvo. Tenta acertar o mais depressa possível.",19,INK,550);
        d.middle(433,L"2 disparos de adaptação    +    12 disparos pontuados",17,PURPLE,600);
        if(!paused&&s.done>0){
            Stats st;for(auto &z:s.plan[s.done-1].shots)st.add(z);
            d.middle(484,L"Ronda anterior     /     "+nstr(st.hits)+L" de 12 acertos     /     "+msec(st.ms())+L" de mediana nos acertos",15,DIM);
        }
    }
    if(paused)d.middle(514,reason.empty()?L"A ronda em curso vai recomeçar. As anteriores ficam guardadas.":reason,16,HOT,500);
    if(ioFailed)d.middle(545,L"Não foi possível guardar o progresso no disco.",15,HOT);
    button(d,Begin,452,564,256,57,paused?L"Repetir ronda":first?L"Começar":L"Iniciar ronda",true,true);
    d.middle(663,L"ESPAÇO  para começar      /      ESC  para pausar",15,DIM,500);
}

void trainingRoom(Draw&d,const Camera& cam,float w,float h,float f){
    float cx=w*.5,cy=h*.5;
    float horizon=cy-tanf(cam.pitch*RAD)*f;
    // Rotation about a fixed viewpoint. Draw the floor and walls with the same projection as the targets.
    d.rect(0,0,w,h,0x171724);
    d.grad(0,horizon-1.42f*f,w,1.43f*f,0x121323,0x474165);
    d.grad(0,horizon,w,1.37f*f,0x302e49,0x11131d);
    d.clip(0,0,w,h);
    auto segment=[&](Vec p,Vec q,Col col,float opacity,float width=1.f){
        auto a=cam.view(p),b=cam.view(q);
        if(a.z<.08&&b.z<.08)return;
        if(a.z<.08){double u=(.08-a.z)/(b.z-a.z);a=a*(1-u)+b*u;}
        if(b.z<.08){double u=(.08-b.z)/(a.z-b.z);b=b*(1-u)+a*u;}
        d.line(cx+f*a.x/a.z,cy+f*a.y/a.z,cx+f*b.x/b.z,cy+f*b.y/b.z,col,width,opacity);
    };
    float u=w/1920.f;
    for(int j=-13;j<=13;j++){
        double x=j*1.35;
        segment({x,1.6,-17.55},{x,1.6,17.55},0xaaa1de,.15f,max(1.f,u));
        segment({-17.55,1.6,x},{17.55,1.6,x},0xaaa1de,.15f,max(1.f,u));
    }
    for(int i=0;i<48;i++){
        double a=i*7.5*RAD,b=(i+1)*7.5*RAD;
        auto at=[&](double angle,double y){return Vec{sin(angle)*16,y,cos(angle)*16};};
        if(cam.f.dot(at(a,0))<-4)continue;
        segment(at(a,1.6),at(b,1.6),0xb6a5ff,.43,1.7*u);
        segment(at(a,1.83),at(b,1.83),0x997dff,.21,1*u);
        segment(at(a,-5.7),at(b,-5.7),0xb6a5ff,.22,1.2*u);
        segment(at(a,-6),at(b,-6),0xb6a5ff,.17,1.2*u);
        segment(at(a,1.6),at(a,-5.7),0xbeb4f3,i%4==0?.24:.12,1*u);
        segment(at(a,-5.7),at(a+.037,-5.7),0xb9aafa,.61,2.1*u);
        segment(at(a,.09),at(a,-.09),0xc9bbfa,.4,1.35*u);
        if(i%4==0)segment(at(a,1.6),at(a,1.02),0xa48dff,.66,2.5*u);
    }
    d.pop();
}
void App::range(Draw&d,double t){
    float w=width,h=height,cx=w/2,cy=h/2;
    float k=min(w/W,h/H),vw=min(w,h*16.f/9.f),vh=vw*9.f/16.f;
    float f=vw/2/tanf(FOV*.5*RAD),u=vw/1920.f;
    auto r=d.r;
    r->SetTransform(Matrix3x2F::Translation(cx-vw/2,cy-vh/2));
    d.clip(0,0,vw,vh);trainingRoom(d,cam,vw,vh,f);d.pop();
    r->SetTransform(Matrix3x2F::Identity());
    if(showing){
        seenTime=max(0.,t-appeared);
        auto p=cam.view(where(seenTime));
        double radius=reference?1.26:set[pos].r;
        float px=cx+float(p.x/max(.001,p.z))*f,py=cy+float(p.y/max(.001,p.z))*f;
        if(p.z<=0||abs(px-cx)>vw*.485||abs(py-cy)>vh*.465){
            float a=atan2(p.y,p.x),sx=cosf(a),sy=sinf(a),q=min(vw*.45f/max(.001f,abs(sx)),vh*.39f/max(.001f,abs(sy)));
            float x=cx+sx*q,y=cy+sy*q;
            d.poly({{x+sx*12*k,y+sy*12*k},{x-(sx*4+sy*6)*k,y-(sy*4-sx*6)*k},{x-(sx*4-sy*6)*k,y-(sy*4+sx*6)*k}},HOT);
        }else{
            float rr=f*tanf(radius*RAD)/float(p.z);
            d.target(px,py,rr,0xff6759);
            lastX=px;lastY=py;
        }
    }
    bool flash=!showing&&feedback>0&&t-feedback<.25;
    if(flash){
        float v=(t-feedback)/.25f;
        float x=blind()?lastX:cx,y=blind()?lastY:cy;
        Col c=lastGood?MINT:HOT;
        for(int i:{-1,1})for(int j:{-1,1}){
            float l=(9+10*v)*u;
            d.line(x+i*l,y+j*l,x+i*(l+6*u),y+j*(l+6*u),c,max(1.6f,2*u),1-v);
        }
    }
    // Static centre crosshair. The camera, rather than a 2D pointer, rotates.
    float g=max(2.f,2.6f*u),arm=max(5.f,7*u),thick=max(1.3f,1.8f*u);
    for(int b:{0,1})for(int j:{-1,1}){
        Col c=b?0x75ffdd:0x0b121e;
        float q=b?thick:thick+2;
        d.line(cx+j*(g-(1-b)),cy,cx+j*(arm+(1-b)),cy,c,q);
        d.line(cx,cy+j*(g-(1-b)),cx,cy+j*(arm+(1-b)),c,q);
    }
    r->SetTransform(Matrix3x2F::Scale(k,k)*Matrix3x2F::Translation(cx-k*W/2,cy-k*H/2));
    int progress=reference?pos:min(PER,max(0,pos-TRAIN));
    int count=reference?BASE:PER;
    bool warm=!reference&&pos<TRAIN;
    Str label;
    if(reference)label=blind()?L"Movimento livre":L"Sens   "+sensText(s.baseline);
    else if(warm)label=L"Adaptação";
    else label=exercise[set[min(pos,TRAIN+PER-1)].type];
    d.txt(36,21,380,36,reference?(blind()?L"Calibração inicial":L"Aquecimento"):L"Ronda "+nn(s.done+1)+L" / "+nstr(total()),19,INK,650);
    d.txt(36,57,385,29,label,16,PURPLE,550);
    int parts=warm?TRAIN:count;
    for(int i=0;i<parts;++i){
        float x=580-12*parts+i*24;
        d.rect(x,40,19,5,i<(warm?pos:progress)?MINT:i==(warm?pos:progress)?WHITE:0x625e7c,1,2);
    }
    d.txt(920,24,201,34,L"ESC    Pausa",16,MUTED,550,2);
    if(!showing&&feedback==0){
        d.middle(300,L"Prepara-te",28,INK,650);
        d.middle(438,blind()?L"Faz um movimento natural e clica. A mira fica fixa.":L"Traz o alvo até à mira com o rato e clica.",18,MUTED);
    }
    if(reference&&!blind()){
        d.middle(663,L"Aquecimento    /    Um clique por alvo. Estes disparos não contam.",16,MUTED);
    }else if(reference){
        d.middle(644,showing?L"Move o rato em direção ao alvo e clica uma vez.":feedbackLabel,19,repeat?HOT:INK,600);
        d.middle(678,L"A mira fica fixa nos primeiros 8 movimentos.",15,MUTED);
    }else{
        if(feedback==0||warm||(!showing&&pos==TRAIN))
            d.middle(663,L"Adaptação    /    Os dois primeiros disparos não contam.",16,MUTED);
        else if(showing&&seenTime>1.3)d.middle(664,L"Um clique por alvo",16,MUTED);
    }
}

void App::paint(ID2D1RenderTarget* rt,double t){
    buttons.clear();
    float k=min(width/W,height/H);
    rt->BeginDraw();rt->Clear(ColorF(BACK));rt->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    Draw d(rt);
    if(!d.b)return;
    rt->SetTransform(Matrix3x2F::Scale(k,k)*Matrix3x2F::Translation((width-k*W)*.5f,(height-k*H)*.5f));
    if(page<=Method||page==Results)nav(d);
    switch(page){
    case Home:home(d);break;
    case History:archive(d);break;
    case Method:method(d);break;
    case Results:result(d);break;
    case Arena:range(d,t);break;
    default:step(d);
    }
    if(t<toastUntil){
        d.rect(265,24,630,49,0x3e3654,1,9);d.middle(48,toast,16,INK,600);
    }
    rt->SetTransform(Matrix3x2F::Identity());
}

