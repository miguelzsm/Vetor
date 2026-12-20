#pragma once
#include "app.hpp"

void App::proFocus(int f){
    auto &b=pros;
    if(b.field==ProDpi&&f!=ProDpi&&b.numericDpi()>=0){
        if(!b.dpi.empty())b.dpi=nstr(b.numericDpi());
        if(b.savedDpi!=b.dpi){
            if(writeData(L"dpi.txt",to_string(b.numericDpi())))b.savedDpi=b.dpi;
            else message(L"Não foi possível guardar o DPI.");
        }
    }
    b.field=f;b.caret=f?int(b.input().size()):0;
    b.anchor=f==ProDpi?0:b.caret;
    dirty=true;
}
void App::proInsert(const Str& s){
    auto &b=pros;
    if(!b.field)return;
    const bool isDpi=b.field==ProDpi;
    int start=min(b.caret,b.anchor),n=abs(b.caret-b.anchor);
    if(b.input().size()-n+s.size()>(isDpi?6:42)){
        message(isDpi?L"Indica o DPI do rato entre 50 e 100 000.":L"A pesquisa admite até 42 caracteres.");return;
    }
    for(wchar_t c:s)if(c<32||(isDpi&&(c<L'0'||c>L'9'))){
        message(isDpi?L"O DPI só aceita números inteiros.":L"Escreve o nome do jogador ou da equipa.");return;
    }
    b.input().replace(start,n,s);b.caret=b.anchor=start+int(s.size());
    if(!isDpi)b.rebuild();
    dirty=true;toastUntil=0;
}
bool App::proKey(int k,bool ctrl,bool shift){
    auto &b=pros;
    if(ctrl&&k=='F'){proFocus(ProQuery);b.anchor=0;return true;}
    if(k==VK_TAB){proFocus(b.field==ProQuery&&b.selected()?ProDpi:ProQuery);return true;}
    if(k==VK_UP||k==VK_DOWN){b.move(k==VK_UP?-1:1);dirty=true;return true;}
    if(k==VK_PRIOR||k==VK_NEXT){b.turn(k==VK_PRIOR?-1:1);dirty=true;return true;}
    if(!b.field){
        if(k==VK_LEFT||k==VK_RIGHT){b.turn(k==VK_LEFT?-1:1);dirty=true;return true;}
        if(k==VK_HOME||k==VK_END){b.move(k==VK_HOME?-profileCount:profileCount);dirty=true;return true;}
        if(!ctrl&&((k>='A'&&k<='Z'&&k!='M')||(k>='0'&&k<='9')))proFocus(ProQuery);
        else return false;
    }
    int length=int(b.input().size());
    if(k==VK_ESCAPE||k==VK_RETURN){proFocus(None);return true;}
    if(ctrl&&k=='A'){b.anchor=0;b.caret=length;}
    else if(ctrl&&k=='V'){Str s=clipboardText();if(!s.empty())proInsert(s);}
    else if(k==VK_HOME||k==VK_END||k==VK_LEFT||k==VK_RIGHT){
        if(k==VK_HOME)b.caret=0;
        else if(k==VK_END)b.caret=length;
        else if(!shift&&b.anchor!=b.caret)b.caret=k==VK_LEFT?min(b.caret,b.anchor):max(b.caret,b.anchor);
        else b.caret=clamp(b.caret+(k==VK_LEFT?-1:1),0,length);
        if(!shift)b.anchor=b.caret;
    }else if(k==VK_BACK||k==VK_DELETE){
        if(b.caret==b.anchor)b.anchor=clamp(b.caret+(k==VK_BACK?-1:1),0,length);
        proInsert(L"");
    }
    dirty=true;return true;
}
void App::proAction(int a){
    auto &b=pros;
    if(a==OpenPros){go(Pros);return;}
    if(page!=Pros)return;
    dirty=true;toastUntil=0;
    if(a==ProQuery||a==ProDpi){proFocus(a);return;}
    proFocus(None);
    if(a==ProErase||a==ProReset){
        b.query.clear();
        if(a==ProReset){b.filter=0;b.sortBy=-1;b.descending=false;}
        b.rebuild();if(a==ProErase)proFocus(ProQuery);
    }else if(a==ProClearDpi||(a>=ProPreset&&a<ProPreset+3)){
        b.dpi=a==ProClearDpi?L"":nstr(dpiTypes[a-ProPreset+1]);
        proFocus(ProDpi);proFocus(None);
    }else if(a>=ProFilter&&a<ProFilter+5){
        b.filter=a-ProFilter;b.rebuild();
    }else if(a>=ProSort&&a<ProSort+5){
        int col=a-ProSort;
        if(b.sortBy!=col){b.sortBy=col;b.descending=false;}
        else if(!b.descending)b.descending=true;
        else {b.sortBy=-1;b.descending=false;}
        b.rebuild();
    }else if(a==ProPrev||a==ProNext)b.turn(a==ProPrev?-1:1);
    else if(a>=ProRow&&a<ProRow+profileRows){
        int i=b.offset+a-ProRow;
        if(i<b.count())b.chosen=i;
    }else if(auto player=b.selected()){
        if(a==ProSource){
            if(!testing&&(INT_PTR)ShellExecuteW(h,L"open",player->link().c_str(),nullptr,nullptr,SW_SHOWNORMAL)<=32)
                message(L"Não foi possível abrir o perfil no navegador.");
            return;
        }
        int value=player->forDpi(b.numericDpi());
        if(value<0)return;
        if(a==ProCopy)copy(value);
        if(a==ProApply){
            resetInput(value);finishEdit();go(Home);
            message(L"Sens inicial "+sensText(value)+(resume()?L"  ·  Escolhe Novo teste para a usar.":L"  ·  "+Str(player->name)));
        }
    }
}

Str proDecimal(double d){
    auto s=number(d,3);
    while(!s.empty()&&s.back()==L'0')s.pop_back();
    if(!s.empty()&&s.back()==L'.')s.pop_back();
    return s;
}
void App::proPage(Draw&d){
    auto &b=pros;
    auto hot=[&](int a,float x,float y,float w,float h){buttons.push_back({box(x,y,w,h),a});};
    auto chip=[&](int a,float x,float y,float w,float h,Str label,bool on){
        if(on||hover==a)d.rect(x,y,w,h,on?PURPLE:INK,on?.19f:.06f,7);
        if(on)d.edge(x+.5,y+.5,w-1,h-1,PURPLE,.5f,7);
        d.txt(x,y-1,w,h,label,14,on?INK:hover==a?PURPLE:MUTED,on?650:500,1);
        hot(a,x,y,w,h);
    };
    auto field=[&](int a,float x,float y,float w,Str hint){
        bool search=a==ProQuery,focus=b.field==a;
        int clear=search?ProErase:ProClearDpi;
        auto& value=search?b.query:b.dpi;
        d.rect(x,y,w,44,0x14141d,1,9);
        d.edge(x+.5f,y+.5f,w-1,43,focus?PURPLE:hover==a?MUTED:0x41404f,1,9);
        float start=x+(search?42:12);
        if(search){
            d.ring(x+20,y+20,7,focus?PURPLE:MUTED,1.8);
            d.line(x+25,y+25,x+30,y+30,focus?PURPLE:MUTED,2);
        }
        float room=x+w-start-(value.empty()?9:34);
        d.clip(start-2,y+2,room+2,40);
        if(value.empty())d.txt(start+1,y-1,room,44,hint,14.5,DIM,450);
        float cw=16*1126.f/2048.f;
        float textX=start-max(0.f,(focus?b.caret:int(value.size()))*cw-room+3);
        if(focus&&b.caret!=b.anchor)d.rect(textX+min(b.caret,b.anchor)*cw,y+10,abs(b.caret-b.anchor)*cw,24,PURPLE,.35f,2);
        d.txt(textX,y,520,44,value,16,INK,450,0,1);
        if(focus)d.rect(textX+cw*b.caret,y+12,1.4,20,PURPLE);
        d.pop();
        if(!value.empty()){
            float cx=x+w-18,cy=y+22;Col c=hover==clear?INK:DIM;
            d.line(cx-4,cy-4,cx+4,cy+4,c,1.5);d.line(cx+4,cy-4,cx-4,cy+4,c,1.5);
            hot(clear,x+w-34,y,34,44);
        }
        hot(a,x,y,w,44);
    };
    d.txt(50,96,235,48,L"Sens dos pros",32,INK,700);
    d.rect(281,108,102,26,PURPLE,.14,13);
    d.txt(281,107,102,26,nstr(profileCount)+L" perfis",14,PURPLE,650,1);
    d.txt(481,99,629,44,L"Valores consultados em 20/12/2026  ·  Os jogadores podem mudar de sens.",14,MUTED,450,2);
    field(ProQuery,50,160,301,L"Pesquisar jogador ou equipa");
    d.rect(363,160,367,44,PANEL,1,9);
    const int widths[]={98,57,57,68,79};
    int left=367;
    for(int i=0;i<5;i++){
        chip(ProFilter+i,left,164,widths[i],36,i==0?L"Todos os DPI":i==4?L"Outros":nstr(dpiTypes[i]),b.filter==i);
        left+=widths[i];
    }
    d.rect(50,220,680,432,PANEL,1,14);
    d.edge(50.5f,220.5f,679,431,EDGE,1,14);
    const int xs[]={70,227,432,521,630,716};
    const wchar_t* labels[]={L"Jogador",L"Equipa",L"DPI",L"Sens",L"eDPI"};
    for(int col=0;col<5;col++){
        float x=xs[col],w=xs[col+1]-x;
        int action=ProSort+col;
        bool on=b.sortBy==col;
        Col c=on||hover==action?PURPLE:MUTED;
        float tip=col==0?x+68:col==1?x+58:x+w/2+(col==2?22:26);
        d.txt(x,220,w-(col>=2?12:0),40,labels[col],14,c,600,col>=2?1:0);
        if(!on||!b.descending)d.poly({{tip-4,239},{tip,235},{tip+4,239}},c,on?1:.45);
        if(!on||b.descending)d.poly({{tip-4,242},{tip,246},{tip+4,242}},c,on?1:.45);
        hot(action,x-6,220,w,40);
    }
    for(int i=0;i<profileRows&&b.offset+i<b.count();i++){
        const auto &p=roster[b.matches[b.offset+i]];
        float y=260+i*49.f;
        bool selected=b.chosen==b.offset+i;
        int act=ProRow+i;
        if(selected||hover==act){
            d.rect(56,y+2,668,45,selected?PURPLE:INK,selected?.135f:.052f,7);
            if(selected)d.rect(56,y+11,3,27,PURPLE,1,1.5);
        }
        if(!i||(!selected&&b.chosen!=b.offset+i-1))d.line(69,y+.5,711,y+.5,EDGE);
        d.txt(70,y-1,149,49,p.name,16,selected?PURPLE:INK,650);
        d.clip(227,y,201,49);
        d.txt(227,y-1,230,49,p.teamName(),14.5,MUTED,450);
        d.pop();
        d.txt(432,y,77,49,nstr(p.dpi),16,INK,450,1,1);
        d.txt(521,y,97,49,p.sens(),16,selected?PURPLE:INK,600,1,1);
        d.txt(630,y,74,49,proDecimal(p.edpi()),15.5,MINT,500,1,1);
        hot(act,56,y,668,49);
    }
    const PlayerProfile *p=b.selected();
    if(!p){
        d.ring(387,382,16,DIM,2);d.line(398,394,411,407,DIM,2);
        d.txt(62,413,656,38,L"Sem jogadores para estes filtros",21,INK,650,1);
        d.txt(62,455,656,32,L"Experimenta outro nome ou seleciona todos os DPI.",15,MUTED,400,1);
        button(d,ProReset,303,502,174,42,L"Limpar filtros");
    }
    auto turnBtn=[&](int a,float x,bool on,int dir){
        Col c=on?(hover==a?PURPLE:INK):0x555460;
        d.rect(x,667,42,38,on&&hover==a?0x353440:PANEL,1,8);
        d.line(x+21-dir*3,681,x+21+dir*3,686,c,1.8);
        d.line(x+21+dir*3,686,x+21-dir*3,691,c,1.8);
        if(on)hot(a,x,667,42,38);
    };
    if(p){
        d.txt(50,666,231,39,nstr(b.offset+1)+L"–"+nstr(min(b.offset+profileRows,b.count()))+L" de "+nstr(b.count())+(b.count()==1?L" perfil":L" perfis"),14,MUTED,500);
        turnBtn(ProPrev,50+437,b.offset>0,-1);
        turnBtn(ProNext,688,b.offset<b.lastPage(),1);
        d.txt(530,666,157,39,L"Página "+nstr(1+b.offset/profileRows)+L" de "+nstr(1+b.lastPage()/profileRows),14,INK,550,1);
    }
    if(p&&(b.filter||b.sortBy!=-1||!b.query.empty())){
        d.txt(263,666,175,39,L"Limpar filtros",14,hover==ProReset?INK:PURPLE,550);
        hot(ProReset,254,666,115,39);
    }
    d.rect(750,160,360,548,PANEL,1,14);
    d.edge(750.5f,160.5f,359,547,EDGE,1,14);
    if(!p){
        d.symbol(911,365,1);
        d.txt(772,422,316,37,L"Escolhe um perfil",21,INK,650,1);
        d.txt(772,459,316,26,L"Vê a sens para o teu DPI aqui.",15,MUTED,450,1);
        return;
    }
    d.clip(750,160,360,111);
    d.grad(750,160,360,144,PURPLE,PURPLE,true,.18,.04,14);
    d.halo(1034,224,109,91,PURPLE,.18);
    for(float r:{24.f,39.f,55.f,72.f})d.ring(1043,219,r,PURPLE,1,.32f);
    d.ring(1043,219,9,PURPLE,1.55);
    d.disc(1043,219,2.4,MINT);
    for(int s:{-1,1}){
        d.line(1043+s*6,219,1043+s*17,219,INK,1.4);
        d.line(1043,219+s*6,1043,219+s*17,INK,1.4);
        d.line(1043+s*29,219,1043+s*48,219,PURPLE,1.4);
        d.line(1043,219+s*29,1043,219+s*48,PURPLE,1.4);
    }
    d.pop();
    d.txt(773,175,240,46,p->name,wcslen(p->name)>10?25:30,INK,700);
    d.txt(774,219,260,32,p->team[0]?p->teamName():L"VALORANT",15,MUTED,500);
    const Str stats[]={nstr(p->dpi),p->sens(),proDecimal(p->edpi())};
    for(int i=0;i<3;i++){
        float x=761+i*113;
        d.txt(x,288,112,21,labels[i+2],14,MUTED,550,1);
        d.txt(x,312,112,29,stats[i],21,i==2?MINT:INK,650,1,1);
        if(i)d.line(x,295,x,336,EDGE);
    }
    d.line(774,360.5,1086,360.5,EDGE);
    d.txt(774,373,312,34,L"O teu DPI",17,INK,650);
    field(ProDpi,774,413,130,L"Igual ao pro");
    int dpi=b.numericDpi();
    for(int j=0;j<3;j++){
        int v=dpiTypes[1+j];
        chip(ProPreset+j,910+j*58,417,58,36,nstr(v),dpi==v);
    }
    int out=p->forDpi(dpi);
    d.txt(774,473,313,28,L"Sens equivalente",15,MUTED,550);
    d.txt(774,500,155,44,out>0?sensText(out):L"—",33,PURPLE,700,0,1);
    if(out>0){
        d.txt(902,501,184,42,number(360*2.54/(YAW*p->edpi()),2)+L" cm/360°",15.5,INK,550,2);
        Str note=dpi==0?L"Com o DPI original de "+nstr(p->dpi)+L".":L"Para o teu rato a "+nstr(dpi)+L" DPI.";
        if(p->product()!=int64_t(out)*10*(dpi?dpi:p->dpi))note=L"Valor arredondado a três casas decimais.";
        d.txt(774,544,320,26,note,14,MUTED);
        button(d,ProApply,774,583,210,46,L"Usar na calibração",true);
        button(d,ProCopy,994,583,92,46,L"Copiar");
    }else{
        d.txt(774,544,322,26,dpi<0?L"Usa um DPI entre 50 e 100 000.":L"Sens fora do limite de 0,010 a 5,000.",14,HOT);
        d.rect(774,583,312,46,EDGE,1,9);
        d.txt(774,582,312,46,L"Revê o DPI para continuar",15,MUTED,550,1);
    }
    d.line(774,650.5,1086,650.5,EDGE);
    d.txt(774,656,65,43,L"Fonte",14,DIM,500);
    Str source=p->source==Source::ProSettings?L"ProSettings":L"ValDB";
    Col c=hover==ProSource?INK:PURPLE;
    d.txt(843,656,219,43,source,15,c,600,2);
    d.line(1072,683,1083,672,c,1.5);d.line(1074,672,1083,672,c,1.5);d.line(1083,672,1083,681,c,1.5);
    hot(ProSource,957,656,130,43);
}
